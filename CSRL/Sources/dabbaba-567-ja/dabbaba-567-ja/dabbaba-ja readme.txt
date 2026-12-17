Chess Engine: Dabbaba 5.67 (winboard version)
Author      : Jens B‘k Nielsen
Website     : http://www.jens-musik.dk/dabbaba.htm


Info:
----
Here is Dabbaba by Jens B'K Nielsen. 
Dabbaba is now a winboard chess engine. 

Install as standard winboard engine and select
variants/change parameters via the 'dabbaba.ini' file.

Dabbaba supports many chess variants as well as normal chess.
(refer to dabbaba.ini for setup instructions)


Instructions:
-------------
Just install as a standard winboard chess engine.
No extra command line switches needed.



revision history
----------------

Dabbaba 0.98wb JA
-----------------
What's new:

1. Winboard protocol 2 support.
2. Added 'resign' function.
3. New logo.



Dabbaba 0.99wb JA
-----------------
what's new:

1. Experimental wb variant support.


Other Changes:
----------------   
2. Improved time-allocation.
3. Adjustments to evaluation.



Dabbaba 1.0wb JA
----------------
what's new:

1. Found and fixed a few bugs relating to winboard variant support.
2. More evaluation/search tuning.


Dabbaba 1.01wb JA
----------------
what's new:

1. Fix for process hanging in memory after game.
2. Switch to open-style play for variants.
3. Original search/eval/weights restored. (seem better)


Dabbaba 1.02wb JA
----------------
what's new:

1. Command line analysis functions restored 
2. Basic WB CC chess server commands added 


Dabbaba 1.03wb JA
----------------
what's new:

1. Epd parsing fixed 
2. Added ICS kibitz for pv output. 



Dabbaba 1.04wb JA
----------------
1. Ponder implemented 
2. A few small bug fixes


Dabbaba 1.05wb JA
----------------
Added search & eval parameters to 
Dabbaba.ini file, so now they are
adjustable for tuning.             


Dabbaba 1.06wb JA
----------------
Small bugfix for epd test results 
& some cosmetic changes.  
              


Dabbaba 1.07wb JA
----------------
1.Piece values & few more adjustable 
  parameters added to Dabbaba.ini.   
                       
2.Increased size of epd file buffer.
  Some long epds were not being read
  fully because input buffer was too 
  small & truncating them.                       



Dabbaba 1.08wb JA
----------------
1. Winboard commands 'setboard' & 'analyze'
   implemented. This is only tested functional 
   in Arena chess gui at the moment. (Arena much
   better for analysis anyway) http://www.playwitharena.com/


Dabbaba 1.09wb JA
----------------
1. Best moves/scores now displayed in
   Arena analysis mode.
                                            

Dabbaba 1.10wb JA
----------------
1. Wb force command implemented.
   Now Dabbaba can use gui opening books.



Dabbaba 1.11wb JA
----------------
1. Fixed bad bug where wb protover command
   wasn't being parsed properly in Winboard    
   resulting in setboard/analyze not working  


Dabbaba 1.12wb JA
----------------
1. Fixed 'Nightrider' variant support
   In this variant the knight (nightrider) can make long 
   moves in the same direction like bishops and rooks.



Dabbaba 1.13wb JA
----------------
1. Time control & eval changes by Jens B‘k Nielsen.
2. Changed Nightrider to use variant fairy and set knights 
   to use 'h' instead of 'n' piece representation internally.


Dabbaba 1.14wb JA
----------------
1. Added back full variant support. (read Dabbaba.ini for details)
2. New values fron Jens added to Dabbaba.ini


Dabbaba 1.15wb JA   (changes by Jens B‘k Nielsen) 
-----------------
1. Added quiet position/ply depth to Dabbaba.ini. 
2. Set hash tables to off by default (plays better - hash bug?).  


Dabbaba 1.16wb JA   (changes by Jens B‘k Nielsen) 
-----------------
1. Knowledge about possible pins
2. Get pieces near enemy king
3. Q-near changed to P-near...
4. Queen-near changed to pieces-near (also in dabbaba.ini)
5. Set magic_number via dabbaba.ini
6. Simple timedisposition - also a fischerclock



Dabbaba 1.18wb JA   
-----------------
1. Time control adjustment & pv output changes - J Ablett    
2. Adjusted some values  - J B'K Nielsen    


Dabbaba 1.19wb JA   
-----------------
1. Fixed time problem with ponder on.          
   Ponder is deactivated in program but was still affecting 
   time with ponder=on.
2. Jen's new fischer time incorporated into wb level command                            
3. Added new option to Dabbaba.ini to adjust time usage   
                               


Dabbaba 1.20wb JA    (changes by Jens B‘k Nielsen) 
-----------------
1. Adjusted some values in the evaluation     
2. New rules for connected rooks
3. Last pawn important if you are a piece behind
4. More search with passed pawns


Dabbaba 1.21wb JA     
-----------------
1. Added Shatranj variant support


Dabbaba 1.22wb JA     
-----------------
1. Time control fix


Dabbaba 1.23wb JA
-----------------
1. Evaluation bugfix   (Jens B‘k Nielsen)
2. Time fix           


Dabbaba 1.24wb JA
-----------------
1. Changes to Shatranj evaluation           
2. More time management adjustments


Dabbaba 1.25wb JA
-----------------
Removed some noise in the evaluation  (Jens B‘k Nielsen)


Dabbaba 1.26wb JA  (changes by Jens B‘k Nielsen)
-----------------
1. Removed a serious error:
   passed pawns were only seldom evaluated!!
2. Move pawns ahead in the endgame
3. Place rooks on the passed pawns files
4. Jim has corrected the hash-tables           



Dabbaba 1.26.2wb JA
-------------------
1. Stopped sending move as SAN. (more WB compliant)
2. Changed Shatranj piece letters from 'E'/'F' to
   'B'/'Q' to comply with existing standard.


Dabbaba 1.27wb JA
-----------------
Fixed a bug in Shatranj variant

     
Dabbaba 1.28wb JA
-----------------
Fixed winboard setboard command. Fen/epds
can now be loaded and played from that position.                                  

                                   

Dabbaba 1.29wb JA  (changes by Jens B‘k Nielsen)
-----------------
1. King safety extra important with queens on the board
2. Diminishing bonus for several passed pawns
3. Passed pawns lowered a bit in value
4. Move the most advanced passed pawns first 
5. Reprogrammed king_centre
6. Corrected errors in king_centre and king_corner
    

Dabbaba 1.30wb JA
-----------------
Winboard 'analyze' command fixed. Analysis
mode now works ok with 'Epd2Wb' & Arena.                                        


Dabbaba 1.31wb JA
-----------------
1. Better time usage. 
1. Shuffle chess (no castle) variant support.


Dabbaba 1.33wb JA  (changes by Jens B‘k Nielsen)
-----------------
1. Use more time at the level sec-pr-move.
2. Better use of info from selective search.
3. Make sure hashtables are not used. 



Dabbaba 1.40wb JA  (changes by Jens B‘k Nielsen)
-----------------
1.  Errors in analyzing files in dos-console mode corrected
2.  Real number of nodes/second now shown in fx Arena (looks wrong sometimes...)
3.  Magic=1 now shows total time for white and black in fx Arena (and other info)
   (both players time for the previous move are not included yet...)
4.  original timedisposition from 1998 reactivated (mate in x moves and Fischerclock 
    does not work yet) supplied with time_adjust from dabbaba.ini. This is now an 
    index(100) at the level x seconds per move
5.  Kingsafety in shantranj kingsafety was only excluded for white.
6.  Bonus for attacking empty squares next to the opponents king measuring the speed 
    of the pc.
7.  Improved advanced knowledge about (un)covered/attacked pieces and pins.
8.  Bonus for pieces near opponents king lowered (most for rook and bishop)
9.  Passed pawns at row 6 or 7 are more worth if the path is clear and the squares are 
    not attacked 
10. Bonus if the squares are covered by friendly pieces
11. Bonus for pawns at row 6 although they are blocked 
12. Extra bonus if blocking pawn is not covered
13. Move pawns more ahead in the midgame
14. Some pawnevaluation was deactivated (return true instead of return wert)
15. Pawnevaluation re-adjusted
16. Much better evaluation of mobility
17. Detection of almost trapped and trapped pieces
18. Evaluation of giving materiel for several pawns adjusted
19. Bonus for centralised knights and bishops 



Dabbaba 1.50a wb (changes by Jens B‘k Nielsen)
---------------

1.  Reduced value for knights at row 7 and 8
2.  Now shows best move, the score, the number of nodes,used time so far and nodes/second
3.  magic=1 gives info about the static evaluation of the position of the current move and a few other things
4.  pc-speed measuring adjusted
5.  Value of queen mobility>8 reduced from a half to a third 
6.  dabbaba.ini changed value for knights and bishops in centre from 8 to 16 - other values also changed......
7.  Always do pawnevaluation
8.  Move pawns ahead against the opponents king if my king is on the other side
9.  Move pawns ahead; especially early in the game and in the centre
10. default .ini values in dabbaba.c adjusted
11. Error with startmateriel in epd-positions corrected
12. Use of min_attack was often wrong - now corrected!
13. Affected (un)covered pieces/mobility/trapped pieces/pawnevaluation!
14. The Fischerclock now works; winboard max_time is used for all levels now
15. Better timedisposition when time is almost up
16. Opening tips adjusted
17. Random moves now works
18. Piece for 3 pawns etc - error corrected and a max limit set



Dabbaba 1.80d wb (Jens B N   [08-06-09])
---------------

Now with big hash tables - but still they are just beginning to work.....



Dabbaba 1.85 wb (Jens B N   [25-06-09])
---------------

1.  swhash=2 - only use full hash in the endgame
2.  adjusted gradually deepening
3.  don't use matesearch if secprmove<4
4.  mate-search 7-->3
5.  scored 24% againt Le Dame Blanche in 56 games (game/5minutes)



Dabbaba 1.92 wb (Jens B N   [03-07-09])
---------------


1. full use of improved hashtables
2. Fischer-level adjusted to avoid time forfeit (round 1 openwar)
3. max search depth expanded from 20 ply to 48 ply



// 1.95b

// update positions as final

// 1.95c

// better hash!

// 1.95e

// bishoppair 39 reversed

// 1.95f

// jbnrandom

// 1.95g

// jbnrandom 77777--->987654

// improved use of hash-hit

// removed mms that affected ply-2

// jbnrandom removed again (only 25% of hashtables was used)

// published as version 2.00



Dabbaba 2.00 wb (Jens B N   [10-07-09])
---------------
1. hashtables now work fine!
2. adjusted some minor errors and timedisposition. 



// 2.01

// make init-hash before calculating dos-testpositions

// 2.02

// many changes to is-move-a-sel-move

// 2.03

// new quiescence search!!!

// (2x.... 1x...) if (magic!=34) mms[]=vurd (selektiv vurdering)

// changed mms in cut-off.........

// and hash.hash_score_final equal 1 // Ã¦ndret 13 juli - fÃ¸r testet pÃ¥ !=2

// last_sel_ply=6; must be removed again

// and hash.hash_score_final equal 1 // Ã¦ndret 13 juli - fÃ¸r testet pÃ¥ !=2

// and (ply >= (quiet_depth + first_dynamic_sel_ply[ply]) // "=" added 13 juli 2009

// and quiet_position() equal true // or-->and 13 juli 2009

// 2.04

// only checks at the top of the quiescence search...

// recapture turned on (vurdering kaldes 2 gange......................................................)

// pawnevaluation changed - avoid pawns on row>4 in the opening

// 2.05

// queen mobility (diff_mobility*materiel_10_0/15) --> (diff_mobility*(20-materiel_10_0)/30)

// position is not quiet if there are advanced passed pawns

// gradually 8 from iteration 6

// 2.06

// only perform king-safety if (materiel_10_0>3)

// king safety adjusted

// gradually changed back to 4-5-6

// pawnevaluation - pawn attacks pawn considered

// 2.07

// pawn attacks pawn adjusted

// recapture disabled

// 2.08

// gradually=6

// 2.09

// if (sel_ply_now equal true) {happens[16]='F'; sel_ply_now=false;}

// 2.10

// rr=-1; //if (ply equal first_sel_ply-2) rr=-1; else rr=-2;

// last-sel-ply removed

// evt use of qdynamic removed

// magic 8 disabled

// 2.11

// remove first-dynamic.......

// gem-firts-sel-ply and gem-last-ply and count-sel-checks added

// 2.12

// nullmove default on

// sel-delay improved

// inactivated use of p[ply].swnullhash

// corrected error in nullmove (stalemate occured as realmoves was not set)

// 2.13 clean-up after 2.12 debugging (still a problem with stalemate...)

// 2.14

// new sw: nullmoveinthisline

// play a little faster

// 2.15

// nullmoveinthisline at each depth

// last-ply must not exceed max-ply

// also use sel-delay in the quiescence search

// 2.16 disabled qdynamic in quiescence

// break-downs still occurs....

// 2.17

// enabled qdynamic in quiescence - now with test for king-in-check and nullmoveinthisline

// occurs for castling and ep changed from max-ply to m-ply

// storage violation checks added

// only do read/write hash in lines without nullmove

// 2.18

// bishoppair 42: don't use nullmove

// less sel-delay at few moves

// 2.19

// ant-sel-ply 6-->5

// qdynamic - don't go to l1

// 2.20

// swhash=79 : also use hash for nullmoves

// 2.21

// fix about pseudomove and realmoves........ stalemate seems to be removed...

// ant-sel-ply 5-->4 - quies needs both alpha and betha...

// don't set sel-move-now=true when pseudomove is true

// 2.22

// Prevalue: bonus for capturing the piece that has just moved - 25-30% speed-up!

// 2.23

// more extended search by promoting to a queen

// magic 200-350 finds the best value for simple killers

// trace: prevalue and hash both optional

// 2.24

// piece vs 3 pawns - piece upgraded (250->200)

// bonus 70 for being ahead in a pawn-endgame

// improvement of w-prevalue

// much hanging and crazy moves in match against Myrddin

// 2.25

// older hash-items only used to pick up the best move... but still some hanging moves...

// more improvement of w-prevalue - find-direction, magic.....

// 2.26

// fix w-prevalue

// fix for preval-to

// 2.27 b-prevalue is ready now

// keep Q back in the early game

// opening-limit 2->3

// quies: all checks, fewer captures

// quiet position - ignore passed pawns

// sel_vurd_done implemented (returns many 0 scores...)

// 2.28

// pawn attacks piece is again a selektive move...

// better reorder of simple killers

// at last ply evaluate the exchange value of the piece just moved

// - taken from the prevalue of moves

// 2.29

// only use the best selektive moves

// 2.30

// magic 2, 11, 12

// mainline always out - hanging problems with promotion...... made a work-around

// bishoppair=38: don't show mainline

// 2.31

// magic 14: include pawn attacks piece as a selektive move

// 2.32

// less to sel-delay at promotions - the searchtree explodes

// 2.40

// sel-delay changed - more for few moves; less for promotion

// fewer captures in quies

// b: changed sel-delay

// d: changed sel-delay

// 2.41

// JA-changes included

// old comments from early july inserted again

// SEE made

// 'singular extension' with sel-delay

// 2.42

// finished SEE in prevalue

// 2.43

// corrected errors in SEE

// 2.44

// magic 11 reversed; magic 12 removed

// 2 x 'and (nullmoveinthisline[ply] equal false or swhash==79)' removed

// - hash read and update after a nullmove is always done now

// prevalue calculation of fr-sq reused

// old-pre and -vu removed

// magic 11 reversed again

// 2.45

// magic 2 reversed

// 2.46

// Published
// 2.47

// corrections and speed-up in pre-value

// 2.48

// corrections in pre-value

// 2.49

// pawns are also checked for quies now

// 2.50

// more value for rooks on the same file as passed pawns

// - a bonus if they are behind the pawn

// pawns are NOT checked for quies - slows the search too much

// 2.51

// sel-delay now uses prevalue-information

// 2.52

// sel-delay adjusted

// 2.53

// all selektive captures are put in the movetable to be prevalued

// correction about first and last sel ply

// 2.54

// only try sel captures that does not make the material balance worse

// bonus for capturing just moved piece lowered because prevalue uses SEE now

// 2.55

// only try sel moves by passed pawns with little materiel on the board

// improved disctrace

// 2.56

// higher limit for qdynamic the first 2 iterations

// 2.57

// always make prevalue... but not at last ply

// adjustments to sel-delay (no bonus for captures - are included in prevalue)

// 2.58

// checksearch reinvented: only consider checks after depth 6 in the sel search

// 2.59

// only evaluate materiel in the check-search

// sel-delay adjusted

// a queen next to the opponents king is probably a good check

// 2.60

// corrected a few minor things

// scores 77% against 2.46 in 44 games!

// 2.61

// sel-delay is now adjusted down by bad moves (give away pieces)

// assured sel-delay is used before last-ply is reached

// changed fade-out in checksearch

// checks as selektive move are given a bonus in prevalue

// 2.62

// 12000-->15.000

// only prevalue-to in checksearch

// more disctrace-info on sel-delay

// trace can be done on specific lines

// go one full ply further down if dif-materiel< 700--->1300

// store in gem-first-sel-ply 


// 2.63
// LMR - late move reductions

// 2.64
// sel-delay - extra bonus for few moves up to depth 10
// LMR: only done for depth less than first-sel-ply - 2, but stronger
//    if (ply<(first_sel_ply-2)    and magic==7777) 


// 2.65
// LMR turned on again - with test for captures and king in check
// LMR is now done without sel-delay
// UPS - did not check the move-pointer

// 2.66
// More dynamic LMR - reduce depth several times in a line

// 2.67
// LMR - test for king-in-check at ply-1 - not at ply

// 2.68
// sel-delay limits changed

// 2.69
// passed pawn is stronger if it is supported by a queen
// more knowledge about positions that are hard to win
// Bishops on different squares leads often to a draw
// Hard to win KR<>KRp
// If you are much ahead trade off queens to avoid 3xrepeat

// 2.70
// LMR: limit 1-->3, and pawnmoves to row 7/8 do not allow lmr
// Adjustments to hard-to-win
// checks are given more prevalue (+350)
// scored 45.5 / 100

// 2.71
// checks in prevalue: 350----> 125
// checksearch 6--->4 (the same as ant-sel-ply...)
// fsp-1 reduction invented 
// scored 42.5 / 100

// 2.72
// checksearch og ant-sel-ply: 4-->6
// scored 33.0 / 100

// 2.73
// checksearch og ant-sel-ply: 5
// scored 32% (27/84)

// 2.74
// checksearch og ant-sel-ply: 5-->4
// checks in prevalue: 125----> 350
// kings before passed pawns - especially the enemy king
// scored 40.5 / 100

// 2.75
// checksearch replaced by ant-sel-ply  
// more info out


//5.00
// dab500 removed silly moves in the deep search 
// of dabbaba 4.44, and now it scores 68% in 150 games!!
// The old version 2.62 scores 26/100 against Rybka4 (reduced to 2% strength).
// Version 4.18 scores 40/100.

















