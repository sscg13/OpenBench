
/***************************************************************************

                                 ChessV

                  COPYRIGHT (C) 2012-2019 BY GREG STRONG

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

namespace ChessV.Games
{
	[Game("Shatranj", typeof(Geometry.Rectangular), 8, 8, 
		  XBoardName = "shatranj",
		  Invented = "circa 7th century",
		  InventedBy = "Unknown", 
		  Tags = "Chess Variant,Historic,Popular")]
	[Appearance(NumberOfSquareColors=1)]
	public class Shatranj: Abstract.Generic8x8
	{
		// *** PIECE TYPES *** //

		public PieceType Elephant;
		public PieceType General;
		

		// *** CONSTRUCTION *** //
		
		public Shatranj(): 
			base
				( /* symmetry = */ new MirrorSymmetry() )
		{
		}
		

		// *** INITIALIZATION *** //

		#region SetGameVariables
		public override void SetGameVariables()
		{
			base.SetGameVariables();
			NumberOfSquareColors = 1;
			Array = "rnekgenr/pppppppp/8/8/8/8/PPPPPPPP/RNEKGENR";
			StalemateResult.Value = "Loss";
			PromotionRule.Value = "Standard";
			PromotionTypes = "G";
			BareKing = true;
		}
		#endregion

		#region AddRules
		public override void AddRules()
		{
			base.AddRules();
			Rules.Move50Rule move50Rule = (Rules.Move50Rule) FindRule( typeof(Rules.Move50Rule), true );
			if( move50Rule != null )
				move50Rule.HalfMoveCounterThreshold = 140;
		}
		#endregion

		#region AddPieceTypes
		public override void AddPieceTypes()
		{
			base.AddPieceTypes();
			AddPieceType( Rook = new Rook( "Rook", "R", 600, 600 ) );
			AddPieceType( Knight = new Knight( "Knight", "N", 425, 425 ) );
			AddPieceType( Elephant = new Elephant( "Elephant", "E", 125, 125 ) );
			AddPieceType( General = new Ferz( "General", "G", 175, 175 ) );
		}
		#endregion

		#region AddEvaluations
		public override void AddEvaluations()
		{
			base.AddEvaluations();
			OutpostEval.AddOutpostBonus( Elephant );
		}
		#endregion
	}
}
