
/***************************************************************************

                                 ChessV

                  COPYRIGHT (C) 2012-2020 BY GREG STRONG

This file is part of ChessV.  ChessV is free software; you can redistribute
it and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation, either version 3 of the License,
or (at your option) any later version.

ChessV is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
more details; the file 'COPYING' contains the License text, but if for
some reason you need a copy, please visit <http://www.gnu.org/licenses/>.

****************************************************************************/

using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Globalization;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;

namespace ChessV.UCI
{
	static class Program
	{
		private static readonly object outputLock = new object();
		private static TextReader inputReader;
		private static TextWriter outputWriter;
		private static Manager.Manager manager;
		private static Game game;
		private static Thread searchThread;

		private static int hashMB = 64;
		private static string currentVariant = "shatranj";
		private static int variation = 0;
		private static int weakening = 0;
		private static int moveOverheadMs = 40;

		private static string activeRootFen = null;
		private static readonly List<string> appliedMoves = new List<string>();

		static void Main( string[] args )
		{
			InitStdIO();
			manager = new Manager.Manager();

			while( true )
			{
				string line = null;
				try
				{
					line = inputReader.ReadLine();
				}
				catch( Exception )
				{
					line = null;
				}
				if( line == null )
				{
					ShutdownAndExit();
					return;
				}

				line = line.Trim();
				if( line.Length == 0 )
					continue;

				try
				{
					HandleCommand( line );
				}
				catch( Exception ex )
				{
					WriteLine( "info string error: " + ex.Message );
				}
			}
		}

		private static void HandleCommand( string line )
		{
			string[] tokens = line.Split( new[] { ' ', '\t' }, StringSplitOptions.RemoveEmptyEntries );
			if( tokens.Length == 0 )
				return;

			string cmd = tokens[0].ToLowerInvariant();
			switch( cmd )
			{
				case "uci":
					HandleUci();
					break;

				case "isready":
					HandleIsReady();
					break;

				case "setoption":
					HandleSetOption( tokens );
					break;

				case "ucinewgame":
					HandleUciNewGame();
					break;

				case "position":
					HandlePosition( tokens );
					break;

				case "go":
					HandleGo( tokens );
					break;

				case "stop":
					HandleStop();
					break;

				case "quit":
					ShutdownAndExit();
					break;
			}
		}

		private static void HandleUci()
		{
			WriteLine( "id name ChessV 2.2" );
			WriteLine( "id author Greg Strong" );
			WriteLine( "option name Hash type spin default 64 min 1 max 2048" );
			WriteLine( "option name UCI_Variant type combo default shatranj var shatranj var chess" );
			WriteLine( "option name Variation type spin default 0 min 0 max 3" );
			WriteLine( "option name Weakening type spin default 0 min 0 max 15" );
			WriteLine( "option name MoveOverhead type spin default 40 min 0 max 5000" );
			WriteLine( "uciok" );
		}

		private static void HandleIsReady()
		{
			if( searchThread == null || !searchThread.IsAlive )
			{
				EnsureGameInitialized();
				game.EnsureTT();
			}
			WriteLine( "readyok" );
		}

		private static void HandleSetOption( string[] tokens )
		{
			WaitForSearchCompletionIfAny( abortFirst: true );

			int nameIdx = -1;
			int valueIdx = -1;
			for( int i = 1; i < tokens.Length; i++ )
			{
				string t = tokens[i].ToLowerInvariant();
				if( t == "name" && nameIdx == -1 )
					nameIdx = i;
				else if( t == "value" && valueIdx == -1 )
				{
					valueIdx = i;
					break;
				}
			}

			if( nameIdx < 0 || nameIdx + 1 >= tokens.Length )
				return;

			int nameEnd = valueIdx > nameIdx ? valueIdx : tokens.Length;
			string optionName = string.Join( " ", tokens, nameIdx + 1, nameEnd - nameIdx - 1 ).Trim().ToLowerInvariant();
			string optionValue = valueIdx >= 0 && valueIdx + 1 < tokens.Length
				? string.Join( " ", tokens, valueIdx + 1, tokens.Length - valueIdx - 1 ).Trim()
				: string.Empty;

			switch( optionName )
			{
				case "hash":
					int newHash;
					if( int.TryParse( optionValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out newHash ) )
					{
						newHash = Clamp( newHash, 1, 2048 );
						if( newHash != hashMB )
						{
							hashMB = newHash;
							if( game != null )
							{
								game.TTSizeInMB = hashMB;
								game.ResetTT();
							}
						}
					}
					break;

				case "uci_variant":
					string normalizedVariant = optionValue.ToLowerInvariant();
					if( normalizedVariant == "normal" )
						normalizedVariant = "chess";
					if( normalizedVariant == "shatranj" || normalizedVariant == "chess" )
					{
						if( normalizedVariant != currentVariant )
						{
							currentVariant = normalizedVariant;
							game = null;
							activeRootFen = null;
							appliedMoves.Clear();
						}
					}
					break;

				case "variation":
					int newVar;
					if( int.TryParse( optionValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out newVar ) )
					{
						variation = Clamp( newVar, 0, 3 );
						if( game != null )
							game.Variation = variation;
					}
					break;

				case "weakening":
					int newWeak;
					if( int.TryParse( optionValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out newWeak ) )
					{
						weakening = Clamp( newWeak, 0, 15 );
						if( game != null )
							game.Weakening = weakening;
					}
					break;

				case "moveoverhead":
					int newOverhead;
					if( int.TryParse( optionValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out newOverhead ) )
						moveOverheadMs = Clamp( newOverhead, 0, 5000 );
					break;
			}
		}

		private static void HandleUciNewGame()
		{
			WaitForSearchCompletionIfAny( abortFirst: true );
			EnsureGameInitialized();
			game.ResetPositionKeepTT();
			game.ClearTT();
			game.LoadFEN( game.FENStart );
			activeRootFen = game.FENStart;
			appliedMoves.Clear();
		}

		private static void HandlePosition( string[] tokens )
		{
			WaitForSearchCompletionIfAny( abortFirst: true );
			EnsureGameInitialized();

			if( tokens.Length < 2 )
				return;

			int idx = 1;
			string rawFen;
			string kind = tokens[idx].ToLowerInvariant();
			if( kind == "startpos" )
			{
				rawFen = game.FENStart;
				idx++;
			}
			else if( kind == "fen" )
			{
				idx++;
				List<string> fenTokens = new List<string>();
				while( idx < tokens.Length && tokens[idx].ToLowerInvariant() != "moves" )
				{
					fenTokens.Add( tokens[idx] );
					idx++;
				}
				if( fenTokens.Count == 0 )
					return;
				rawFen = NormalizeFen( fenTokens );
			}
			else
				return;

			List<string> incomingMoves = new List<string>();
			if( idx < tokens.Length && tokens[idx].ToLowerInvariant() == "moves" )
			{
				idx++;
				for( ; idx < tokens.Length; idx++ )
					incomingMoves.Add( tokens[idx].Trim().ToLowerInvariant() );
			}

			// Check if incoming position cleanly extends current game history without wiping TT or state
			bool canExtendIncrementally =
				activeRootFen == rawFen &&
				game.Result.IsNone &&
				incomingMoves.Count >= appliedMoves.Count;

			if( canExtendIncrementally )
			{
				for( int i = 0; i < appliedMoves.Count; i++ )
				{
					if( incomingMoves[i] != appliedMoves[i] )
					{
						canExtendIncrementally = false;
						break;
					}
				}
			}

			if( canExtendIncrementally )
			{
				for( int i = appliedMoves.Count; i < incomingMoves.Count; i++ )
				{
					if( !ApplyUciMove( incomingMoves[i] ) )
					{
						WriteLine( "info string illegal move in position command: " + incomingMoves[i] );
						break;
					}
				}
				return;
			}

			// Otherwise reset board state while preserving TT
			activeRootFen = null;
			appliedMoves.Clear();
			game.ResetPositionKeepTT();
			game.LoadFEN( rawFen );
			activeRootFen = rawFen;

			for( int i = 0; i < incomingMoves.Count; i++ )
			{
				if( !ApplyUciMove( incomingMoves[i] ) )
				{
					WriteLine( "info string illegal move in position command: " + incomingMoves[i] );
					break;
				}
			}
		}

		private static bool ApplyUciMove( string uciMove )
		{
			if( string.IsNullOrEmpty( uciMove ) || !game.Result.IsNone )
				return false;

			string cvMove = ToChessVMove( uciMove );
			Movement mv = game.MoveFromDescription( cvMove, MoveNotation.XBoard );
			if( mv == null && currentVariant == "shatranj" && uciMove.Length == 4 )
			{
				// Fallback if caller omitted promotion char in Shatranj
				mv = game.MoveFromDescription( uciMove + "g", MoveNotation.XBoard );
			}
			if( mv == null )
				return false;

			game.MakeMove( mv, true );
			appliedMoves.Add( uciMove );
			return true;
		}

		private static void HandleGo( string[] tokens )
		{
			WaitForSearchCompletionIfAny( abortFirst: true );
			EnsureGameInitialized();

			MoveInfo[] rootMoves;
			if( !game.Result.IsNone || game.GetRootMoves( out rootMoves ) == 0 )
			{
				if( !TryEmitBareKingReplyMove() )
					WriteLine( "bestmove 0000" );
				return;
			}

			long wtime = -1;
			long btime = -1;
			long winc = 0;
			long binc = 0;
			int movestogo = 0;
			long movetime = -1;
			int depth = 0;
			long nodes = 0;
			bool infinite = false;

			for( int i = 1; i < tokens.Length; i++ )
			{
				string key = tokens[i].ToLowerInvariant();
				switch( key )
				{
					case "wtime":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out wtime );
						break;
					case "btime":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out btime );
						break;
					case "winc":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out winc );
						break;
					case "binc":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out binc );
						break;
					case "movestogo":
						if( i + 1 < tokens.Length )
							int.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out movestogo );
						break;
					case "movetime":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out movetime );
						break;
					case "depth":
						if( i + 1 < tokens.Length )
							int.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out depth );
						break;
					case "nodes":
						if( i + 1 < tokens.Length )
							long.TryParse( tokens[++i], NumberStyles.Integer, CultureInfo.InvariantCulture, out nodes );
						break;
					case "infinite":
					case "ponder":
						infinite = true;
						break;
				}
			}

			TimeControl tc = BuildTimeControl( wtime, btime, winc, binc, movestogo, movetime, depth, nodes, infinite );

			searchThread = new Thread( () => RunSearch( tc ) )
			{
				IsBackground = true
			};
			searchThread.Start();
		}

		private static TimeControl BuildTimeControl(
			long wtime, long btime, long winc, long binc,
			int movestogo, long movetime, int depth, long nodes, bool infinite )
		{
			TimeControl tc = new TimeControl();
			if( depth > 0 )
				tc.PlyLimit = depth;
			if( nodes > 0 )
				tc.NodeLimit = nodes;

			if( infinite )
			{
				tc.Infinite = true;
				return tc;
			}

			if( movetime > 0 )
			{
				long mtOverhead = Math.Min( moveOverheadMs, Math.Max( 1, movetime / 4 ) );
				tc.TimePerMove = Math.Max( 1, movetime - mtOverhead );
				return tc;
			}

			long rawLeft = game.CurrentSide == 0 ? wtime : btime;
			long rawInc = game.CurrentSide == 0 ? winc : binc;
			if( rawLeft >= 0 )
			{
				long overhead = rawLeft > moveOverheadMs * 2 ? moveOverheadMs : Math.Max( 0, rawLeft / 3 );
				tc.TimeLeft = Math.Max( 1, rawLeft - overhead );
				tc.TimeIncrement = Math.Max( 0, rawInc );
				if( movestogo > 0 )
				{
					tc.MovesPerTC = movestogo;
					tc.MovesLeft = movestogo;
				}
				return tc;
			}

			// Depth-only or node-only or bare "go" (time limit disabled; PlyLimit/NodeLimit still enforced)
			tc.Infinite = true;
			return tc;
		}

		private static void RunSearch( TimeControl tc )
		{
			string bestMoveUci = "0000";
			try
			{
				game.EnsureTT();
				tc.StartTimer();
				List<Movement> bestMoves = game.Think( tc );
				if( bestMoves != null && bestMoves.Count > 0 )
				{
					string xb = game.DescribeMove( bestMoves[0], MoveNotation.XBoard );
					bestMoveUci = ToUciMove( xb );
				}
				else
				{
					MoveInfo[] fallbackMoves;
					if( game.GetRootMoves( out fallbackMoves ) > 0 )
					{
						string xb = game.DescribeMove( fallbackMoves[0], MoveNotation.XBoard );
						bestMoveUci = ToUciMove( xb );
					}
				}
			}
			catch( Exception ex )
			{
				WriteLine( "info string search exception: " + ex.Message );
			}

			WriteLine( "bestmove " + bestMoveUci );
		}

		private static bool TryEmitBareKingReplyMove()
		{
			if( game == null || currentVariant != "shatranj" )
				return false;
			if( !game.Result.IsNone && game.Result.Type == ResultType.Draw )
				return false;

			int side = game.CurrentSide;
			int opp = side ^ 1;
			if( game.Board.GetPlayerMaterial( side ) != 0 ||
				game.Board.GetPlayerPieceBitboard( side ).BitCount != 1 ||
				game.Board.GetPlayerMaterial( opp ) <= 0 )
				return false;

			ChessV.Games.Rules.BareKingRule bareKingRule =
				game.FindRule( typeof(ChessV.Games.Rules.BareKingRule), true ) as ChessV.Games.Rules.BareKingRule;
			if( bareKingRule == null )
				return false;

			bool prev = bareKingRule.BypassMoveRestriction;
			bareKingRule.BypassMoveRestriction = true;
			try
			{
				if( game.RegenerateRootMoves() > 0 )
				{
					MoveInfo[] moves;
					if( game.GetRootMoves( out moves ) > 0 )
					{
						string uciMove = ToUciMove( game.DescribeMove( moves[0], MoveNotation.XBoard ) );
						WriteLine( "info depth 1 score mate -1 nodes 1 nps 0 time 0 pv " + uciMove );
						WriteLine( "bestmove " + uciMove );
						return true;
					}
				}
				return false;
			}
			finally
			{
				bareKingRule.BypassMoveRestriction = prev;
				game.RegenerateRootMoves();
			}
		}

		private static void HandleStop()
		{
			if( game != null )
				game.AbortSearch();
			WaitForSearchCompletionIfAny( abortFirst: false );
		}

		private static void WaitForSearchCompletionIfAny( bool abortFirst )
		{
			Thread t = searchThread;
			if( t != null && t.IsAlive )
			{
				if( abortFirst && game != null )
					game.AbortSearch();
				t.Join();
			}
			searchThread = null;
		}

		private static void ShutdownAndExit()
		{
			if( game != null )
				game.AbortSearch();
			Thread t = searchThread;
			if( t != null && t.IsAlive )
				t.Join( 150 );
			Environment.Exit( 0 );
		}

		private static void EnsureGameInitialized()
		{
			if( game != null )
				return;

			string properName = currentVariant == "chess" ? "Chess" : "Shatranj";
			game = manager.CreateGame( properName );
			game.SuppressDoEvents = true;
			game.IsAutomatedMatch = true;
			game.TTSizeInMB = hashMB;
			game.Variation = variation;
			game.Weakening = weakening;
			game.ThinkingCallback = OnThinkingInfo;
			activeRootFen = game.FENStart;
			appliedMoves.Clear();
		}

		private static void OnThinkingInfo( Dictionary<string, string> searchinfo )
		{
			int depth = 1;
			int.TryParse( searchinfo["Depth"], NumberStyles.Integer, CultureInfo.InvariantCulture, out depth );

			long nodes = 0;
			long.TryParse( searchinfo["NodesXB"], NumberStyles.Integer, CultureInfo.InvariantCulture, out nodes );

			long timeMs = 0;
			string timeStr;
			if( searchinfo.TryGetValue( "TimeMS", out timeStr ) )
				long.TryParse( timeStr, NumberStyles.Integer, CultureInfo.InvariantCulture, out timeMs );

			long nps = timeMs > 0 ? (nodes * 1000L) / timeMs : 0;

			int rawScore = 0;
			string rawScoreStr;
			if( searchinfo.TryGetValue( "RawScore", out rawScoreStr ) )
				int.TryParse( rawScoreStr, NumberStyles.Integer, CultureInfo.InvariantCulture, out rawScore );

			string scoreField;
			if( rawScore > Game.INFINITY - Game.MAX_PLY )
			{
				int plies = Game.INFINITY - rawScore;
				int mateMoves = Math.Max( 1, (plies + 1) / 2 );
				scoreField = "mate " + mateMoves.ToString( CultureInfo.InvariantCulture );
			}
			else if( rawScore < -Game.INFINITY + Game.MAX_PLY )
			{
				int plies = Game.INFINITY + rawScore;
				int mateMoves = Math.Max( 1, plies / 2 );
				scoreField = "mate -" + mateMoves.ToString( CultureInfo.InvariantCulture );
			}
			else
			{
				scoreField = "cp " + rawScore.ToString( CultureInfo.InvariantCulture );
			}

			string pvRaw;
			if( !searchinfo.TryGetValue( "PVXBoard", out pvRaw ) || string.IsNullOrEmpty( pvRaw ) )
				searchinfo.TryGetValue( "PV", out pvRaw );

			string pvUci = TranslatePvToUci( pvRaw );
			if( pvUci.Length > 0 )
			{
				WriteLine( string.Format(
					CultureInfo.InvariantCulture,
					"info depth {0} score {1} nodes {2} nps {3} time {4} pv {5}",
					depth, scoreField, nodes, nps, timeMs, pvUci ) );
			}
			else
			{
				WriteLine( string.Format(
					CultureInfo.InvariantCulture,
					"info depth {0} score {1} nodes {2} nps {3} time {4}",
					depth, scoreField, nodes, nps, timeMs ) );
			}
		}

		private static string TranslatePvToUci( string pv )
		{
			if( string.IsNullOrWhiteSpace( pv ) )
				return string.Empty;
			string[] parts = pv.Split( new[] { ' ' }, StringSplitOptions.RemoveEmptyEntries );
			for( int i = 0; i < parts.Length; i++ )
				parts[i] = ToUciMove( parts[i] );
			return string.Join( " ", parts );
		}

		private static string NormalizeFen( List<string> tokens )
		{
			string board = tokens[0];
			if( currentVariant == "shatranj" )
				board = TranslateShatranjFenBoard( board );

			string stm = tokens.Count >= 2 ? tokens[1] : "w";
			string castling = "-";
			string ep = "-";
			string halfmove = "0";
			string fullmove = "1";

			if( tokens.Count == 4 )
			{
				int hmTmp, fmTmp;
				if( int.TryParse( tokens[2], NumberStyles.Integer, CultureInfo.InvariantCulture, out hmTmp ) &&
					int.TryParse( tokens[3], NumberStyles.Integer, CultureInfo.InvariantCulture, out fmTmp ) )
				{
					// 4-field form without castling/ep (e.g. "... w 0 1")
					halfmove = tokens[2];
					fullmove = tokens[3];
				}
				else
				{
					// Standard 4-field EPD ("... w - -")
					castling = tokens[2];
					ep = tokens[3];
				}
			}
			else if( tokens.Count == 5 )
			{
				castling = tokens[2];
				ep = tokens[3];
				halfmove = tokens[4];
			}
			else if( tokens.Count >= 6 )
			{
				castling = tokens[2];
				ep = tokens[3];
				halfmove = tokens[4];
				fullmove = tokens[5];
			}

			return string.Join( " ", new[] { board, stm, castling, ep, halfmove, fullmove } );
		}

		private static string TranslateShatranjFenBoard( string board )
		{
			StringBuilder sb = new StringBuilder( board.Length );
			for( int i = 0; i < board.Length; i++ )
			{
				char c = board[i];
				switch( c )
				{
					case 'B':
					case 'A':
						sb.Append( 'E' );
						break;
					case 'b':
					case 'a':
						sb.Append( 'e' );
						break;
					case 'Q':
					case 'F':
						sb.Append( 'G' );
						break;
					case 'q':
					case 'f':
						sb.Append( 'g' );
						break;
					default:
						sb.Append( c );
						break;
				}
			}
			return sb.ToString();
		}

		private static string ToChessVMove( string uciMove )
		{
			if( currentVariant == "shatranj" && uciMove.Length == 5 )
			{
				char promo = char.ToLowerInvariant( uciMove[4] );
				if( promo == 'q' || promo == 'f' )
					return uciMove.Substring( 0, 4 ) + "g";
			}
			return uciMove;
		}

		private static string ToUciMove( string xboardMove )
		{
			if( string.IsNullOrEmpty( xboardMove ) )
				return "0000";
			string lower = xboardMove.ToLowerInvariant();
			if( currentVariant == "shatranj" && lower.Length == 5 && lower[4] == 'g' )
				return lower.Substring( 0, 4 ) + "q";
			return lower;
		}

		private static int Clamp( int val, int min, int max )
		{
			if( val < min ) return min;
			if( val > max ) return max;
			return val;
		}

		private static void WriteLine( string line )
		{
			lock( outputLock )
			{
				try
				{
					outputWriter.WriteLine( line );
					outputWriter.Flush();
				}
				catch( Exception )
				{
				}
			}
		}

		private static void InitStdIO()
		{
			const uint FILE_TYPE_CHAR = 2;
			IntPtr hIn = NativeMethods.GetStdHandle( NativeMethods.STD_INPUT_HANDLE );
			if( IsOverlappedPipeHandle( hIn ) )
			{
				inputReader = new StreamReader( new OverlappedPipeStream( hIn, true, false ), Encoding.ASCII, false, 4096, true );
			}
			else if( NativeMethods.GetFileType( hIn ) == FILE_TYPE_CHAR )
			{
				Console.InputEncoding = Encoding.ASCII;
				inputReader = Console.In;
			}
			else
			{
				inputReader = new StreamReader( Console.OpenStandardInput(), Encoding.ASCII, false, 4096, true );
			}

			IntPtr hOut = NativeMethods.GetStdHandle( NativeMethods.STD_OUTPUT_HANDLE );
			if( IsOverlappedPipeHandle( hOut ) )
			{
				outputWriter = new StreamWriter( new OverlappedPipeStream( hOut, false, true ), Encoding.ASCII, 4096, true )
				{
					NewLine = "\n"
				};
			}
			else if( NativeMethods.GetFileType( hOut ) == FILE_TYPE_CHAR )
			{
				Console.OutputEncoding = Encoding.ASCII;
				outputWriter = Console.Out;
			}
			else
			{
				outputWriter = new StreamWriter( Console.OpenStandardOutput(), Encoding.ASCII, 4096, true )
				{
					NewLine = "\n"
				};
			}
		}

		private static bool IsOverlappedPipeHandle( IntPtr handle )
		{
			if( handle == IntPtr.Zero || handle == new IntPtr( -1 ) )
				return false;
			if( NativeMethods.GetFileType( handle ) != NativeMethods.FILE_TYPE_PIPE )
				return false;
			try
			{
				NativeMethods.IO_STATUS_BLOCK iosb;
				uint mode;
				int status = NativeMethods.NtQueryInformationFile(
					handle,
					out iosb,
					out mode,
					sizeof( uint ),
					NativeMethods.FileModeInformation );
				if( status != 0 )
					return false;
				return (mode & (NativeMethods.FILE_SYNCHRONOUS_IO_ALERT | NativeMethods.FILE_SYNCHRONOUS_IO_NONALERT)) == 0;
			}
			catch( Exception )
			{
				return false;
			}
		}

		private static class NativeMethods
		{
			public const int STD_INPUT_HANDLE = -10;
			public const int STD_OUTPUT_HANDLE = -11;
			public const uint FILE_TYPE_PIPE = 3;
			public const int FileModeInformation = 16;
			public const uint FILE_SYNCHRONOUS_IO_ALERT = 0x00000010;
			public const uint FILE_SYNCHRONOUS_IO_NONALERT = 0x00000020;
			public const int ERROR_HANDLE_EOF = 38;
			public const int ERROR_BROKEN_PIPE = 109;
			public const int ERROR_PIPE_NOT_CONNECTED = 233;
			public const int ERROR_IO_PENDING = 997;

			[StructLayout( LayoutKind.Sequential )]
			public struct OVERLAPPED
			{
				public IntPtr Internal;
				public IntPtr InternalHigh;
				public int Offset;
				public int OffsetHigh;
				public IntPtr hEvent;
			}

			[StructLayout( LayoutKind.Sequential )]
			public struct IO_STATUS_BLOCK
			{
				public IntPtr Status;
				public IntPtr Information;
			}

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern IntPtr GetStdHandle( int nStdHandle );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern uint GetFileType( IntPtr hFile );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern IntPtr CreateEvent( IntPtr lpEventAttributes, bool bManualReset, bool bInitialState, string lpName );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern bool ResetEvent( IntPtr hEvent );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern bool CloseHandle( IntPtr hObject );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern bool ReadFile( IntPtr hFile, IntPtr lpBuffer, uint nNumberOfBytesToRead, out uint lpNumberOfBytesRead, ref OVERLAPPED lpOverlapped );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern bool WriteFile( IntPtr hFile, IntPtr lpBuffer, uint nNumberOfBytesToWrite, out uint lpNumberOfBytesWritten, ref OVERLAPPED lpOverlapped );

			[DllImport( "kernel32.dll", SetLastError = true )]
			public static extern bool GetOverlappedResult( IntPtr hFile, ref OVERLAPPED lpOverlapped, out uint lpNumberOfBytesTransferred, bool bWait );

			[DllImport( "ntdll.dll" )]
			public static extern int NtQueryInformationFile( IntPtr FileHandle, out IO_STATUS_BLOCK IoStatusBlock, out uint FileInformation, uint Length, int FileInformationClass );
		}

		// Stream wrapper using explicit OVERLAPPED structs when a parent harness passes FILE_FLAG_OVERLAPPED std pipes.
		private sealed class OverlappedPipeStream : Stream
		{
			private readonly IntPtr handle;
			private IntPtr eventHandle;
			private readonly bool canRead;
			private readonly bool canWrite;

			public OverlappedPipeStream( IntPtr handle, bool canRead, bool canWrite )
			{
				this.handle = handle;
				this.canRead = canRead;
				this.canWrite = canWrite;
				this.eventHandle = NativeMethods.CreateEvent( IntPtr.Zero, true, false, null );
				if( this.eventHandle == IntPtr.Zero )
					throw new Win32Exception( Marshal.GetLastWin32Error() );
			}

			public override bool CanRead { get { return canRead; } }
			public override bool CanSeek { get { return false; } }
			public override bool CanWrite { get { return canWrite; } }
			public override long Length { get { throw new NotSupportedException(); } }
			public override long Position
			{
				get { throw new NotSupportedException(); }
				set { throw new NotSupportedException(); }
			}

			public override void Flush() { }

			public override int Read( byte[] buffer, int offset, int count )
			{
				if( !canRead )
					throw new NotSupportedException();
				if( buffer == null )
					throw new ArgumentNullException( "buffer" );
				if( offset < 0 || count < 0 || offset + count > buffer.Length )
					throw new ArgumentOutOfRangeException();
				if( count == 0 )
					return 0;

				GCHandle pin = GCHandle.Alloc( buffer, GCHandleType.Pinned );
				try
				{
					IntPtr ptr = Marshal.UnsafeAddrOfPinnedArrayElement( buffer, offset );
					NativeMethods.ResetEvent( eventHandle );
					NativeMethods.OVERLAPPED ov = new NativeMethods.OVERLAPPED { hEvent = eventHandle };
					uint bytesRead;
					bool ok = NativeMethods.ReadFile( handle, ptr, (uint) count, out bytesRead, ref ov );
					if( !ok )
					{
						int err = Marshal.GetLastWin32Error();
						if( err == NativeMethods.ERROR_IO_PENDING )
						{
							if( !NativeMethods.GetOverlappedResult( handle, ref ov, out bytesRead, true ) )
							{
								err = Marshal.GetLastWin32Error();
								if( IsPipeClosedError( err ) )
									return 0;
								throw new Win32Exception( err );
							}
						}
						else if( IsPipeClosedError( err ) )
						{
							return 0;
						}
						else
						{
							throw new Win32Exception( err );
						}
					}
					return (int) bytesRead;
				}
				finally
				{
					pin.Free();
				}
			}

			public override void Write( byte[] buffer, int offset, int count )
			{
				if( !canWrite )
					throw new NotSupportedException();
				if( buffer == null )
					throw new ArgumentNullException( "buffer" );
				if( offset < 0 || count < 0 || offset + count > buffer.Length )
					throw new ArgumentOutOfRangeException();
				if( count == 0 )
					return;

				GCHandle pin = GCHandle.Alloc( buffer, GCHandleType.Pinned );
				try
				{
					int totalWritten = 0;
					while( totalWritten < count )
					{
						IntPtr ptr = Marshal.UnsafeAddrOfPinnedArrayElement( buffer, offset + totalWritten );
						NativeMethods.ResetEvent( eventHandle );
						NativeMethods.OVERLAPPED ov = new NativeMethods.OVERLAPPED { hEvent = eventHandle };
						uint bytesWritten;
						bool ok = NativeMethods.WriteFile( handle, ptr, (uint) (count - totalWritten), out bytesWritten, ref ov );
						if( !ok )
						{
							int err = Marshal.GetLastWin32Error();
							if( err == NativeMethods.ERROR_IO_PENDING )
							{
								if( !NativeMethods.GetOverlappedResult( handle, ref ov, out bytesWritten, true ) )
									throw new Win32Exception( Marshal.GetLastWin32Error() );
							}
							else
							{
								throw new Win32Exception( err );
							}
						}
						if( bytesWritten == 0 )
							throw new IOException( "WriteFile wrote zero bytes" );
						totalWritten += (int) bytesWritten;
					}
				}
				finally
				{
					pin.Free();
				}
			}

			public override long Seek( long offset, SeekOrigin origin )
			{
				throw new NotSupportedException();
			}

			public override void SetLength( long value )
			{
				throw new NotSupportedException();
			}

			protected override void Dispose( bool disposing )
			{
				if( eventHandle != IntPtr.Zero )
				{
					NativeMethods.CloseHandle( eventHandle );
					eventHandle = IntPtr.Zero;
				}
				base.Dispose( disposing );
			}

			private static bool IsPipeClosedError( int err )
			{
				return err == NativeMethods.ERROR_BROKEN_PIPE
					|| err == NativeMethods.ERROR_HANDLE_EOF
					|| err == NativeMethods.ERROR_PIPE_NOT_CONNECTED;
			}
		}
	}
}
