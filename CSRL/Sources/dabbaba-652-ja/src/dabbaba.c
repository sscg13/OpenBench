///////////////////////////  D A B B A B A  /////////////////////////// 


#define     VERSION         "6.52 JA"
//define     VERSION         "6.51 AllMPC, hash_score_final!=11, ScoreToHash, +pawnBigloss, biglossONLYinPrevalueForMovingPiece, wvalue=0, vurdOldFix, KingNearPawn2, prevalPromFix, HASHELEM 512K, scoreSameMPC, kingcentre3to5, fnhashdepth int to char mm, use matehashscores, mainlinetjek, narrow012 - DevCpp"
#define     BUILDDATE       "16-08-2012" 

// kongen skal søge mod centrum:
// 8/8/8/8/3k4/8/6r1/1K6 w - - 0 1 am Kb1a1; spilles op til depth 7 hvor matten ses
// 8/8/8/k7/8/8/6r1/1K6 w - - 10 116 bm Kb1c1; 
// 8/8/8/3k4/8/8/8/1K4r1 w - - 18 120 am Kb1a2;
// 8/8/8/8/3k4/6r1/1K6/8 w - - 22 122 bm Kb2c2;
// 8/8/8/8/4k3/6r1/K7/8 w - - 24 123 bm Ka2b2;

/*
STS7 pos 6
1q1rb1k1/5p1p/p3pnpb/P1r5/2B1P3/1P3P2/2R1N1PP/R2NQ2K b - - bm Bb5; id "STS(v7.0) Simplification.006"; c0 "Bb5=10";


hash78 v-sel 74 ikke godt
NODES=     124    
  25 106  h6d2[1],12(mms=12) preval:317 (H-read:       138719 m= `/`/ 0 0 -99 -99 0) // 
s 25 106    c2d2[2],-29999(mms=-30078) preval:403 (H-read:       136839 m= `/`/ 0 0 -99 -99 0) v-sel=470 12 -29999 c5a5 skippes(men=100 score=12 w=10186 b=9796 mat=565) f6e4 skippes(men=100 score=12 w=10186 b=9796 mat=565) b8h2 skippes(men=100 score=12 w=10186 b=9796 mat=565) b8b3 skippes(men=100 score=12 w=10186 b=9796 mat=565)
S 25 106    : d8d2[3],12(mms=470) preval:-105 (H-read:       473100 m= `/`/ 0 0 -99 -99 0) v-sel=-159 -159 12
S 25 106    :   e1d2[4],-159(mms=-159) preval:599 (H-read:       456820 m= c5c4 74 0 59 4 11) v-sel=74 12 -159 c5a5 skippes(men=100 score=12 w=9696 b=9306 mat=565) f6e4 skippes(men=100 score=12 w=9696 b=9306 mat=565) b8h2 skippes(men=100 score=12 w=9696 b=9306 mat=565) b8b3 skippes(men=100 score=12 w=9696 b=9306 mat=565)
S 25 106    :   : c5c4[5],H!,12(mms=74) preval:-30002 (H-read:       146325 m= W0W0 74 0 56 5 14) v-sel=74 74 12 makeCO
UP(5)

hash1 v-sel 484
NODES=     131    
  25 106  h6d2[1],12(mms=12) preval:317 (H-read:       138719 m= `/`/ 0 0 -99 -99 0) // 
s 25 106    c2d2[2],-29999(mms=-30078) preval:403 (H-read:       136839 m= `/`/ 0 0 -99 -99 0) v-sel=470 12 -29999 c5a5 skippes(men=100 score=12 w=10186 b=9796 mat=565) f6e4 skippes(men=100 score=12 w=10186 b=9796 mat=565) b8h2 skippes(men=100 score=12 w=10186 b=9796 mat=565) b8b3 skippes(men=100 score=12 w=10186 b=9796 mat=565)
S 25 106    : d8d2[3],12(mms=470) preval:-105 (H-read:       473100 m= `/`/ 0 0 -99 -99 0) v-sel=-159 -159 12
S 25 106    :   e1d2[4],-159(mms=-159) preval:599 (H-read:       456820 m= c5c4 74 0 59 4 11) v-sel=484 12 -159 c5a5 skippes(men=100 score=12 w=9696 b=9306 mat=565) f6e4 skippes(men=100 score=12 w=9696 b=9306 mat=565) b8h2 skippes(men=100 score=12 w=9696 b=9306 mat=565) b8b3 skippes(men=100 score=12 w=9696 b=9306 mat=565)
S 25 106    :   : c5c4[5],H!,12(mms=484) preval:-30002 (H-read:       146325 m= W0W0 74 0 56 5 14) v-sel=74 74 12 (NBM-mms(74)) makeCO
UP(5)
*/ 


// LAV RETTELSE I w_find_start_SEE(to)........................................

// wvalue=0, timetest 58sec med denne; 73sec uden! 
 
// tjek size of hash er lig med konstant....

// 6.28 spillede med 512K hash... scorede 35%

// 8/5k2/8/4K3/3B4/8/P5p1/8 w - - 2 59 bm Ke5d6;  løber forkert hjørne...

// hashdepth med first-sel-ply isf iteration scorer kun(???) 32% i 39 spil

// king_centre is not really used...

// version 6.06B pr 6 juni scorede 40% - opdateres med rettelser frem til 4 juli

// dotest==2 : ?????
// dotest==3 : tjek score78
// dotest==5 : any-sel-moves
// dotest==6 : hwritefejlscore
// dotest==7 : plus3
// dotest==8 : hashmovemissed
//------------------------------- filtrace på det hele?

// nulstil castle (normal-chess) før 2-compute... er gjort... giver stadig forskellige resultater......



// helt fjerne final-test ved 2fix2???? 01-07-2012



//  undonr==-40  // never hashwrite from mainline... fix that




//     v-=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*wklin)/2)/100;    dette giver fejl i timetest pos 2
//     v-=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*tabrow[sqwk])/2)/100;   endg=369!!
//     v+=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*bklin)/2)/100;
//     v+=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*tabrow[sqbk])/2)/100;

//    if (dotest>0 and ply > last_ply)
//	{  printf("  ****ply > last_ply****  "); //  shop(); 

// excluded right now:
//    v+=(((mobility + (mobility_free_sq / 2))* wmobil) / 8);
//    v+=((sum_centre*wcentr*materiel_10_0)/80); 
//  vbonus 

// fjernet LPNoCheck............

// SkalFjernes quiet pawn.....

//   if (ply>4 and dotest!=7) // 3 checks in a row indicates a draw is near...

// bishoppair 24 vendt!!! Ret doku!!

// hash: brug first-sel-ply i stedet for iteration - (70+iteration-(3*ply)) 

// hvorfor kommer M (fejl i hashmove) op i happens [0]?

// får qtrace print_line( til at blive udført?

// dukker op i start-pos: ***pointer>mobilitet***

 // dab 5.67 scorer 24% mod Alf i 84 partier

// determine scoreagree earlier to avoid make_move and vurdering()......

//	   if (swhash<         -78      // much slower with +78 hmmmmmmm   gprof!!
// opdat-hash - gem final14 koster 12 sekunder i timetest????????


// OK at blande.... (undgå at blande 4 og 14 når der skrives hash og hentes fra hash?!?) 


// Pelle compiler får dabbaba til at gå ned efter mainline...
// fejl i mainline... skippet med leave3 - sker ved: mline4 mainline=
// tjek med hashmove_is_wrong....

// fund af en mat skal cancle en selektiv score!

// aldrig overskrive en mat-hashscore (der vender rigtigt mht b/w) med en dårligere værdi 


// ikke prøve andre træk hvis der er fundet en mat i 1 træk
// hvis der er fundet en mat så sæt lastply til denne dybde    OK!!!

// vurd_a2(??) har en underlig værdi i opening()????


// skal Qxf7++ skippes?   (e4,Nf6 Bc4,Nxe4 Nc3,Nxc3 Qh5,Na4)   JA - som et slag der ikke er stort nok!
//
//    :   :   : d1h5[7],0(mms=0) preval:10 (H-read:        16544 m= `/`/ 0 0 -99 -99 0)
//    :   :   :   c3a4[8],29993(mms=30084) preval:64 (H-read:       255102 m= `/`/ 0 0 -99 -99 0) v-sel=-401 0 29993 c4f7 skippes(men=100 score=0 w=10416 b=10816 mat=-225) >>>>>>h5f7 skippes(men=100 score=0 w=10416 b=10816 mat=-225)<<<<<<< h5h7 skippes(men=100 score=0 w=10416 b=10816 mat=-225)
//S   :   :   :   : h5f7[9],0(mms=-401) preval:1039 (H-read:       439598 m= W0W0 29991 0 49 9 1) Check! mpt=stop,gotoHer while v=mate! movepointer=stop,sth=29991 mmax 29991 0 NBM(29991) Ecut UP(9)<sth>:29991 (H-write:       439598 m= W0W0 29991 0 49 9 1)Once-mpt=125  d2-d4,-31987  b2-b3,-31987  b2-b4,-31987  h2-h3,-31987  h2-h4,-31987  f2-f3,-31987  f2-f4,-31987  g2-g3,-31987  g2-g4,-31987  c2-c3,-31987  a2-a3,-31987  a1-b1,-31987  c4-b5,-31987  c4-a6,-31987  c4-d5,-31987  c4-e6,-31987 
//





//readsw er nu global...

// scorer mindre (kun 25%) pga skill60,40 or any-sel-ply or writehash>intmax or oldnew=0(hashhit)  

// skæv fordeling black-white af nohashhit?

// tjek realmoves og mobilitet....
// void make_move_array_basis():    mobilitet[ply]=move_point; realmoves[ply]=move_point; 
	
	
//     if (hash.hash_fr>=a1) oldnew=0; else   // hmmm, if there is no hit.....
// stor forskel i timetest for hvid og sort (den der starter?)


// skære mere af dybt i selektiv search 

// mangler new_best_move_only_mms() ved mat/pat?


// 5.73 uden pawnquiet og discovered - 2xParentesfejl
// "333" giver 60% i ca 85 games
//  531 giver 52% i 49 games DevCpp kørte samtidig...??????? 
//  421 giver 50% i 85 games DevCpp kørte samtidig...? 
//  311 giver 48% i 78 games DevCpp kørte samtidig...
//  543
//  321 giver 28% i 46 games

// DevCpp   543 giver 50% i 39 games 
// DevCpp   321 giver 43% i 57 games
// DevCpp  ´333´ in the old ver 573 giver 37% i 68 games - pelle-compile gav 60%....

// fejler 4 stilling: 8/5p2/p7/1p2k2p/1Bn1p3/P5P1/4KP1P/8 w - - 2 41 am Ke2f1;bad
// ke2-f1 giver forskellig vurdering i ply 1 i de første 3 iterationer:
//    pawn=12 14 12
//    mob=4 7 7 
//    endg kan også variere 


   //if (*to>h8) /* ved forvandling skal to-feltet beregnes */
     //{oldto=*to; unpack_promotion(to, &to_9_10_11, &man);
      //if (*fr>h6) *to=*fr + to_9_10_11; else {*to=*fr - to_9_10_11; man=0-man;}

      //if (discztrace>0 and ply<=discztrace) 
		 //fprintf(fp," to+man=%d,%d,%d,%d", *to, man, to_9_10_11, oldto);

// i bondeslutspil er (K)blokering af fribønder (en eller 2) meget værdifulde

// i bondeslutspil bør alle træk med fribønder give prevalue og være selektive træk... 


// i prevalue - springe noget over i checksearch?!



// hvorfor giver dab score > 4 ??????

//FEN: 2rr2k1/1q2Qppp/p7/P3pN1P/1p2b1n1/1B1n1N2/1P3PP1/2R1R1K1 w - - 0 1 

//Dabbaba:
   //1	00:00	          68	68	+4,95	e7b7 495 1/56 happens= .1.....7........... mat=7/10 sel=4,4 hash=1 score: 495 v=1339 7/10 sel=4 pawn=-22 rook=-18 38 28 -39 -53 mob=45 saf=-9 (55,-70) bonus=28 nearK=-2 cen=-32 pin/cov=-8 endg=311 3paw=96 mat=950 n=68 time=0.00 mainline=e7b7 e4b7 f5e7 g8f8
   //1	00:00	         202	20.200	+10,05	c1c8 1005 3/56 happens= .1.....7........... mat=7/10 sel=4,4 hash=1 score: 1005 v=544 7/10 sel=4 pawn=-46 rook=25 61 25 -39 -10 mob=76 saf=-9 (55,-70) bonus=12 nearK=11 cen=-36 pin/cov=10 3paw=96 mat=405 n=202 time=0.01 N/S=20200 mainline=c1c8 d8c8 f5h6 g4h6
   //1	00:00	         253	25.300	+10,48	b3f7 1048 5/56 happens= .1.....7........... mat=8/10 sel=4,4 hash=1 score: 1048 v=-113 8/10 sel=4 pawn=-33 rook=-22 42 28 -43 -59 mob=21 saf=0 (55,-54) nearK=12 cen=-53 pin/cov=-25 QbackOp=-13 n=253 time=0.01 N/S=25300 mainline=b3f7 g8h8 e7b7
   //2	00:00	         923	92.300	 0,00	b3f7 0 1/56 happens= .1.....7........... mat=8/10 sel=4,4 hash=1 score: 0 v=-88 8/10 sel=4 pawn=-33 rook=-7 28 64 -43 -59 mob=28 saf=3 (55,-51) nearK=12 cen=-53 pin/cov=-25 QbackOp=-13 n=923 time=0.01 N/S=92300 mainline=b3f7 g8h8 c1c8
   //2	00:00	       2.908	72.700	+0,45	f3e5 45 3/56 happens= .1.....7....B...... mat=8/10 sel=4,4 hash=1 score: 45 v=-31 8/10 sel=4 pawn=-24 rook=14 64 41 -43 -42 mob=28 saf=-13 (55,-73) nearK=10 cen=-36 pin/cov=3 QbackOp=-13 n=2908 time=0.04 N/S=72700 mainline=f3e5 d3c1 f5h6 g4h6 b3f7
   //2	00:00	       4.426	73.766	+2,10	e7b7 210 11/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 210 v=1316 7/10 sel=4 pawn=-51 66 25 -39 -53 mob=52 saf=-10 (55,-73) bonus=28 nearK=-2 cen=-36 pin/cov=-22 endg=311 3paw=96 mat=950 n=4426 time=0.06 N/S=73767 mainline=e7b7 e4b7 f5e7 g8h8 c1c8
   //3	00:00	       7.891	65.758	+2,54	e7b7 254 1/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 254 v=1316( happens= .1.....7....B......) 7/10 sel=4 pawn=-51 66 25 -39 -53 mob=52 saf=-10 (55,-73) bonus=28 nearK=-2 cen=-36 pin/cov=-22 endg=311 3paw=96 mat=950 n=7891 time=0.12 N/S=65758 mainline=e7b7 e4b7 c1c8
   //3	00:00	      14.270	71.350	+5,00	c1c8 500 7/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 500 v=531( happens= .1.....7....B......) 7/10 sel=4 pawn=-48 rook=25 25 61 -39 -10 mob=68 saf=-11 (55,-73) bonus=12 nearK=11 cen=-36 pin/cov=9 3paw=96 mat=405 n=14270 time=0.20 N/S=71350 mainline=c1c8 d8c8 e7b7 e4b7
   //4	00:01	      25.270	70.194	+4,94	c1c8 494 1/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 494 v=531 7/10 sel=4 pawn=-48 rook=25 25 61 -39 -10 mob=68 saf=-11 (55,-73) bonus=12 nearK=11 cen=-36 pin/cov=9 3paw=96 mat=405 n=25270 time=0.36 N/S=70194 mainline=c1c8 d8c8 e7b7 e4b7
   //5	00:02	      66.522	67.193	+5,38	c1c8 538 1/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 538 v=531 7/10 sel=4 pawn=-48 rook=25 25 61 -39 -10 mob=68 saf=-11 (55,-73) bonus=12 nearK=11 cen=-36 pin/cov=9 3paw=96 mat=405 n=66522 time=0.99 N/S=67194 mainline=c1c8 d8c8 e1e4
   //6	00:11	     216.697	18.133	+4,25	c1c8 425 1/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 425 v=531 7/10 sel=4 pawn=-48 rook=25 25 61 -39 -10 mob=68 saf=-11 (55,-73) bonus=12 nearK=11 cen=-36 pin/cov=9 3paw=96 mat=405 n=216697 time=3.18 N/S=68144 mainline=c1c8 d8c8 e1e4
   //7	00:33	     920.723	27.467	+2,71	c1c8 271 1/56 happens= .1.....7....B...... mat=7/10 sel=4,4 hash=1 score: 271 v=531 7/10 sel=4 pawn=-48 rook=25 25 61 -39 -10 mob=68 saf=-11 (55,-73) bonus=12 nearK=11 cen=-36 pin/cov=9 3paw=96 mat=405 n=920723 time=13.43 N/S=68557 mainline=c1c8 d8c8 e1e4

//Rybka 4 960 w32:
  //15	00:40	   2.694.038	67.010	+3,15	Re1d1 h7h6 Rc1xc8 Rd8xc8 Qe7xb7 Be4xb7 Rd1xd3 Kg8f8 Rd3d1 Bb7xf3 g2xf3 Ng4f6 Bb3xf7 Rc8c5 Bf7e6 Rc5xa5 Rd1d8+ Nf6e8 Rd8d7 Ra5a1+ Kg1g2 a6a5 Rd7f7+ Kf8g8 Rf7xg7+ Kg8f8 Rg7d7











// lav flere cutoff baseret på vurdering og materiel

// umuligt at hashindex 1 og 2 bliver ens for flere stillinger....

// skal hash depth laves bedre? Er gjort......



// sættes pseudomove ikke op for bondetræk?

// timetest tager 2,5 sec længere de efterfølgende gange.........
// gentagne beregninger er forskellige selv om alt er nulstillet...

// prøv at udskrive ' HT ' eller ' 63% ' når henttid udføres...... helst flest til sidst....

//delvis quiet på bønder    //pawnquiet.... ikke noget at hente...

// skal vide at D mod T + L/S er remis...
// skal vide at D+S mod D+B er remis...
// skal vide at L+B mod L/S er remis...

// tjek om forvandling bliver fanget som is-move-a-check 

// kig straks efter om hashhit og sæt oldnew til 0 ved hit - og evt droppe al prevalue... 
//         oldnew9 giver ikke noget...

// hvis fr tidligere var pseudomove, så tjek for det... (simple kill metode...)

// ikke bruge hash hvis ply>iteration og movepointer[0]>3 - giver ikke noget...

// sel depth dynamisk - nogen effekt?

// fjern kode: konge truet af bønder....

// dabbaba 5.50 hash1 sel7 og discovered check 37% rybka 

// dabbaba hash1 sel4 43% rybka

// dabbaba - rybka   37%       -92   104 spil
// dabbaba - alf     21%      -230    77 spil
// rybka - alf       36%      -100    59 spil 

// fjern kongetræk som går i skakkens retning (og ikke slå skakgivende brik) 
// aktiver fjern-pseudomoves og se hvad der ikke bliver fjernet... 

// lav ting ved ændret bishop value
// * eval = diff i pseudomoves
// * find varianter som måske kan fjernes (movepoint>20, skip 10.000 nodes)
// * kør med gl, ny eller mix af prevalue

// prøv ting i speedtest 

// efter omlægning af attack-tabeller kan ply pludselig blive større end last_ply: if ( ply >= last_ply 
// fang og tjek den med shop


// is-sel-move( kan nu evt udnytte begge attack-tabeller...)

// er det hurtigere at generere alle træk (også når man er i skak) og undo pseudomoves senere
// (konge går i skak fjernes i prevalue)
// ender med at fx bonde slår konge :o(   

//int is_move_a_check( char *fr,  char *to)
// TJEK med shop:  bemrk at ved ply==last_ply er trkket udfrt p brttet....  
 
//  ????????????? beep hvis der ændres i :    if (to equal preval_to) pre_value+=pre_val(+100);

// startstilling giver forskellige resultater.... har gjort det i lang tid...

// tt 27.84
// ved hash-pre-hit gå til slut-prevalue for at spare tid...
// tt 23.09
// ikke skippe nogen af de første 3 træk
// tt 20.89 
// skip færre hashmoves hvis de har givet en ok score 
// tt 19.90
// ud med preval fr 
// tt 19.95
// optimeret is-move-a-check og intmax100
// tt 18.54
// ombytning af attack / ply>=last-ply lap
// tt 23.43 ??
// rettet fejl med discard og move-pointer -1
// tt 21.55
// fjernet happens-11-A  
// tt 19.44
// brug af b/w-quiet-position (info fra make-only-attack)  :o( 
// tt 19.96 ??
// quiet - også bruges på bønder...
// tt 20.08
// hop straks ud ved pseudomove
// tt 19.86
// mindre multiply i generate pawn moves...
// tt 20.16 ??
// discovered check is also a check
// tt 20.05
//// fjern pseudomoves i prevalue
//// tt 21.01 ??
// rettet tilbage + lille justering
// tt 20.03

//dynamisk sel depth (ikke dynamisk hash)
//tt 22.12  ??

//tt 25.38 hash1
// depth=70+iteration-(3*ply))
//tt 25.83 ??
// set hash.fr=3 when we know it is bad
// tt 24.62
// tjek om hashtræk er valide (2x)
// tt 24.29
// optimeret (1x)
// tt 24.26 


// fjern rokade-træk som sel træk hvis tårnet ikke giver skak

// dan alle træk (selv om man er i skak) og fjern dem som pseudomove

// kald mofka fra is-move-a-check (men så skal der leveres felter tilbage) 


// IKKE skippe dårlige prevalue træk hvis score er langt fra score_previous_iteration...



// i ply zero fjernes pseudo-moves ikke mere...
    //dummy_search=true;
    //remove_evt_pseudomoves();
    //dummy_search=false; 




// dab419 uden null scorer 39% mod rybka (game/3min)   

//                        and ply>88    // disables nullmove

// meget dårlig score med magic=0 ?????  

// dab418 - hash1 vinder med 64.5/100 over hash78 (JA-version) 

// dab417 scorer 40/100 med både hash78 og hash1!!

// mere LMR (LMR[ply]-=2; normalt -=3 og 41%/100) giver kun en score på 31.5/100
// ingen LMR giver 39.5/100

// med magic 7 (ingen null-moves) scorer dab414 kun 12% i 26 spil

// X-pos   r3brk1/p6p/2p2p2/2Pp1p2/3QqP2/P2N4/1P4PP/R4RK1 w - - 0 1 bm ; dab played Nd3-f2??? Hash78

// Også LMR i den selektive search

 // tt-6 giver beep med hash1 og pawn10 - ikke med hash78 

// PosX-pawn12NoBEEP-pawn10BEEP

// X-pos tt-7   r4rk1/1bqn1pbp/pp4pB/4p1Nn/P3P2Q/2NB4/1PP3PP/R4RK1 b    // giver beep

// W-pos {strcpy(xxx,"3qk2r/prp1bpp1/4pn1p/8/1p1PN3/6P1/PPP1QP1P/R1B2RK1 w ");  // dab406  Bc1e3?? hash78 beep loop find-move-index
// dabbaba går ned med magic7 (ingen nullmove) i denne stilling

// timetest pos 6 giver beep med hash78 - også med hash1... 

// version 3.99 scores 26.5/100 with hash78

// version 3.97 scores 47.5/100 with hash=1 (scores 17% with hash=78)

// disabled: only materiel evaluation when iteration==2

// disabled: use of prevalue_to_for_last_ply

// moveorder/value ikke ok i iteration 6 i Qd4-position 

// lav evt-cut-off der hvor der testes på make-cut-off?!? 

// hash.depth mere nuanceret - full eller selektiv search...

// ved nullmove skal hashkey switches med black/white - er vist OK...

// ikke lave nullmove hvis der er et godt prevalue træk (hash!)

//Nc3-d5??? stilling: trækket foretrækkes i iteration 5
// kørsel uden null-moves giver DYYYYT DYYYYYT (magic 7) 
// trækket kan genskabes!

// hvor tit tjekkes tiden... for ofte?

// i bondeslutspil kan træk sorteres fra.....

// valgte træk udskrives i print_best_move_ply_zero - ??? 

// hop ud lidt senere som det var før (tjek 3xrepeat mm) 

// compilere andre versioner - lav kopi af projekt fx dabbaba3
// start - open fil - indlæs c-version
// tilføj den i projekt/add files
// i højre vindue markeres andre c-filer med Exclude 


 //  if (mobilitet[ply]==0 and is_this_a_sel_ply[ply]==1) mms[ply]=vurd;  // hmmmmmmmmmmmmmmm
 // bliver ikke gjort hvis der er pseudo-legal moves...
 
/* 

magic number
============
1: display information upon console and in Arena
2: play with materiel-only in the selektive search - noget andet også?!?
3: ?     iteration 1: no cut-off; try all moves
4: eventually skip pawn evaluation
5: don't make extra make-array-ply-zero
6: no change side by non-quiet positions
7: disable nullmove (seems to slow dabbaba if turned off, but works bad in some positions - ok from ver. 2.12!?)
8: DISABLED.... making garbage: ant_sel_ply=ANTSELPLY+w_antselply; last_sel_ply=ant_sel_ply;
9: try to return from vurdering() with an old value....
10: don't use hash in prevalue
11: don't remove some low-prevalue selektive moves
13: ?   don't display ++-+-+...... line
14: include pawn attacks piece as a selektive move
21: use the info from the previous iterations selective search
22: initialize hash before each move...

23: don't use gem_sel_vurd - always 30111
24: use positionel selektivitet
25: make tpo-cut
26: don't use kpk knowledge
32: hash - change some nofinnal to finnal
33: only try recapture
24??????: use hashinformation if same position is met again
34: set mms=vurd() selektiv vurdering
44: show SEE values 
45: activate the dynamic discztrace
46: don't remove any moves in the checksearch 
  

>999: henttid()......
100-112: only return a part of the evaluation
200-350: value for simple kill
400-499: values for pre-value
    
                         //       printf("  3 allow more than one quiet move in each line\n");
bishoppair=29: if (bishoppair==29) minimax(); - hvor score_is_found er sat op  
bishoppair=27: print line and stop if mms-score is min/max
bishoppair=26: print mms values (use it with info_out > 0)
bishoppair=23,24,25: ..................
bishoppair=22: don't use nullmoveinthisline
bishoppair=21: prevalue=zero (use it with magic 100-112...)
bishoppair=19: don't use hash-hit on identical positions
bishoppair=18: don't show mainline (BEEEEEP) 
bishoppair=17: don't use LMR
14,15,16 - passed pawn moves... 
bishoppair=13: don't give seldelay to passed pawns
bishoppair<13: experiment with passed pawns 

Happens (used to track where Dabbaba has been in its calculation)
=======
I: storage violation
1: hashtables are used
2: make-real-move / hash (has occured)
3: midnight-problem (occured 26-10-08 at 23.00 when human had been thinking for 1h45m....
4: mainline
5: mainline
6: mainline
7: fischerclock        + mainline........
8: x moves in x min
9: secprmove
0: mms[ply]>int_max or mms[ply]<int_min
A: mms repareret efter pseudomove2 
B: HwriteFejlScore
C: vurdering er ikke lig med hash-score......
D: vurdering - recapture
E: quiet not zero
F: sel-ply-now is true at the wrong place
G: qdynamic1
H: qdynamic2


*/


// tjek alle  // mv0x

// skal cut-off udføres hvor magic equal 25 - så går timetest fra 67 til 59!

// udføres minimax() lige det antal gange den skal?

// opdater mms når hash-hit findes hvor score kan bruges...

// bruge hash i selektive træk når mms er helt ok?!

// 111 skal være 1 når new_best_move_only_mms() er tilrettet

// bonde truer bonde er ikke et selektivt træk


// hvis 10 træk tilbage af 50-move rule, så brug den til tidsdisponering
// hvis der kun køres 2 iterationer - så kør med fuld evaluering?!

// brug happensmove og happensgame...

// prevalue mangler at teste, om flyttet brik er truet bagfra (wp10/bp10)

//       if (valg equal 'O')   // hard-coded position
//      {strcpy(xxx,"2r5/pp1qrpk1/2n2np1/1P1p3p/N2P4/P3NP2/3Q2PP/2R1R1K1 b ");   // Nc6e5;Dab357 played this
// check the search; try Nd8 and Nb8 before Ne5
// if the score drops try the remaining moves
// After Qd6 is Nf5+? in the hash....?



//  {pre_value=int_max+2;        ++tv_hash_pre_va_hit;   -    giver tit 

// 3.19 freibauer fordoblet, mere hvis rook=7 (og k=8), mere bauercentrum, mere queen-opening
// 3.19  scored 3.5 /100 against Rybka4-10%, but had some good games...
// 2.62  scored 26  /100 against Rybka4-2% (game in 4)
// 3.19  scored 27  /100 against Rybka4-2% (game in 4)
// 3.23f scored 22.5/100 against Rybka4-2% (game in 4) (with new and incomplete rook-evaluation)
// 3.23f scored 23.0/100 against Rybka4-2% (game in 4) (with new and incomplete rook-evaluation and LMR)

// sel-delay (til fribønder og) hvis mobil<>kingsafety er store

// safety - (lange) åbne linier ind til (og omkring) kongen 

// bondegaffel er et selektivt træk 

// løberslutspil - bønder på løberens farve...

// er def af ruckstaendiger bauer ok - bønder længere tilbage...
// a2a4 kan dække b5....   blokerede bønder...f

// prøve (igen) kun at køre med materiel vurdering de sidste iterationer
// - evt kun når score < -300.

// prøve at lade seldelay kun bruges til at udvide selektiv search 

// play opening without book

// er LMR helt fjernet... nej, men kan fjernes med bishoppair 17 (LMR timetest 90 sec mod normalt 143 sec).
// Dab 318 med LMR scorer dog kun 2% mod Rybka(10%) over 100 spil.

// fjern felter med Check_search

// er brug af ant_sel_ply korrekt...


// dab 306 slår dab 262 med 54.5/100 (game in 4)
// dab 306 med ny ini-file slår sig selv med 27-14 (66%)
// dab 306 med ny ini-file slår dab 262 med 40.5-37.5
// dab 306 med ny ini-file taber med 8/100 til Rybka4(10% kraft)

/*
Analysis from C:\Users\Fam Nielsen\Desktop\Dabbaba development\ppawn.EPD   
13-10-2011 12:23:17 Level: 30 Seconds
Analyzing engine: Dabbaba

1) Ng4xh2;Dab 306 playe 
    Avoid move: Ng4xh2(?)
    Best move (Dabbaba): Ng4-f6
    OK! Found in: 00:02
      2	00:00	         633	633	+0,31	g4h2 score: -31 v=-44 pawn=42 mob=8 nearK=-12 endg=18 mat=-100 n=633 time=0.00
      3	00:00	      56.969	569.690	+0,20	g4h2 score: -20 v=-31 pawn=54 mob=6 nearK=-12 pin/cov=3 endg=18 mat=-100 n=56969 time=0.10 N/S=569690
      4	00:00	      75.401	580.007	+0,17	g4h2 score: -17 v=-33 pawn=53 mob=8 nearK=-12 endg=18 mat=-100 n=75401 time=0.13 N/S=580008
      5	00:01	     320.196	508.247	-2,77	g4h2 score: 277 v=-32 pawn=51 mob=8 nearK=-12 pin/cov=3 endg=18 mat=-100 n=320196 time=0.63 N/S=508248
      5	00:02	     501.902	517.424	-0,85	e7e5 score: 85 v=45 pawn=33 mob=3 nearK=-9 endg=18 n=501902 time=0.97 N/S=517425
      5	00:02	     910.518	532.466	-0,77	g7f6 score: 77 v=33 pawn=33 mob=3 nearK=-3 n=910518 time=1.71 N/S=532467
      5	00:02	   1.197.020	532.008	-0,70	g4e5 score: 70 v=27 pawn=24 nearK=-12 pin/cov=-3 endg=18 n=1197020 time=2.25 N/S=532009
      5	00:02	   1.296.496	535.742	-0,43	h5h4 score: 43 v=47 pawn=34 mob=1 nearK=-9 pin/cov=3 endg=18 n=1296496 time=2.42 N/S=535742
      6	00:04	   1.950.540	440.302	-0,88	h5h4 score: 88 v=49 pawn=39 mob=1 nearK=-9 endg=18 n=1950540 time=3.72 N/S=524339
      6	00:06	   2.185.903	349.744	-0,87	g6g5 score: 87 v=44 pawn=34 mob=1 nearK=-9 endg=18 n=2185903 time=4.20 N/S=520453
      6	00:07	   3.092.914	439.959	-0,75	g4e5 score: 75 v=27 pawn=24 nearK=-12 pin/cov=-3 endg=18 n=3092914 time=6.00 N/S=515486
      7	00:13	   5.306.010	407.840	-0,91	g4e5 score: 91 v=0 pawn=-3 nearK=-12 pin/cov=-3 endg=18 n=5306010 time=10.38 N/S=511176
      7	00:14	   6.413.686	448.509	-0,90	g7f8 score: 90 v=52 pawn=42 mob=1 nearK=-9 endg=18 n=6413686 time=12.55 N/S=511051
      7	00:16	   7.073.726	418.316	-0,79	g4f6 score: 79 v=48 pawn=37 mob=-1 nearK=-6 endg=18 n=7073726 time=13.90 N/S=508901
      8	00:16	   8.037.845	475.330	-0,79	g4f6 score: 79 line=g4f6 a4a5 f6d5 a5a6 g7f6 a6a7 d5b6 b5c7 f6e5
   13-10-2011 12:23:56, Time for this analysis: 00:00:30, Rated time: 00:02

2) ;understand the h4-p 
    Avoid move: 
    Best move (Dabbaba): Rg6-g7
    OK! Found in: 00:00
      2	00:00	       3.313	331.300	-0,33	e2e4 score: -33 v=-6 pawn=1 mob=-4 nearK=3 cen=-1 pin/cov=9 endg=9 bhp=-8 mat=-15 n=3313 time=0.01 N/S=331300
      3	00:00	      33.373	370.811	-3,27	e2e4 score: -327 v=-10 pawn=-2 mob=-4 nearK=3 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=33373 time=0.09 N/S=370811
      3	00:00	      41.087	373.518	-0,60	e2e3 score: -60 v=-23 pawn=-15 mob=-4 nearK=3 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=41087 time=0.11 N/S=373518
      3	00:00	      55.346	395.328	-0,50	g6g8 score: -50 v=-38 pawn=-22 mob=-9 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=55346 time=0.14 N/S=395329
      3	00:00	      64.161	377.417	-0,48	g6g7 score: -48 v=-41 pawn=-22 mob=-14 nearK=2 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=64161 time=0.17 N/S=377418
      4	00:00	      92.075	368.300	-0,52	g6g7 score: -52 v=-41 pawn=-22 mob=-14 nearK=2 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=92075 time=0.25 N/S=368300
      5	00:02	     272.628	358.721	-0,67	g6g7 score: -67 v=-41 pawn=-22 mob=-14 nearK=2 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=272628 time=0.76 N/S=358721
      5	00:02	     793.526	355.841	-0,56	g6g8 score: -56 v=-38 pawn=-22 mob=-9 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=793526 time=2.23 N/S=355841
      6	00:06	   1.370.667	219.658	-0,60	g6g8 score: -60 v=-38 pawn=-22 mob=-9 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=1370667 time=3.79 N/S=361654
      6	00:07	   2.141.780	305.096	-0,57	g6g7 score: -57 v=-41 pawn=-22 mob=-14 nearK=2 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=2141780 time=5.97 N/S=358757
      7	00:18	   3.248.996	176.097	-0,63	g6g7 score: -63 v=-41 pawn=-22 mob=-14 nearK=2 cen=-1 pin/cov=8 endg=9 bhp=-8 mat=-15 n=3248996 time=8.67 N/S=374740
      8	00:18	   6.049.980	327.912	-0,63	g6g7 score: -63 line=g6g7 g4f5 g7h7 g2e4 d3d4 f5g6 h7d7
   13-10-2011 12:24:31, Time for this analysis: 00:00:30, Rated time: 00:02

3) ;black is +5.38 (pas 
    Avoid move: 
    Best move (Dabbaba): Rb4-b5
    OK! Found in: 00:00
      2	00:00	       4.161	208.050	-1,38	b4b5 score: -138 v=-176 pawn=-67 mob=4 nearK=10 pin/cov=4 endg=-27 mat=-100 n=4161 time=0.02 N/S=208050
      3	00:00	      25.171	314.637	-1,89	b4b5 score: -189 v=-173 pawn=-64 mob=4 nearK=10 pin/cov=4 endg=-27 mat=-100 n=25171 time=0.08 N/S=314638
      4	00:00	      99.904	399.616	-1,98	b4b5 score: -198 v=-179 pawn=-66 mob=3 nearK=10 pin/cov=1 endg=-27 mat=-100 n=99904 time=0.25 N/S=399616
      5	00:01	     487.738	406.448	-2,00	b4b5 score: -200 v=-193 pawn=-76 mob=3 nearK=10 pin/cov=-3 endg=-27 mat=-100 n=487738 time=1.20 N/S=406448
      6	00:06	   1.612.496	259.243	-2,38	b4b5 score: -238 v=-179 pawn=-66 mob=3 nearK=10 pin/cov=1 endg=-27 mat=-100 n=1612496 time=4.01 N/S=402119
      7	00:17	   5.447.630	308.472	-2,91	b4b5 score: -291 v=-130 pawn=-37 mob=8 nearK=10 pin/cov=16 endg=-27 mat=-100 n=5447630 time=13.95 N/S=390511
      8	00:17	   6.603.075	373.900	-2,91	b4b5 score: -291 line=b4b5 e5f4 h4h5 d3d2 b5b4 f4g3 b4b3 g3g2 b3g3 g2g3
   13-10-2011 12:25:06, Time for this analysis: 00:00:30, Rated time: 00:02

4) ;understand the pass 
    Avoid move: 
    Best move (Dabbaba): Bd5-e6
    OK! Found in: 00:00
      2	00:00	         836	836	+0,98	d5g2 score: -98 v=-110 pawn=-11 mob=-4 nearK=-4 endg=9 mat=-100 n=836 time=0.00
      3	00:00	     133.370	512.961	+0,70	d5g2 score: -70 v=-108 pawn=-11 mob=-4 nearK=-4 pin/cov=2 endg=9 mat=-100 n=133370 time=0.26 N/S=512962
      4	00:01	     248.432	487.121	+0,70	d5g2 score: -70 v=-108 pawn=-11 mob=-4 nearK=-4 pin/cov=2 endg=9 mat=-100 n=248432 time=0.51 N/S=487122
      5	00:06	   1.839.308	272.490	-4,09	d5g2 score: 409 v=-107 pawn=-11 mob=-8 nearK=-4 pin/cov=7 endg=9 mat=-100 n=1839308 time=4.16 N/S=442141
      5	00:10	   3.038.699	278.269	-2,05	f7f6 score: 205 v=-4 pawn=7 mob=-14 nearK=-4 cen=-2 endg=9 n=3038699 time=6.47 N/S=469660
      5	00:20	   5.133.605	253.136	-1,00	d5e6 score: 100 v=32 pawn=37 mob=-6 nearK=-4 cen=-1 pin/cov=-3 endg=9 n=5133605 time=10.45 N/S=491254
      6	00:20	  10.527.752	519.119	-1,00	d5e6 score: 100 line=d5e6 h7g8 e6b3 h5h6
   13-10-2011 12:25:43, Time for this analysis: 00:00:30, Rated time: 00:02

4 of 4 matching moves
13-10-2011 12:25:44, Total time: 00:02:27
Rated time: 00:02 = 2 Seconds




*/



// Choose Win32 console program 

// in project/project options/compiler:
//        check: define compatibility names
//        check: enable microsoft extensions




//  printf   %s string   %d value af int / () char    %8.2f double      %c character   ....   sprintf -> string

// some sel moves are never considered because of prevalue - should give more sel-delay...

// matesearch 6 - Rg7-f7+ staircase mate in 12 - dab breaks down after 30 seconds or so...

// larsen pos 90 - solved in dos, but not in arena???

// if pos at last-ply minus 1 is quiet stop there...


// ant-sel-ply and checksearch is now the same?!?!?!?!?!   (4)   




// 2.49:   6/13(52-64) 5sec rated time 0.45
// 2.51:  11/13(52-64) 5sec rated time 0.23!
// 2.53:  12/13(52-64) 5sec rated time 0.13!!

/*jbn*/
//jbn**
/*

good search-strings:
'hard to win'
seldelay
H!
gradually (sel search depth)
Reset for each move/game  
5000 (indlæg trace
basis





prøv magic 11 igen!




kings and queens in prevalue.............




quiet position? First check the piece that has just moved!

quiet-check pawns?


 
* create a kill3?
 

hash 79 not better than hash 1?????? errors in score?  positions mixed up?



matesearch melder fejlagtigt mat i quiesdos og spiller træk med det samme (rokade og forvandling)

magic - halv og kvart hash...

ant-sel-ply - fra dabbaba.ini - og ikke kun sættes ved secprmove?

gradually 4
test uden hash og matesearch
happens quiet depth


quiet-position does not look at pawns.....


2 hash-scores needed?


Tjek:
void everplay_setup()
{   

  if (!experiment_quiet) 
     {w_antselply=4; quiet_depth=1;} 

}

hop_ud.....

r1bqk2r/ppp2pp1/3p3p/n3p3/4P3/P1NP1N2/BPP2KPP/R1BQ4 w kq - 0 11 bm ; R<>BN
r1bqk2r/pppp1pp1/7p/n3p3/4P3/P1NP1N2/BPP2KPP/R1BQ4 b kq - 0 10 bm ;

happens[13]=C - score ikke ens (pga last_ply.......) - hvor mange er ens / forskellige....

last_ply=16 - and only try moves with passed pawns in pawn-engames the last 8 ply....


kør kun ulige iterationer (ser modstanderens trusler)
brug ekstra tid hvis scoren bliver dårligere end forrige træk...

3Q4/5k2/1r6/5P2/2K5/8/8/8 w - - 15 98 am Qd8f8; Dabbaba gives the Q away at depth 2
8/p5k1/1p2p2q/3b4/8/3R2K1/P2R4/8 b - - 12 50 am Qh6h4; Dab gives Q away at depth 5

r1bqk2r/pp2bppp/2nppn2/8/2BNP3/2N5/PPP2PPP/R1BQ1RK1 w kq - 1 8 bm ; Dab(w) plays Bg5 with a high score

opdat-_hash:     and score<(intmax100) and score>(intmin100)     // must be removed later... or use int_max + 77.....

3q4/R6p/3r2p1/3p2p1/5k2/8/4Q2P/7K w - - 16 55 am h2h3; after many perpetual checks dabbaba played h2h3? here

write hash sker to gange efter hinanden....

undgå read-hash i opdat-hash....

8/6k1/p3Q3/1p4P1/4P3/1K6/1Pr4r/8 w - - 4 47 am  Qe6g8; Dabbaba gave the Q away with Qg8 at depth 6

rn1qkb1r/1p2pp1p/3p1np1/pN1P4/4P1b1/3BBN2/PP3PPP/R2Q1RK1 w kq a6 0 12 bm ; Dabbaba evaluates this opening to 3-4....


   if (discztrace>0 and ply<=discztrace)
       { 
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&to, &ch2, &ch3);
         fprintf(fp,"%1c%1c(%d)",'a' - 1 + ch2, '0' + ch3, ply);
       }

flere opdat-hash med finnal score?!



Er nogle RANDI ens og ødelægger søgningen?


// use e_p field in calculating hash...

// allocate twice as much for hash....

// end of comments copied from ver. 1.70 (with errors) 

Kg3,pe2/Ke6 - level 10 sec pr move - dabbaba used a minute to complete the iteration.......

FEN: 8/8/4k3/8/5K2/8/4P3/8 b - - 5 3 

Dabbaba:
   1	00:00	           1	1	+1,67	g3f4 score: 167 n=1 time=0.00
   1	00:00	           2	2	+2,07	e2e4 score: 207 n=2 time=0.00
   2	00:00	          17	17	 0,00	e2e4 score: 0 n=17 time=0.00
   2	00:00	          26	26	+1,76	e2e3 score: 176 n=26 time=0.00
   3	00:00	          59	59	+1,91	e2e3 score: 191 n=59 time=0.00
   3	00:00	          73	73	+2,44	g3f4 score: 244 n=73 time=0.00
   4	00:00	         175	175	+2,34	g3f4 score: 234 n=175 time=0.00
   5	00:00	         464	464	+2,44	g3f4 score: 244 n=464 time=0.00
   6	00:00	       1.243	1.243	+2,34	g3f4 score: 234 n=1243 time=0.00
   7	00:00	       2.704	2.704	+2,44	g3f4 score: 244 n=2704 time=0.00
   8	00:00	       7.390	7.390	+2,40	g3f4 score: 240 n=7390 time=0.00
   9	00:00	      18.695	934.750	+2,97	g3f4 score: 297 n=18695 time=0.02 N/S=934750
  10	00:00	      50.775	1.015.500	+2,87	g3f4 score: 287 n=50775 time=0.05 N/S=1015500
  11	00:00	     116.947	899.592	+2,92	g3f4 score: 292 n=116947 time=0.13 N/S=899592
  12	00:00	     304.020	1.013.400	+4,02	g3f4 score: 402 n=304020 time=0.30 N/S=1013400
  13	00:01	     698.388	969.983	+3,76	g3f4 score: 376 n=698388 time=0.72 N/S=969983
  14	00:01	   1.715.862	1.065.752	+12,38	g3f4 score: 1238 n=1715862 time=1.61 N/S=1065753
  15	00:01	   1.716.254	1.065.996	+12,38	g3f4 score: 1238 n=1716254 time=1.61 N/S=1065996
  16	00:01	   1.716.818	1.066.346	+12,38	g3f4 score: 1238 n=1716818 time=1.61 N/S=1066347
  17	00:01	   1.717.645	1.066.860	+12,38	g3f4 score: 1238 n=1717645 time=1.61 N/S=1066860
  18	00:01	   1.718.656	1.067.488	+12,38	g3f4 score: 1238 n=1718656 time=1.61 N/S=1067488
  19	00:01	   1.720.951	1.068.913	+12,38	g3f4 score: 1238 n=1720951 time=1.61 N/S=1068914
  20	00:01	   1.761.968	1.061.426	+12,38	g3f4 score: 1238 n=1761968 time=1.66 N/S=1061427
  21	01:00	   2.234.747	36.798	+12,38	g3f4 score: 1238 n=2234747 time=2.40 N/S=931145

*/


// also use white pieces for black_8....






/*


What to do to improve Dabbaba
=============================

virker qdynamic? bør udløse 2 ply i max 10% af alle tilfælde......

why are remove_evt_pseudomoves executed 3-4 times....

//..........king and square of the pawn...    if (piliwq[11]==0 and piliwr[11]==0 and piliwp[11]==0)



permanent brain

show mainline

use info from previous selektive search

avoid generating moves and preorder them if a hashmove or a simple killermove exists

make nullmove work

KR<>KB - keep king away from the corner of the bishops colour
KR<>KN - keep king and knight close to each other 
KBN<>K - difficult - keep king away from the corner of the bishops colour

remove old things about mobility, central - and pawnchange?! selfplay and everplay.....


// ........ calculation of kings distance to the centre done faster
// .......more info about matesearch 1/2/3 and tv-nodes



// char e_p            [max_ply];  
// char sel_delay      [m_ply]; /*"tller forcerede ting i x-dele"*/

/*


 


kaldes vurdering flere gange i samme node....??????????????????????? magic 9

kun en vægt til pin/(un)covered/near-king

 



experiment-quiet => antselply=4, quietdepth=1
   evt antselply+2
   quiet-depth=quiet-depth ply

selektiv-search-dynamic / it4-qdyn
("dynamic quiet move extension")




1B6/8/P1k5/8/1K6/8/8/8 w - - 7 64 bm Kb4a5;
Analysis from C:\Documents and Settings\Familien Nielsen\Skrivebord\49sec.epd   
19-10-2008 17:06:08 Level: 180 Seconds
Analyzing engine: Dabbaba-den-nyeste

1) Kb4a5;               
    Searching move: Kb4-a5
    Best move (Dabbaba-den-nyeste): Kb4-a5
    identical moves! Found in: 00:00
      1	00:00	           0	0	-319,00	a6a7 score: 593
      2	00:00	           2	2	-319,00	a6a7 score: 599
      2	00:00	           6	6	-319,00	b4a5 score: 1587
      3	00:00	          28	28	-319,00	b4a5 score: 605
      3	00:00	          30	30	-319,00	a6a7 score: 615
      4	00:00	          39	39	-319,00	a6a7 score: 0
      4	00:00	          52	52	-319,00	b4a5 score: 1587
      5	00:00	         788	788	-319,00	b4a5 score: 1623
      6	00:00	         987	987	-319,00	b4a5 score: 1587
      7	00:04	      37.235	8.274	-319,00	b4a5 score: 1613
      8	00:05	      46.839	9.367	-319,00	b4a5 score: 1581
      9	01:46	   1.287.870	12.132	-319,00	b4a5 score: 1664
     10	01:59	   1.417.447	11.819	-319,00	b4a5 score: 1592
   19-10-2008 17:09:15, Time for this analysis: 00:03:00, Rated time: 00:00

1 of 1 matching moves
19-10-2008 17:09:17, Total time: 00:03:08
Rated time: 00:00 = 0 Seconds





*/

#if defined(_WIN32) || defined(_WIN64)
#if defined(_MSC_VER)

#define _CRT_SECURE_NO_WARNINGS
#define _CRT_NONSTDC_NO_DEPRECATE 
#define _SCL_SECURE_NO_DEPRECATE 
#define _CRT_SECURE_NO_DEPRECATE
#endif
#include <windows.h>
#else
#define CDECL
#endif

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <ctype.h>
//#include <errno.h>
#include <limits.h>

#include <stdint.h>

#include <sys/timeb.h>
#include <assert.h>
#include <stdarg.h>



#define BUFFERSIZE (256)


size_t strlcpy(char *dest, const char *src, size_t n)
{
        int len, i;

        if (!n)
                return 0;

        len = strlen(src);
        if (len >= n)
                len = n - 1;

        /* check for overlapping source and destination */
        if ((src < dest && src + len >= dest)
                || (dest < src && dest + n > src)
                || src == dest)
        {
                size_t i;

                for (i = 0; src[i] && i < n - 1; i++)
                        dest[i] = src[i];

                dest[i] = (char) 0;
        }
        else
        {
                memcpy(dest, src, len);
                dest[len] = (char) 0;
        }

        return len;
}




#define a1 21
#define b1 22
#define c1 23
#define d1 24
#define e1 25
#define f1 26
#define g1 27
#define h1 28
#define a2 31
#define b2 32
#define c2 33
#define d2 34
#define e2 35
#define f2 36
#define g2 37
#define h2 38
#define a3 41
#define b3 42
#define c3 43
#define d3 44
#define e3 45
#define f3 46
#define g3 47
#define h3 48
#define a4 51
#define b4 52
#define c4 53
#define d4 54
#define e4 55
#define f4 56
#define g4 57
#define h4 58
#define a5 61
#define b5 62
#define c5 63
#define d5 64
#define e5 65
#define f5 66
#define g5 67
#define h5 68
#define a6 71
#define b6 72
#define c6 73
#define d6 74
#define e6 75
#define f6 76
#define g6 77
#define h6 78
#define a7 81
#define b7 82
#define c7 83
#define d7 84
#define e7 85
#define f7 86
#define g7 87
#define h7 88
#define a8 91
#define b8 92
#define c8 93
#define d8 94
#define e8 95
#define f8 96
#define g8 97
#define h8 98

#define equal ==
#define or ||
#define exor ^
#define and &&
#define false 0
#define true 1
#define no_good_found 22222

#define int_min -30000
#define int_max +30000
#define intmin100 -29900
#define intmax100 +29900
#define w_discard_move -31987
#define b_discard_move +31987

#define bool int
#define NO_COLOUR        (100)
#define RESIGNTHRESHOLD (1100)
#define INI_FILENAME "dabbaba.ini"

#define xisspace(c) isspace((int)(c)) 
#define xisalpha(c) isalpha((int)(c))




 char gem32k[32000];
 char wgem2[2]; 




static int chancellor_variant    = 0;
static int archbishop_variant    = 0;
static int nightrider_variant    = 0;
static int knightwazir_variant   = 0;
static int knightferz_variant    = 0;
static int knightdabbaba_variant = 0;
static int knightalfil_variant   = 0;
static int knightmate_variant    = 0;
static int extinct_variant       = 0;
static int gridchess_variant     = 0;
static int rooksquare_variant    = 0;
static int pawnfreeze_variant    = 0;
static int shatranj_variant      = 0;
static int fischerandom_variant  = 0;
static int nocastle_variant      = 0;
static int wildcastle_variant    = 0;

static int variant_knight_as_wazir   = 0;
static int variant_knight_as_ferz    = 0;
static int variant_knight_as_dabbaba = 0;
static int variant_knight_as_alfil   = 0;
static int variant_chancellor        = 0;
static int variant_archbishop        = 0;
static int variant_nightrider        = 0;
static int variant_knightmate        = 0;
static int variant_extinct           = 0;
static int variant_gridchess         = 0;
static int variant_rooksquare        = 0;
static int variant_pawnfreeze        = 0;
static int variant_shatranj          = 0;
static int variant_fischerandom      = 0;
static int variant_nocastle          = 0;
static int variant_wildcastle        = 0;

static bool variant              = false;
static bool var_extinct          = false;      

static int pawn_value              =  100;
static int knight_value            =  290;
static int bishop_value            =  310;
static int rook_value              =  505;
static int queen_value             = 1050;

static int experiment_quiet        =   0;
static int depth_quiet             =   0;
static int quiet_depth             =   0;
static  char last_iteration  =   7;      // zjn
static  char ant_sel_ply=3;  /*antal selektive ply i en iteration. */   
//static  char last_sel_ply    =   6;
static int check_search            =   0;
static int mate_search             =   3; 
static int iterativ                =   1;
static int always_cut              =   1;
static int s_kill                  =   3;
static int swhash                  =   1; 
static int it4_qdyn                =  90;
static int full_evalu              =   1; 
static int skift                   =   0; 
static int exchf                   =  20; 
static int bishoppair              =  20;  
static int king_centre             = 350;  
static int king_corner             =   1; 
static int P_near_enemy_K          =  14;
static int rook_placement          =  14;
static int wmobil                  =  19;
static int wcentr                  =  13;
static int wopen                   =   3;
static int weightkingsaf           =  14;  
static int wrand                   =   0; 
static int wpawn                   =  12;
static int resign_on               =   1;
static int magic                   =   1;
static int time_adjust             = 100;
static int scoretohash             = 31111;
//static int checksearch             =   4;

static int materiel_10_0           =   0;
static int m100          =   0;   // delete again
static int get_out;
static int first_pp_value          =   0; // value given for the first passed pawn 


static int quiet_experiment           =   0;
static int quiet_depth_ply            =   0;
static int pawn_piece_value           =   0;
static int knight_piece_value         =   0;
static int bishop_piece_value         =   0;
static int rook_piece_value           =   0;
static int queen_piece_value          =   0;
static int brute_force_depth          =   0;
static int selective_depth            =   0;
static int check_search_depth         =   0;
static int mate_search_depth          =   0;
static int iterativ_search            =   0;
static int always_cut_search          =   0;
static int simple_killers             =   0;
static int use_hashtables             =   0;
static int magic_number               =   0;
static int selektiv_search_dynamic    =   0;
static int full_evaluation            =   0;
static int check_quiet_position_depth =   0;
static int selektiv_search_initiative =   0;
static int exchange_factor            =   0;
static int bishop_pair                =   0;
static int king_in_centre             =   0;
static int king_in_corner             =   0;
static int pieces_near_enemy_king     =   0;
static int rooks_placement            =   0;
static int mobility_weight            =   0;     // not used........
static int mobility                   =   0;
static int mobility_free_sq           =   0;
static int gem_mobility               =   0;
static int diff_mobility              =   0;
static int centre_weight              =   0;
static int sum_centre                 =   0;
static int open_weight                =   0;
static int king_safety_weight         =   0;
static int open_random_moves_weight   =   0;
static int pawn_structure_weight      =   0;
static int resign_in_lost_position    =   0;
static int adjust_time                =   0;

char any_sel_moves;

static bool xboard               = false;
static bool ponder_on            = false;
static bool show_pv              = true;
static bool mainline_out_ply_zero = false;
//static bool force_mode           = false;
static bool draw_offer           = false;
static bool icc                  = false;
static bool normal_epd           = false;
static bool analyze_on           = false;
static bool pv_on                = true;
//static bool bullet               = false;
static bool use_setboard         = false;
//static bool abort_search         = false;
static int max_time              =  0;
static int time_left_opp         =  0;
static int max_moves             = 40;
static int inc_time              =  0;
static int seconds_per_move      =  0;        // startvalue in dos-mode     // zjn
// if it is zero, the brute force depth and selektive depth from dabbaba.ini is used 

//static int best_depth            =  0;
static int max_depth             =  0;
static int resigncounter         =  0;
static int my_best_score         =  0;
static int solved                =  1;
static int unsolved              =  0;
static int unsolu                =  0;
static double scoresum           =  0;
static int move_count            =  0;
static int solu                  =  0;
static long unsigned int qqq     =  0;

// prototypes
void set_levels_to_zero(void);
void turn_sqavoid( char truefalse);
void calculate_secprmove(void);
void make_only_attack(void);
void ReadINIFile(char *filename);
void press_any_key_to_continue();
void read_hash(unsigned long int key);
void write_hash(unsigned long int key);
void print_hash_read(void);
void print_hash_write(void);
void calculate_hashkey(void);
void sort_pili( char *pili);
void zero_to_pili( char *pili,  char man);
void add_to_pili( char *pili,  char *sq);
void change_to_pili( char *pili,  char *sqfr,  char *sqto);
void delete_from_pili( char *pili,  char *sq);
void add_error(void);
void add_pili( char *sq,  char *man);
void change_pili( char *sqfr,  char *sqto,  char *man);
void change_castle_pili( char sq1,  char sq2,  char man);
void delete_pili( char *sq,  char *man);
void print_line(void);
//void undo_move(void);
void make_move( char *fr,  char *to, int hop_ud);
void skipgarbage(void);
void scanf_char( char *ch);
void scanf_int(int *integer);
void scanf_string(void);
void p99_secsofar(void);
void writesecsofar_gi(void);
void writesecsofar(void);
void is_castle_allowed(void);
void print_line(void);
void undo_move(void);
void normal_chess(void);
void shatranj_chess(void);
void nightrider_chess(void);
void extinct_chess(void);
void stationary_chess(void);
void knightmate_chess(void);
void chancellor_chess(void);
void archbishop_chess(void);
void rooksquare_chess(void);
void grid_chess(void);
void pawnfreeze_chess(void);
void knightwazir_chess(void);
void knightferz_chess(void) ;
void knightdabbaba_chess(void);
void knightalfil_chess(void);
void fischerandom_chess(void);
void nocastle_chess(void);
void wildcastle_chess(void);
void show_board(void);
void shop(void);
void sq120_to_koordinat( char *ch1,  char *ch2,  char *ch3);
void p99_a1_h8( char *ch1);
void print_a1_h8( char *ch1);
void sprint_a1_h8( char *ch1);
void pgn_a1_h8( char *ch1);
void print_kqrbnp( char ch1);
void change_black_white(void);
void unpack_promotion( char *to,  char *to_9_10_11, char *promote_piece);
void screen_hash_read(void);  
void screen_hash_write(void); 
void show_delvurderinger(void);

void w_pre_makestart_SEE(void);
void w_pre_evt_redo_SEE(void); 
//void w_pre_find_worst_SEE(void);
void b_pre_makestart_SEE(void);
void b_pre_evt_redo_SEE(void); 
//void b_pre_find_worst_SEE(void);
void show_SEE(void);
                                   
void w_prevalue_moves(void);
void b_prevalue_moves(void);
void get_next_good_move(void);
void get_next_good_move2(void);
void generate_moves_2( char *gangart,  char ch1);
void pawnmove_into_array( char *ch1,  char *ch2,  char prom);
void generate_pawn_moves( char ch1);
void generate_moves(void);
void clear_board(void);
void make_move_array_extra();
void make_move_array_basis();
void get_solution( char w3_char);
void remove_move(int x);
void set_pb_guessmove_last(void);
void gen_moves_ply_zero(void);
void initialize_best_score(void);
void nulstil(void);
void roll_entries(void);
void store_hash_for_3xrepeat(void);
void make_array_ply_zero(void);
void print_pc_speed(void);
void pc_speed(void);
void p99_seconds_used(void);
void show_seconds_used(void);
void store_pb_pos(void);
void new_game(void);
void print_vurdering(int vu_rd);
void line_with_numbers(void);
void print_line(void) ;
void init_bewertung(void);
void init_hash(void);
void check_insufmat(void);
void new_is_w_piece_quiet( char piecesquare);
void new_is_b_piece_quiet( char piecesquare);
void is_w_piece_quiet( char piecesquare);
void is_b_piece_quiet( char piecesquare);
void make_move( char *zfr,  char *zto, int hop_ud);
void undo_move(void);
void print_best_move_ply_zero(int I_play);
void opdat_hash( char ifr,  char ito,  int score,  char final);
void new_fail_opdat_hash( char ifr,  char ito,  int score,  char final);
void new_best_move(void);
void new_best_move_only_mms(void);
void minimax(void);
void gem_simple_kill( char *m_fr,  char *m_to);
void cut_off(void);
void evt_cut_off(void);
void everplay_setup(void);
void add_movetime(double movetime,  char no_nodes, double oppotid,double opponodes);
void pb_undo_move_until_root( char undoply);
void computer(void);
void mainline_move( char fr,  char to,  char maliout,  char undoply);
void mainline( char maliout,  char undoply);
void print_move(void);
void computer_x(void);
void calculate_secprmove(void);
void make_display(void);
void computer_and_display(void);
void menu_diverse(void);
void loaded_pos(void);
void menu_positions(void);
void winboard_analyze(void);
void testfil(void);
void make_real_move(void);
void remove_evt_pseudomoves(void);
void end_selfplay_game(void);
void turn_gamesaving_on(void);
void helpmenu(void);
void ponder_move(void);
void play_a_game(void);
void main_menu(void);

int pins_and_uncovered_pieces(void);
int KeyNum(char *key);
int SetINIKey(char *key, char *buffer, bool default_val);
int bioskey(void);
int bw_index( char sqman);
int everplay_and_black(void);
int timepctmovesofar(void);
int count_black_8_row(void);
int find_move_index_at_ply( char *fr,  char *to,  char fply);
int find_move_index( char *fr,  char *to);
int square_colour( char *sq);
int pre_val(int x);
void is_move_a_check_full( char *fr,  char *to);
void check_pili(void);  
int is_move_a_check( char *fr,  char *to);
int is_move_a_sel_move( char *fr,  char *to);
int sel_move( char *ch1,  char *ch2);
int pawncovered( char x);
int sbauerbewertung(int feld,int reihe, int linie);
int wbauerbewertung(int feld,int reihe, int linie);
//int how_open( char *rooksq);
int bewerte_stellung(void);
int opening(void);
int king_safety(void);
int repeat3x_draw(void);
int all_pawns_on_kingfile( char *pilipawn,  char kinglin);
int bishops_on_diff_sq_colour( char *pilibishop);
int dead_draw(void);
int b_king_near_corner( char sqk,  char *k_corner);
int w_king_near_corner( char sqk,  char *k_corner);
int probably_draw(void);
int vurdering(void);
long unsigned int find_hash_id( int x);
long unsigned int find_hash_idx( int x);
long unsigned int find_hash_idx2( int x);
int rooksquare_mate(void);
int extinct_mate(void);
int repeat_position(void);
int mate_found(void);
int game_evt_draw(void);
int play_early_game_fast(void);
int game_over(void);

 char msmoves(void);
 char quiet_position(void);
void w_attack_quiet( char ch2);
void b_attack_quiet( char ch2);
 char pb_move_guessed(void);
double henttid(void);
void press_any_key_to_continue(void);
int getch();
void make_move_array_extra(void);
void make_move_array_basis(void);



#ifdef _MSC_VER
#define inline
#endif


static void CDECL catch_sigint(int s);

static void     CDECL
                catch_sigint(int s)
{
    signal(s, catch_sigint);
}



// ***** start of dabbaba.ini *****

#define NUM_KEYS 200

char iniKeys[NUM_KEYS][150] = {
"variant_nightrider","variant_knightmate","variant_chancellor","variant_archbishop",
"variant_knight_as_wazir","variant_knight_as_ferz","variant_knight_as_dabbaba",
"variant_knight_as_alfil", "variant_extinct","variant_gridchess","variant_rooksquare",
"variant_pawnfreeze","variant_shatranj","variant_fischerandom","variant_nocastle","variant_wildcastle",

"quiet_experiment","depth_quiet","pawn_piece_value","knight_piece_value","bishop_piece_value",
"rook_piece_value","queen_piece_value", "brute_force_depth","selective_depth","check_search_depth",
"mate_search_depth","iterativ_search","always_cut_search","simple_killers","use_hashtables", "magic_number",
"selektiv_search_dynamic","full_evaluation", "selektiv_search_initiative","exchange_factor",
"bishop_pair","king_in_centre", "king_in_corner","pieces_near_enemy_king","rooks_placement","mobility_weight",
"centre_weight","open_weight","king_safety_weight","open_random_moves_weight",
"pawn_structure_weight","resign_in_lost_position","adjust_time"


};

void ReadINIFile(char *filename)
{
FILE *in;
bool foundKey[NUM_KEYS];
char buffer[4000];
char key[120];
int c,i;

adjust_time=resign_in_lost_position=pawn_structure_weight=
open_random_moves_weight=king_safety_weight=open_weight=
centre_weight=mobility_weight=rooks_placement=pieces_near_enemy_king=
king_in_corner=king_in_centre=bishop_pair=exchange_factor=selektiv_search_initiative=
check_quiet_position_depth=full_evaluation=selektiv_search_dynamic=magic_number=
use_hashtables=simple_killers=always_cut_search= mate_search_depth=iterativ_search=
check_search_depth=selective_depth=brute_force_depth=queen_piece_value=rook_piece_value=
bishop_piece_value=knight_piece_value=pawn_piece_value=quiet_experiment=depth_quiet=
variant_wildcastle=variant_nocastle=variant_fischerandom=variant_shatranj=variant_pawnfreeze=
variant_rooksquare=variant_gridchess=variant_extinct=variant_knightmate=variant_nightrider=
variant_archbishop=variant_chancellor=variant_knight_as_alfil=variant_knight_as_dabbaba=
variant_knight_as_ferz=variant_knight_as_wazir=0;


memset(foundKey,false, sizeof(bool)*NUM_KEYS);
memset(buffer,0,sizeof(char) * 4000);

in = fopen(filename, "r");
if(in == NULL) {
printf("\nNo %s file found - setting internal default values.\n\n", filename);
for(i = 0; i < NUM_KEYS; i++) {
}
return;
} else {
printf("\n%s found. Loading values....   \n\n", filename);	
}

for(;;) {
c = fgetc(in);
if(c == '*') {
fscanf(in, "%s %s", key, buffer);
if((i = KeyNum(key)) >= 0) { // test that key is legit
SetINIKey(key, buffer, false);
foundKey[i] = true;
memset(buffer,0,sizeof(char) * 4000);
}
}
if(c == EOF)  {
printf("\ndone. \n\n");	
break;
}
}

//	 Find all keys whose values were no explicitely set in the ini file and set them to the default
for(i = 0; i < NUM_KEYS; i++) {
if(foundKey[i] == false) SetINIKey(iniKeys[i], NULL, true);
}
fclose(in);	
}

int KeyNum(char *key) {
int i;
for(i = 0; i < NUM_KEYS; i++) {
if(!strcmp(key, (char *)iniKeys[i])) return i;
}
return -1;
}

//***** set values from dabbaba.ini ******
int SetINIKey(char *key, char *buffer, bool default_val)
{
if (key == NULL || buffer == NULL) return 0;

if (!strcmp(key, "variant_nightrider")) {
		nightrider_variant = atoi(buffer);
        if (nightrider_variant) {
        variant = true;                    
        printf("\nvariant 'nightrider' selected\n");
        }}
if (!strcmp(key, "variant_knightmate")) {
		knightmate_variant = atoi(buffer);
        if (knightmate_variant) { 
        variant = true;              
        printf("\nvariant 'knightmate' selected\n");
        }} 
        
if (!strcmp(key, "variant_chancellor")) {
		chancellor_variant = atoi(buffer);
        if (chancellor_variant) { 
        variant = true;              
        printf("\nvariant 'chancellor' selected\n");
        }}  
        
if (!strcmp(key, "variant_archbishop")) {
		archbishop_variant = atoi(buffer);
        if (archbishop_variant) { 
        variant = true;              
        printf("\nvariant 'archbishop' selected\n");
        }}                                                    
		
if (!strcmp(key, "variant_knight_as_wazir")) {
		knightwazir_variant = atoi(buffer);
        if (knightwazir_variant) { 
        variant = true;              
        printf("\nvariant 'knightwazir' selected\n");
        }}
        
if (!strcmp(key, "variant_knight_as_ferz")) {
		knightferz_variant = atoi(buffer);
        if (knightferz_variant) { 
        variant = true;              
        printf("\nvariant 'knightferz' selected\n");
        }}                        
        
if (!strcmp(key, "variant_knight_as_dabbaba")) {
		knightdabbaba_variant = atoi(buffer);
        if (knightdabbaba_variant) { 
        variant = true;              
        printf("\nvariant 'knightdabbaba' selected\n");
        }}  
        
if (!strcmp(key, "variant_knight_as_alfil")) {
		knightalfil_variant = atoi(buffer);
        if (knightalfil_variant) { 
        variant = true;              
        printf("\nvariant 'knightalfil' selected\n");
        }}
      
if (!strcmp(key, "variant_extinct")) {          // not working correctly under Winboard-F (mate result) - JA
		extinct_variant = atoi(buffer);
        if (extinct_variant) { 
        variant = true;              
        printf("\nvariant 'extinct' selected\n");
        }}            

if (!strcmp(key, "variant_gridchess")) {
		gridchess_variant = atoi(buffer);
        if (gridchess_variant) { 
        variant = true;              
        printf("\nvariant 'gridchess' selected\n");
        }}

if (!strcmp(key, "variant_rooksquare")) {
		rooksquare_variant = atoi(buffer);
        if (rooksquare_variant) { 
        variant = true;              
        printf("\nvariant 'rooksquare' selected\n");
        }}

if (!strcmp(key, "variant_pawnfreeze")) {
		pawnfreeze_variant = atoi(buffer);
        if (pawnfreeze_variant) { 
        variant = true;              
        printf("\nvariant 'pawnfreeze' selected\n");
        }}
       
if (!strcmp(key, "variant_shatranj")) {
		shatranj_variant = atoi(buffer);
        if (shatranj_variant) { 
        variant = true;              
        printf("\nvariant 'shatranj' selected\n");
        }}       
       
       
 if (!strcmp(key, "variant_fischerandom")) {
		fischerandom_variant = atoi(buffer);
        if (fischerandom_variant) { 
        variant = true;              
        printf("\nvariant 'fischerandom' selected\n");
        }}             
  
  
if (!strcmp(key, "variant_nocastle")) {
		nocastle_variant = atoi(buffer);
        if (nocastle_variant) { 
        variant = true;              
        printf("\nvariant 'nocastle' selected\n");
        }}             
  
  
  if (!strcmp(key, "variant_wildcastle")) {
		wildcastle_variant = atoi(buffer);
        if (wildcastle_variant) { 
        variant = true;              
        printf("\nvariant 'wildcastle' selected\n");
        }}             
        
        
if (!strcmp(key, "quiet_experiment")) {
	experiment_quiet = atoi(buffer);
    printf("quiet experiment             = ");
    if (experiment_quiet) printf("on\n");
    else
    printf("off\n"); 
    }
    
 if (!strcmp(key, "depth_quiet")) {
	quiet_depth_ply	        = atoi(buffer);
    if (quiet_depth_ply && experiment_quiet) {
    printf("quiet depth                  = %d\n", quiet_depth_ply);
    }}    	         	    								   
    		                                      

if (!strcmp(key, "pawn_piece_value")) {
	pawn_value	= atoi(buffer);
    printf("pawn piece value             = %d\n", pawn_value);
    }		
		
if (!strcmp(key, "knight_piece_value")) {
	knight_value	= atoi(buffer);
    printf("knight piece value           = %d\n", knight_value);
    }
    
if (!strcmp(key, "bishop_piece_value")) {
	bishop_value	= atoi(buffer);
    printf("bishop piece value           = %d\n", bishop_value);
    }		    	
    
if (!strcmp(key, "rook_piece_value")) {
	rook_value	= atoi(buffer);
    printf("rook piece value             = %d\n", rook_value);
    }		
    
if (!strcmp(key, "queen_piece_value")) {
	queen_value	= atoi(buffer);
    printf("queen piece value            = %d\n", queen_value);
    }		        	
		
if (!strcmp(key, "brute_force_depth")) {
	last_iteration	= atoi(buffer);
    printf("brute force depth            = %d", last_iteration);
    printf(" ply\n");
    }


if (!strcmp(key, "selective_depth")) {
	ant_sel_ply	= atoi(buffer);
    printf("selective_depth              = %d", ant_sel_ply);
    printf(" ply\n");
    }


//if (!strcmp(key, "check_search_depth")) {
	//check_search	= atoi(buffer);
    //printf("check_search_depth           = %d", check_search);
    //printf(" ply\n");
    //}    		    		
if (!strcmp(key, "mate_search_depth")) {
	mate_search	    = atoi(buffer);
    printf("mate_search_depth            = %d", mate_search);
    printf(" thousands of positions to search\n");
    }  
if (!strcmp(key, "iterativ_search")) {
	iterativ	    = atoi(buffer);
    printf("iterativ_search              = ");
    if (iterativ) printf("on\n");
    else
    printf("off\n"); 
    }        	      			
if (!strcmp(key, "always_cut_search")) {
	always_cut   	= atoi(buffer);
    printf("always_cut_search            = ");
    if (!always_cut) {
    printf("no [only material]\n");
    }else
    if (always_cut) {
    printf("yes [always]\n");
}else{
    printf("auto\n");
}}  
if (!strcmp(key, "simple_killers")) {
	s_kill	        = atoi(buffer);
    printf("simple_killers               = ");
    if (s_kill == 1 || s_kill == 2){
    printf("%d",s_kill);
    printf(" [mate]\n");
    }else
    if (!s_kill) {
    printf("no\n");
    }else{
    printf("%d",s_kill);
    printf(" [advanced]\n");
    }}    	         	    		
if (!strcmp(key, "use_hashtables")) {                  
	swhash	        = atoi(buffer);
    printf("use_hashtables               = ");
    if (swhash>0) printf("yes\n");
    else
    printf("no\n");
     if (swhash>=78) printf(" full use of hash\n");
    }   


// jn116

if (!strcmp(key, "magic_number")) {                  
	magic	        = atoi(buffer);
    printf("magic number                 = ");
    printf("%d\n",magic);
}

 	         	    				
if (!strcmp(key, "selektiv_search_dynamic")) {
	it4_qdyn	        = atoi(buffer);
    printf("selektiv search dynamic      = ");
    if (it4_qdyn == 8) {
    printf("normal\n");
    }else
    if (it4_qdyn == 100) {
    printf("off\n");         
    }else{
    printf("%d\n",it4_qdyn);
    }}   	         	    						
if (!strcmp(key, "full_evaluation")) {
	full_evalu	        = atoi(buffer);
    printf("full evaluation              = ");
    if (full_evalu) printf("yes\n");
    else
    printf("no/only material\n");
 
    }    	         	    								
				
/*
if (!strcmp(key, "selektiv_search_initiative")) {
	skift	        = atoi(buffer);
    printf("selektiv search initiative   = ");
    if (skift) printf("yes\n");
    else
    printf("no\n");
    }    
*/
	         	    												
if (!strcmp(key, "exchange_factor")) {
	exchf	        = atoi(buffer);
	if (shatranj_variant) exchf = 50;
    printf("exchange factor              = %d\n", exchf);
    }    	         	    								
if (!strcmp(key, "bishop_pair")) {
	bishoppair	        = atoi(buffer);
	if (shatranj_variant) bishoppair = 10;
    printf("bishop pair                  = %d\n", bishoppair);
    }    	         	    								
if (!strcmp(key, "king_in_centre")) {
	king_centre	        = atoi(buffer);
    if (shatranj_variant) king_centre = 1;	
    printf("king in centre               = ");
    if (king_centre) printf("yes\n");
    else
    printf("no\n");
    }    	         	    								
if (!strcmp(key, "king_in_corner")) {
	king_corner	        = atoi(buffer);
	if (shatranj_variant) king_corner = 0;	
    printf("king in corner               = ");
    if (king_corner) printf("yes\n");
    else
    printf("no\n");
    }    	         	    								
if (!strcmp(key, "pieces_near_enemy_king")) {
	P_near_enemy_K	        = atoi(buffer);
    if (shatranj_variant) 	P_near_enemy_K = 0;
    printf("pieces near enemy king       = ");
    if (P_near_enemy_K) printf("yes\n");
    else
    printf("no\n");
    }    	         	    										
if (!strcmp(key, "rooks_placement")) {
	rook_placement	        = atoi(buffer);
	if (shatranj_variant) rook_placement = 0;
    printf("rooks placement              = ");
    if (rook_placement) printf("yes\n");
    else
    printf("no\n");
    }    	         	    										
if (!strcmp(key, "mobility_weight")) {
	wmobil	        = atoi(buffer);
	if (shatranj_variant) wmobil = 16;
    printf("mobility weight              = %d\n", wmobil);
    
    }    	         	    										
if (!strcmp(key, "centre_weight")) {
	wcentr	        = atoi(buffer);
    printf("centre weight                = %d\n", wcentr);
    }    	         	    								
if (!strcmp(key, "open_weight")) {
	wopen	        = atoi(buffer);
	if (shatranj_variant) wopen = 16;
    printf("open weight                  = %d\n", wopen);
    }    	         	    								
if (!strcmp(key, "king_safety_weight")) {
	weightkingsaf	        = atoi(buffer);
    if (shatranj_variant) weightkingsaf = 2;
    printf("king safety weight           = %d\n", weightkingsaf);
    }    	         	    									
if (!strcmp(key, "open_random_moves_weight")) {
	wrand	        = atoi(buffer);
    if (variant) wrand = 16; // variants don't use book, so overide ini setting & randomize opening - JA 
    printf("open random moves weight     = %d", wrand);
    if (variant) printf(" [variant selected]\n");
    else
    printf("\n");
    }    	         	    									    	
if (!strcmp(key, "pawn_structure_weight")) {
	wpawn	        = atoi(buffer);
	if (shatranj_variant) wpawn = 16;
    printf("pawn structure weight        = %d\n", wpawn);
    }    	         	    									 
if (!strcmp(key, "resign_in_lost_position")) {
	resign_on	        = atoi(buffer);
    printf("resign in lost position      = ");
    if (resign_on) printf("yes\n");
    else
    printf("no\n");
    } 
  
if (!strcmp(key, "adjust_time")) {
	time_adjust	        = atoi(buffer);
    printf("adjust time value            = %d\n", time_adjust);
    }    	         	    									 										         	    									


return 0;
}

//***** end of dabbaba.ini  ****************




/*----------------------------------------------------------------------+
 |      simple random generator                                         |
 +----------------------------------------------------------------------*/

static long rnd_seed = 1;

//static long jbnrandom = 1;


long my_random(void)
{

//        jbnrandom+=987654; return jbnrandom;
	

        long r = rnd_seed;

        r = 16807 * (r % 127773L) - 2836 * (r / 127773L);
        if (r < 0) r += 0x7fffffffL;

        return rnd_seed = r;
	
}


#define randomize my_random


/*
  From Beowulf, from Olithink
*/

#if defined(_WIN32) || defined(_WIN64)
/* Windows-version */

#include <conio.h>
   
int bioskey(void) {
  static int init = 0, pipe;
  static HANDLE inh;
  DWORD dw;
   /* If we're running under XBoard then we can't use _kbhit() as the input commands
    * are sent to us directly over the internal pipe */
  if (xboard) {
#if defined(FILE_CNT)
    if (stdin->_cnt > 0) return stdin->_cnt;
#endif
    if (!init) {
      init = 1;
      inh = GetStdHandle(STD_INPUT_HANDLE);
      pipe = !GetConsoleMode(inh, &dw);
      if (!pipe) {
        SetConsoleMode(inh, dw & ~(ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT));
        FlushConsoleInputBuffer(inh);
      }
    }
    if (pipe) {
      if (!PeekNamedPipe(inh, NULL, 0, NULL, &dw, NULL)) return 1;
      return dw;
    }
    else {
      GetNumberOfConsoleInputEvents(inh, &dw);
      return dw <= 1 ? 0 : dw;
    }
  }
  else return _kbhit(); 
}
#else

/* Non-windows version */
#include <sys/select.h>
int bioskey(void) {
  fd_set readfds;
  struct timeval timeout;

  FD_ZERO(&readfds);
  FD_SET(fileno(stdin), &readfds);
   /* Set to timeout immediately */
  timeout.tv_sec = 0;
  timeout.tv_usec = 0;
  select(fileno(stdin) + 1, &readfds, 0, 0, &timeout);

  return (FD_ISSET(fileno(stdin), &readfds));
}

#endif



void press_any_key_to_continue()
{
  if (xboard) return;
  printf("\n");
  printf("\n Press any key to continue...\n");
	// this also works in Arena - can be seen in Debug
  getchar();
}

 char attack_w_gem[h8+2];  
 char attack_b_gem[h8+2];  
 
int mate_ply; // used for taking an extra iteration when a mate is found
              // hoping to see a shorter mate and get the game finished...
int save_games=false; // skal filen games.txt dannes
char p99[99]; // tekster editeres over i dette felt og udskrives
int board_x,  board_y=10;    // brttets verste venstre hjrne ('nordvest')
int square_x, square_y;
char ch, nr[2];
char plus3=0;
int xi, yi, r;
// bruges i computer-and-display og computer-x().....
int gem_full_evalu;
int q_test, keyboard_stop, time_stop;
int it_out, move_out; /* udskriv hvor dyb en sgning der blev lavet */
int noprint=false;
int evermoves_160=160;
int mpc=0; //move-ply-count
double mslim[5];      /* mate-search limits (mslim[0] is last ply)*/

 char wbauern[10];  /* Anzahl der weisse Bauern auf einer Linie */
// char wtuerme[10];  /* Anzahl der weisse Tuerme auf einer Linie */
 char sbauern[10];  /* Anzahl der schwarze Bauern auf einer Linie */
// char stuerme[10];  /* Anzahl der schwarze Tuerme auf einer Linie */
//int limitpawnscore, 
int pawninfo=false;
//double pawnexceed=0, totalexcd=0, 
double timeused, timeusedthismove, dumdouble;
int speedfactor; 
int wpin;          // used for evaluation of pins in a position 
int wcover;        // used for evaluation of covered/uncovered pieces in a position   
double pctid;
double time_left; int moves_left;
int zq1, zq2, zq3, zq4, zq5;    // slettes igen 
double startmovetime, time_spent_in_it_zero;
int tpct_it_zero; // how many pct of the time was spent in the matesearch
int vurd_a, vurd_a2, vurd_b, vurd_c, vurd_d, vurd_e, vurd_e2;
int vurd_f, vurd_f2, vurd_g, vurd_g2, vurd_h, vurd_i, v, vurd_j, v_old, vbonus, vrook, vrookstart=10, pins_unco;
int vrp1, vrp2, vrp3, vrp4;
int count_here1=0, wkingsaf, bkingsaf;


 char chess_variant;
#define normal 0
#define stationary 1
#define knightmate 2
#define q_is_rn 3
#define q_is_bn 4
#define nightrider 5
#define knightwazir 6
#define knightferz 7
#define knightdabbaba 8
#define knightalfil 9
#define gridchess 11
#define pawnfreeze 1
#define more_goals 50
#define rooksquare 51
#define extinct 52
#define shatranj 12
#define fischerandom 13
#define nocastle 14
#define wildcastle 15


#define stop 111   /* denne bruges ogs som stopklods i move_fr-array  */
#define one_step 1
#define more_steps 7

 char prefr=0, preto, pretobefore, only_kingmoves_from;
char men_letter[9]       ={'P', ' ', ' ', 'N', 'B', 'R', 'Q',   'K', '\0'};
int  nc_men_value[8]     ={0,    0,  100, 300, 320, 500, 1200, 6666}; 

 char nc_king[20]  ={one_step,   -1,  9, 10,  11, 1,  -9, -10, -11, stop };
 char nc_queen[20] ={more_steps, -1,  9, 10,  11, 1,  -9, -10, -11, stop};
 char nc_rook[20]   ={more_steps, -1, 10,  1, -10, stop};
 char nc_bishop[20] ={more_steps,  9, 11, -9, -11, stop};
 char nc_knight[20]={one_step,    8, 19, 21,  12, -8, -19, -21, -12, stop};

 char wazir[5]    ={  -1, +10,  +1, -10, stop};
 char ferz[5]     ={  -9, +11,  +9, -11, stop};
 char dabbaba[5]  ={  -2, +20,  +2, -20, stop};
 char alfil[5]    ={ -18, +11, +18, -11, stop};   // seems to work ok - JA
// char alfil[5]   ={ -18, +22, +18, -22, stop};  // original causes buffer overflow - JA     hmmmmmmmm
 char shatranj_ferz[6] ={one_step,  -9, +11,  +9, -11, stop};
 char shatranj_alfil[6] ={one_step, -18, +22, +18, -22, stop};


int men_value[8]       = {0,    0,  100, 300, 320, 500, 1200, 6666};  // normal chess

 char king[20];
 char queen[20];
 char rook[20];
 char bishop[20];
 char knight[20];


 char *gangart; /* bruges som pointer i ovenstående 5 arrays */

 char gen_moves_mode;
#define move_and_attack 2
#define only_attack 1


 char status, normal_game=0, monitor=1, autoplay=2, self_play=3,
            everplay=4;
 char gameplay_info=false;
 char preval_to;       // bonus in prevalue if you capture the piece that just moved...

 int attacknr=0;  // shows where tjek_attack is called from 
 char pilizzz=0; // shows where check_pili is called from 
 char plyzzz=0;  // use zero to avoid stopping
// int nodeszzz=99634600;
 int gemvurd;    

 char readsw, wfinal_nr4=4; //skal være 4; inaktiveret med 44                //   find1 
 char dotest=0;         
 int diff7=0; 
 int undonr;          
 unsigned long int show_hash_idx=9929867; // use value > 999999 to avoid stopping 
//             if (dotest==1 and ply<5 and (show_hash_idx==uli_id_index or show_hash_idx>599999)) 

char *arr1;                 // frste prve p hashtables...
 char w_antselply=0;

 char first_sel_ply;  /* tidligst mulige selektive ply         */
 char sel_ply_now;    /* true/false: er dette ply selektivt    */
 char iteration;      /* dybde igangvrende iteration          */
int         nbm_iteration;
 char sgn_wh_bl;      /* 1/-1. 1 if white when ply==iteration  */
 char only_recapture; /* skal kun generobringer prves         */
int         always;         /* +1 = ja, 0 = nej                      */
int         gem_check_search; /* depth in ply                        */
int         qdynamic=1000;  /* grnse for udlsning af quiet move... */
int         filztrace;       /* true/false                            */
int         gameplay=false; /* true/false                            */
int         dummy_search=false; // to avoid best-move-so-far in dummy-search
int         info_out=0;     /* +1 = vis informationer p skrmen     */
int         black_8;      /* antal originale sorte brikker p 8. rkke  */
int         matesearch_score, matelvl_score;
 char matelvl_stop=true;
int         maxpawn=0;
int         vu;
int         whole_menu=false;
char hdepthmin, hdepthmax;
 char intern_a=32;
 char intern_b=64;
 char intern;
 char intern_c=7;
 char intern_d=15;


const  char grid[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  1,  1,  2,  2,  3,  3,  4,  4,  0,   /* A1 ... H1 */
   0,  1,  1,  2,  2,  3,  3,  4,  4,  0,   /* A2 ... H2 */
   0,  5,  5,  6,  6,  7,  7,  8,  8,  0,   /* A3 ... H3 */
   0,  5,  5,  6,  6,  7,  7,  8,  8,  0,   /* A4 ... H4 */
   0,  9,  9, 10, 10, 11, 11, 12, 12,  0,   /* A5 ... H5 */
   0,  9,  9, 10, 10, 11, 11, 12, 12,  0,   /* A6 ... H6 */
   0, 13, 13, 14, 14, 15, 15, 16, 16,  0,   /* A7 ... H7 */
   0, 13, 13, 14, 14, 15, 15, 16, 16};      /* A8 ... H8 */

const int w_n_sq[h8+1] = {
/**    A   B   C   D   E   F   G   H       >7: evt bonus  **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0, -6, -4, -2,  0,  0, -2, -4, -6,  0,   /* A1 ... H1 */
   0, -3,  1,  2,  4,  4,  2,  1, -3,  0,   /* A2 ... H2 */
   0, -5,  3,  5,  7,  7,  5,  3, -5,  0,   /* A3 ... H3 */
   0, -7,  5,  8, 11, 11,  8,  5, -7,  0,   /* A4 ... H4 */
   0, -4,  4, 10, 12, 12, 10,  4, -4,  0,   /* A5 ... H5 */
   0, -1,  8, 14, 16, 16, 14,  8, -1,  0,   /* A6 ... H6 */
   0, -4,  2,  5,  7,  7,  5,  2, -4,  0,   /* A7 ... H7 */
   0, -9, -4, -1,  1,  1, -1, -4, -9};      /* A8 ... H8 */

const int b_n_sq[h8+1] = {
/**    A   B   C   D   E   F   G   H       >7: evt bonus  **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0, -9, -4, -1,  1,  1, -1, -4, -9,  0,   /* A1 ... H1 */
   0, -4,  2,  5,  7,  7,  5,  2, -4,  0,   /* A2 ... H2 */
   0, -1,  8, 14, 16, 16, 14,  8, -1,  0,   /* A3 ... H3 */
   0, -4,  4, 10, 12, 12, 10,  4, -4,  0,   /* A4 ... H4 */
   0, -7,  5,  8, 11, 11,  8,  5, -7,  0,   /* A5 ... H5 */
   0, -5,  3,  5,  7,  7,  5,  3, -5,  0,   /* A6 ... H6 */
   0, -3,  1,  2,  4,  4,  2,  1, -3,  0,   /* A7 ... H7 */
   0, -6, -4, -2,  0,  0, -2, -4, -6};      /* A8 ... H8 */

const int centrum[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  4,  8, 12, 12,  8,  4,  0,  0,   /* A1 ... H1 */
   0,  4,  8, 12, 16, 16, 12,  8,  4,  0,   /* A2 ... H2 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A3 ... H3 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A4 ... H4 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A5 ... H5 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A6 ... H6 */
   0,  4,  8, 12, 16, 16, 12,  8,  4,  0,   /* A7 ... H7 */
   0,  0,  4,  8, 12, 12,  8,  4,  0};      /* A8 ... H8 */


const int king_centrum[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  4,  8, 12, 12,  8,  4,  0,  0,   /* A1 ... H1 */
   0,  4,  8, 12, 16, 16, 12,  8,  4,  0,   /* A2 ... H2 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A3 ... H3 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A4 ... H4 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A5 ... H5 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A6 ... H6 */
   0,  4,  8, 12, 16, 16, 12,  8,  4,  0,   /* A7 ... H7 */
   0,  0,  4,  8, 12, 12,  8,  4,  0};      /* A8 ... H8 */




const int wbauercentrum[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A1 ... H1 */
   0, -6, -6, -6, -6, -6, -6, -6, -6,  0,   /* A2 ... H2 */
   0, -3, -2, -2,  0,  0, -4, -2, -3,  0,   /* A3 ... H3 */
   0,  2,  4, 10, 22, 22,  4,  2, -2,  0,   /* A4 ... H4 */
   0,  6, 10, 16, 27, 27, 13,  8,  4,  0,   /* A5 ... H5 */
   0,  8, 12, 16, 23, 23, 16, 12,  8,  0,   /* A6 ... H6 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A7 ... H7 */
   0,  8, 12, 16, 20, 20, 16, 12,  8};      /* A8 ... H8 */

const int sbauercentrum[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A1 ... H1 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A2 ... H2 */
   0,  8, 12, 16, 23, 23, 16, 12,  8,  0,   /* A3 ... H3 */
   0,  6, 10, 16, 27, 27, 13,  8,  4,  0,   /* A4 ... H4 */
   0,  2,  4, 10, 22, 22,  4,  2, -2,  0,   /* A5 ... H5 */
   0, -3, -2, -2,  0,  0, -4, -2, -3,  0,   /* A6 ... H6 */
   0, -6, -6, -6, -6, -6, -6, -6, -6,  0,   /* A7 ... H7 */
   0,  0,  0,  0,  0,  0,  0,  0,  0};      /* A8 ... H8 */

const int wblockedpawn[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A1 ... H1 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A2 ... H2 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A3 ... H3 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A4 ... H4 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A5 ... H5 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A6 ... H6 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A7 ... H7 */
   0,  0,  0,  0,  0,  0,  0,  0,  0};      /* A8 ... H8 */

const int bblockedpawn[h8+1] = {
/**    A   B   C   D   E   F   G   H     **/
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A1 ... H1 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A2 ... H2 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A3 ... H3 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A4 ... H4 */
   0,  0,  0,  0,  0,  0,  0,  0,  0,  0,   /* A5 ... H5 */
   0,  8, 12, 16, 20, 20, 16, 12,  8,  0,   /* A6 ... H6 */
   0, 12, 16, 20, 24, 24, 20, 16, 12,  0,   /* A7 ... H7 */
   0,  0,  0,  0,  0,  0,  0,  0,  0};      /* A8 ... H8 */

 char attack_w_min[h8+2]; /* mindste hvide brik der truer et felt - w_k+1 hvis ingen */
 char attack_b_min[h8+2]; /* mindste sorte brik der truer et felt - b_k-1 hvis ingen */
 char attack_w_nul[h8+2]; /* nulstiller attack_w_min              */
 char attack_b_nul[h8+2]; /* nulstiller attack_b_min              */

int start_SEE[h8+1]; 
int new_SEE[h8+1];
int start_worst_SEE, w_worst_SEE, sq_worst_score1, sq_worst_score2;
 char sq_worst1, sq_worst2, sw_worst=0;

 char tablin[h8+1];       /* table of lines e7=5; b4=2 etc.       */
 char tabrow[h8+1];       /* table of rows  e7=7; b4=4 etc.       */

 char pawnstatus[h8+1]; // NIRF: N normal  I isolani  R Rückst   F Freibauer  

char xxx[162*2];               /* her læses den stilling, der startes med */
char gem_xxx[162*2];
 char ply, ply_1;      /* ply, ply minus en */

 char wh_bl;
#define white 1
#define black -1


 char sq[120+78];     // her er skakbrttet som 10xi2 + pb_pos
 char *sq_idx, *sq_idx2;  /* disse pointere bruges på skakbrættet */
/* brættes felter (sq) kan indeholde disse værdier:   */
#define w_p 2    /* white pawn o.s.v.                 */
#define w_n 3
#define w_b 4
#define w_r 5
#define w_q 6
#define w_k 7
#define b_p -2
#define b_n -3
#define b_b -4
#define b_r -5
#define b_q -6
#define b_k -7
#define sq_empty -1
#define sq_illegal 1 /* udenfor 8x8 brættet */
/* >=w_p er en hvid brik; <=b_p er en sort brik */


#define prom_q_9  111  /* ved bondeforvandling indeholder til-feltet en */
#define prom_r_9  112  /* af disse vrdier.                             */
#define prom_b_9  113  /* Forvandling er til q,r,b,n, og det sker p    */
#define prom_n_9  114  /* feltet = fra-felt + 9/10/11.                  */
#define prom_q_10 116  /* (For sort trkker man 9/10/11 fra)            */
#define prom_r_10 117
#define prom_b_10 118
#define prom_n_10 119
#define prom_q_11 121
#define prom_r_11 122
#define prom_b_11 123
#define prom_n_11 124

#define ANTSELPLY 2
#define DRAWPLY 3

#define max_ply 48
// changed from 32 to 48      maxdybde
#define m_ply max_ply+4
// normalt kun +1....... has been 4 for a while.... now 4 again......

#define opening_limit 3


#define allowed 1
#define not_allowed 0

typedef struct
{ char fr;
  char to;
} ymove;
ymove zmove;

typedef char *string_t;
 char quiet; // is a position quiet? true or false.

//#define GAME_MAXINDEX 102*1000*3 // was 102
#define GAME_MAXINDEX 102
unsigned long int game_id [GAME_MAXINDEX+1];
unsigned long int game_idx[GAME_MAXINDEX+1];
unsigned long int game_idx2[GAME_MAXINDEX+1];
int game_pointer=-1;

typedef struct
{unsigned long int hash_id;
 unsigned long int hash_idx;
  unsigned long int hash_idx2;
  char       hash_fr;
  char       hash_to;
  int        hash_score;   
  char       hash_score_final; // <=0:not final score 
  char       hash_depth;   // how many full search ply is this score based on
  char       hash_ply;     // at which ply_1 was this item stored
 unsigned char     hash_mpc;   // how far in the game does this item belong to 
} hash_struct;

//define SIZEOFHASH 20
#define SIZEOFHASH 24
#define HASHELEM 256*256*8
//define HASHELEM 256*128
// must be a power of 2 - should be 256*256*16

int score78[100];
int hscore[32768];
char hdepth[32768];
//int hscore2[32767*16];

//hash_struct compa[256*1000*3];  
hash_struct *compa = NULL;  
hash_struct hash;
int hashint[8];


//int swnullmove=1;


#define far
int far *farp;
int far *wfarp;
unsigned long int uli_id, uli_idx, uli_idx2, uli_id_index, hz, uli_sletigen;
unsigned long int hash_maxindex=HASHELEM, hash_totbytes, uli_sletigenx, uli_sletigenx2;

unsigned long int randi_id [h8+1][13];
unsigned long int randi_idx[h8+1][13];
unsigned long int randi_idx2[h8+1][13];

// char plydyb; 
 char happensmove[20]={'.', '.', '.', '.', '.', '.', '.', '.', '.', '.',
                         '.', '.', '.', '.', '.', '.', '.', '.', '.', '\0'};
 char happensgame[20]={'.', '.', '.', '.', '.', '.', '.', '.', '.', '.',
                         '.', '.', '.', '.', '.', '.', '.', '.', '.', '\0'};
 char happens[20]={'.', '.', '.', '.', '.', '.', '.', '.', '.', '.',
                         '.', '.', '.', '.', '.', '.', '.', '.', '.', '\0'};
// check if some events happens...

typedef struct
{ char w_o_o;
  char b_o_o;
  char w_o_o_o;
  char b_o_o_o;
  char e_p;                     /* indeholder not-allowed eller a6
                                         hvis der fx lige er spillet a7a5 */
  char pawnchange;              // pawns/rooks moved/captured--> true
  unsigned char draw50;                 // antal spillede trk uden slag eller bondetrk
 unsigned long int hash_idx;
  unsigned long int hash_idx2;
 unsigned long int hash_id;
  char swnullhash;
} pp;

pp p[m_ply];    // is moved like:    p[ply]=p[ply_1];
int svc01=77; // storage violation check

// char w_0_0          [m_ply]; /* rokaderne (not_)allowed          */
int svc02=77; // storage violation check
// char w_0_0_0        [m_ply];
int svc03=77; // storage violation check
// char b_0_0          [m_ply];
int svc04=77; // storage violation check
// char b_0_0_0        [m_ply];
int svc05=77; // storage violation check
// char e_p            [m_ply]; /* indeholder not-allowed eller a6
//                                         hvis der fx lige er spillet a7a5 */
int svc06=77; // storage violation check

 char ms_fr, matelvl_fr;
 char ms_to, matelvl_to;


#define max_moves_in_table 90
int         sel_delay      [m_ply];  
int         sel_move_mark  [max_moves_in_table];
int         LMR            [m_ply];   // Late Move Reductions

int svc07=77; // storage violation check

 
 char sel_vurd_done  [m_ply]; // has selektive evaluation been done?

 char is_this_a_sel_ply [m_ply]; // only try selektive moves at this ply?


 char
              gem_last_ply [m_ply]; //
int svc08=77; // storage violation check
 char
          count_sel_checks [m_ply]; //
int svc09=77; // storage violation check
 char
         gem_first_sel_ply [m_ply]; //
int svc10=77; // storage violation check
 char sel_side       [m_ply]; /* white/black. hvem krer sel. search?*/
int svc11=77; // storage violation check
 char nullmove       [m_ply]; //
int svc12=77; // storage violation check
 char nullmovesq=a1;
 char last_ply;               /* hvor dybt i ply gr vi maksimalt ned?*/
 char king_in_check  [m_ply]; /* er kongen i skak? true/false */
// char m_checking_direction1  [m_ply]; 
// char m_checking_direction2  [m_ply]; 
// char m_sq_checked_king      [m_ply]; 
// char m_sq_checking_man      [m_ply]; 
int svc13=77; // storage violation check
 char best_move_fr   [m_ply];
int svc14=77; // storage violation check
 char best_move_to   [m_ply];
int svc15=77; // storage violation check
// char hash_try_fr    [m_ply];
// char hash_try_to    [m_ply];
int nullmoveinthisline     [m_ply];
int svc16=77; // storage violation check

int most_recent_best_score;         // --------------------------------

int gem_sel_vurd           [m_ply]; // gem selektiv vurdering
int svc17=77; // storage violation check
static int best_score      [m_ply]; // used in mini-max - white will improve (raise) this score
int svc18a=77; // storage violation check

 char tab_dir        [h8+22][h8+22]; // table of directions
// char tab_direction  [h8+1]; // table of directions
int svc18b=77; // storage violation check


int sel_search_score       [m_ply]; // determines if the best score comes from the selective search.....
int svc19=77; // storage violation check


int mms                    [m_ply]; // rigtig mini-max score.... 
// Used to update hash with best moves / update best_score(0,x)
int svc20=77; // storage violation check
int start_best_score       [m_ply]; /* nulstiller best_score           */
int svc21=77; // storage violation check
//int mate_score             [m_ply];
int svc22=77; // storage violation check

int w_materiel             [m_ply]; /* hvids materiel incl kongen    */
int svc23=77; // storage violation check
int b_materiel             [m_ply]; /* sorts materiel incl kongen    */
int svc24=77; // storage violation check
int centre                 [m_ply]; /* acc. centralisering             */
int svc25=77; // storage violation check
 char mobilitet      [m_ply]; /* udfyldes nr trkkene er dannet */
int svc26=77; // storage violation check
char realmoves             [m_ply]; /* mobilitet minus pseudomoves - used to detect stalemate */
int svc27=77; // storage violation check
double mate_sch_pos        [m_ply]; /* mate search positions left      */
int svc28=77; // storage violation check
int random_move;                    /* random moves in the opening     */

 char move_fr_before [m_ply]; /* indholdet af from- og to-feltet */
int svc29=77; // storage violation check
 char move_to_before [m_ply]; /* inden trkket blev udfrt       */
int svc30=77; // storage violation check

 char prt_fr [m_ply];         /* traekket i forrige udsk. variant*/
int svc31=77; // storage violation check
 char prt_to [m_ply];         /* traekket i forrige udsk. variant*/
int svc32=77; // storage violation check
 char full_line;              /* styrer fuld/blank linie         */

//int prevalue_to_for_last_ply  [max_moves_in_table]; // can this piece be captured?

 char move_pointer   [m_ply]; /* peger p nste trk */
// char qwer=125;
int svc33=77; // storage violation check
 char move_point; /* arbejdsindeks når der arbejdes i træktabellen         */

 char move_fr        [m_ply][max_moves_in_table];
int svc34=77; // storage violation check
 char move_to        [m_ply][max_moves_in_table];
int svc35=77; // storage violation check
int  move_value            [m_ply][max_moves_in_table];
int svc36=77; // storage violation check
//int  oldpre_value          [m_ply][max_moves_in_table];
int svc37=77; // storage violation check

int  score_locked          [max_moves_in_table];   // true or false
int svc38=77; // storage violation check
int  locked_score          [max_moves_in_table];   // the locked score...
int svc39=77; // storage violation check


/************** counters ******************/
double tv_nodes, tv_pseudo_moves, tv_cutoff, tv_printline, tv_last_ply,       tv_nodes_old=-1;
double tv_LMR, tv_delay1, tv_delay2, tv_fsp_1, tv_hashmovemissed, tv_henttid;
double tv_depth[25], tv_nohashhit, tv_nullmove, tv_moveinnullline, hashHit4ply, hashHit4plyScore, hashHitSw10;
double tv_error, filtrc_error, tv_pat, tv_repeat, tv_allnodes=0;
double tv_sessionmoves=0, tv_sessionmovetime=0;
double tv_hash_read, tv_hash_read_ok, tv_hash_read_ok_finnal, tv_hash_nofinnal;
double tv_hash_pre_va, tv_hash_pre_va_hit, tv_pre_va;
double tv_hash_skriv, tv_hash_ejskriv, tv_hash_error=0, tv_hash_used_elem=0; // tv_hash_opdat, 
int tv_non_sel_move, dtnodes=0;
double w_ever, b_ever;
// double vurd_node;   int gem_vurd;

int more_time_first_move, score_previous_move, extended_search_this_iteration;
int searched_to_move;
double maxmovetime=0;             // max time for a move in the session
double wtid, btid;                // time in 1/100 sec used by w and b
double msmax;                     // max number of nodes in matesearch

int Fischerstartmin=0;            // Fischerclock - start with x minutes
int Fischersecmove=0;             // Fischerclock - add x seconds pr move
int gameinxmin=0;                 // zero or = minutes for the game
int moves_inxmin=0;               // used for x moves
int min_forxmoves=0;              //                  in y minutes

int secprmove=0;
double target_cs=0.0, hard_cs=0.0, st_cs=0.0, fischer_inc_cs=0.0;
int result_sent=0;
int spm1;
int spm2;
int spm3;
int spm4;
int mateinx=0;                    // used for the mate-level
int startmateriel=8120;           // sum of materiel - 2*K in startposition
int draw_score=0;

//****************** permanent brain ***********************
 char pb_move_ready=false;
 char pb_move_fr;
 char pb_move_to;
 char pb_on=false;
 char pb_time_used=false;
 char pb_sw_move_received=false;
 char pb_sw_move_guessed=false;
double      pb_opponents_time, pb_oppo_nodes;
unsigned long int pb_count_bioskey;
unsigned long int pb_count_limit;
 char pb_tv_1_4=0;
 char pb_move_received[20];

#define MSPCT 20 
// max 20% of the time should be used in the matesearch
double check_time_at_nodes;       // when to do extra timecontrol
char mark_nodesstop;              // # indicates a brutal stop

// disse felter bruges til at danne legale trk nr man er i skak
 char sq_avoid_check[h8+1]; /* true/false - hvilke felter skal man
                                     flytte til for at parere skakken */
 char sq_checking_man;      // hvor str den skakgivende brik //
 char checking_direction1;  /* skakgivende retning mod kongen / nul */
 char checking_direction2;  /* ved dobbeltskakker den anden retning */
 char sq_checked_king;      /* hvor er den truede konge             */
 char desperado;

int w_insufmat, b_insufmat;
int qtrace=-30000;
FILE *fp;
FILE *gi;                         // used for gameinfo.trc
FILE *pgn;                        // used for games.txt

#define normal_move  0
 char make2_move_status=normal_move;
#define pseudo_move  1
 char make_move_status=normal_move;
#define make_cut_off 2
#define score_is_found 3

 char plybeforewhile;

 char simple_kill1_fr        [m_ply]; /* pr. ply gemmes trk, der */
int svc40=77; // storage violation check
 char simple_kill1_to        [m_ply]; /* bevirker cut-off.        */
int svc41=77; // storage violation check
int         tv_s_kill1             [m_ply];
int svc42=77; // storage violation check
//int         simple_kill1_vu        [m_ply]; /* hvor gode var killerne?  */
int svc43=77; // storage violation check
//int         s_kill1_oldpre         [m_ply]; /* killerens oprindelige preval*/
int svc44=77; // storage violation check

 char simple_kill2_fr        [m_ply]; /* i prevalue sttes de     */
int svc45=77; // storage violation check
 char simple_kill2_to        [m_ply]; /* foran andre trk.        */
int svc46=77; // storage violation check
int         tv_s_kill2             [m_ply];
int svc47=77; // storage violation check
//int         simple_kill2_vu        [m_ply]; /* hvor gode var killerne?  */
int svc48=77; // storage violation check
//int         s_kill2_oldpre         [m_ply]; /* killerens oprindelige preval*/
int svc49=77; // storage violation check



/* Best-Move-And-Score-So-Far */
/*    i den første iteration eller to puttes kun data i indeks [0], da det
      er uinteressant at det bedste træk skifter mange gange her...
      Vha disse data kan man kalde frem, hvad programmet kom frem til under
      sine beregninger...
      De kan også bruges til Kaufman's 1-time test, hvor han giver point
      hvis programmet har fundet det rigtige efter 30, 60, 90 og 120 sekunder.
      (0 til 4 point pr. testposition)
      */
#define bmassf_max 10

/* ved test af stillinger skal man finde (evt. undg) dette trk */
 char solution_fr;
 char solution_to; /* forvandling kan ikke umiddelbart klares endnu */
 char solution_mark; /* indeholder ! eller ? - find/undg dette træk */
 char run_test=false; /* indeholder true eller false. Krer vi test?  */
 char solution_xxx[61];
 char filnavn[200];
double tid, timemovestart;
int discztrace=0;
int printpreval=0;
int printhash=0;
int exitsolfound=false;

 char piliwq[13], piliwr[13], piliwb[13], piliwn[13], piliwp[13], sqwk;
 char pilibq[13], pilibr[13], pilibb[13], pilibn[13], pilibp[13], sqbk;


int two_kings;           // value of two kings


void set_levels_to_zero()
{
   secprmove=0; gameinxmin=0; Fischerstartmin=0; Fischersecmove=0; mateinx=0; moves_inxmin=0; min_forxmoves=0;
   seconds_per_move=0; st_cs=0.0; fischer_inc_cs=0.0; target_cs=0.0; hard_cs=0.0;
}

int bw_index( char sqman)
{ //if (sqman>w_k or sqman <b_k) printf("\a");
  //if (sqman>b_p and sqman <w_p) printf("\a");

  if (sqman<=b_p) return (int)(7+sqman);
  else            return (int)(4+sqman);
}

char fnhashdepth()
{ char wdepth;
  //wdepth=(64+last_ply-(3*ply));
  wdepth=(70+iteration-(3*ply));
  if (wdepth>hdepthmax) hdepthmax=wdepth;
  if (wdepth<hdepthmin) hdepthmin=wdepth;
  if (ply>30 and wdepth>=0 and wdepth<20) {wdepth=-127; happens[0]='D';}
  
  return wdepth;
}


void read_hash(unsigned long int key)
{  

hash=compa[key];

     {
      
      if (key<=32767 and key>=0 and hscore[key]!=hash.hash_score) 
          { printf(" error hscore "); shop();}
      if (key<=32767 and key>=0 and hdepth[key]!=hash.hash_depth) 
          { printf(" error hdepth "); shop();}    
      
	 if (key==show_hash_idx) {screen_hash_read(); shop();}
     }
}

void write_hash(unsigned long int key)
{   
  if (swhash>0) // and key!=hash_maxindex and key!=0)
   {if (key<=hash_maxindex and key>=0)
     {  if (key<=32767 and key>=0) hscore[key]=hash.hash_score;
        if (key<=32767 and key>=0) hdepth[key]=hash.hash_depth;
     compa[key]=hash;
	 if (key==show_hash_idx) {screen_hash_write(); printf(" vurd-to-hash: "); show_delvurderinger(); shop();}
     }
	else {++tv_hash_error; happens[0]='#';}
   }
}

void resize_hash(int mb)
{
    unsigned long int elems = HASHELEM;
    if (mb > 0) {
        unsigned long long budget = (unsigned long long)mb * 1024ULL * 1024ULL;
        unsigned long long per_entry = (unsigned long long)sizeof(hash_struct);
        elems = 256;
        while ((unsigned long long)(elems * 2) * per_entry <= budget && elems < (1UL << 24)) {
            elems *= 2;
        }
    }
    {
        hash_struct *new_compa = (hash_struct *)calloc((size_t)elems, sizeof(hash_struct));
        if (new_compa) {
            if (compa) free(compa);
            compa = new_compa;
            hash_maxindex = elems - 1;
            hash_totbytes = elems * (unsigned long int)sizeof(hash_struct);
        }
    }
}

// char find_direction( char fr,  char to)   // this is WRONG!!
//{if (to>fr) return 7; //tab_direction[to-fr];
 //else       return 7; //(0-tab_direction[fr-to]);
//}

void calculate_hashkey()
{ int x;                    uli_id=uli_idx=uli_idx2=0;

// NB: DON'T USE SLETIGEN HERE!!                 find1 

  for (x=a1; x<=h8; ++x)
    {if (sq[x]>=w_p or sq[x]<=b_p)
      {uli_idx=uli_idx exor randi_idx[x][bw_index(sq[x])];
       uli_idx2=uli_idx2 exor randi_idx2[x][bw_index(sq[x])];
       uli_id =uli_id  exor randi_id [x][bw_index(sq[x])];}
    }
    
    
    
  if (wh_bl equal black) {uli_idx=uli_idx exor randi_idx[7][0];
                  uli_idx2=uli_idx2 exor randi_idx2[7][0];
                          uli_id =uli_id  exor randi_id [0][0];}





  if (p[ply].e_p!=not_allowed)
         {uli_idx=uli_idx exor (randi_idx[0][1]+p[ply].e_p);
          uli_idx2=uli_idx2 exor (randi_idx2[0][1]+p[ply].e_p);
//                            printf(" calc hash EP %d ", randi_idx[0][1]+p[ply].e_p); shop();   
          uli_id =uli_id  exor (randi_id [0][1]+p[ply].e_p);              
         }
         
         
         
   if (p[ply].w_o_o==not_allowed)
       {uli_idx=uli_idx exor randi_idx[2][2];  
        uli_idx2=uli_idx2 exor randi_idx2[2][2]; 
//         printf("start w 0-0 %d ", randi_idx[0][2]); shop();	    
        uli_id =uli_id  exor randi_id [0][2];}
  if (p[ply].w_o_o_o==not_allowed)
       {uli_idx=uli_idx exor randi_idx[3][3];   
        uli_idx2=uli_idx2 exor randi_idx2[3][3];   
        uli_id =uli_id  exor randi_id [0][3];}
  if (p[ply].b_o_o==not_allowed)
       {uli_idx=uli_idx exor randi_idx[4][4];   
        uli_idx2=uli_idx2 exor randi_idx2[4][4]; 
        uli_id =uli_id  exor randi_id [0][4];}
  if (p[ply].b_o_o_o==not_allowed)
       {uli_idx=uli_idx exor randi_idx[5][5];   
        uli_idx2=uli_idx2 exor randi_idx2[5][5];   
        uli_id =uli_id  exor randi_id [0][5];}				        
   
}

void sort_pili( char *pili)
// makes search in testpositions and gameplay identical...
{ char x, y, z,           *p, *q;
 for (x=0; x<=8; ++x)
  {for (y=0, p=pili; y<=8; ++y)
    {q=p+1;
     if (*p<*q) {z=*q; *q=*p; *p=z;};
     ++p;
    }
  }
}

void zero_to_pili( char *pili,  char man)
{ char x, *p; p=pili;
 for (x=0; x<=11; ++x) {*p=0; ++p;}
 *p=man;
}

void add_to_pili( char *pili,  char *sq)
{*(pili+*(pili+11))=*sq; ++*(pili+11);}  // in one statement....!?

void change_to_pili( char *pili,  char *sqfr,  char *sqto)
{ char *p; p=pili;
 loop: if (*p!=*sqfr) {++p; goto loop;} // ++p in the if-statement....!?
       *p=*sqto;
}

//void change_to_pili( char *pili,  char *sqfr,  char *sqto)
//{ char *p, x=0; p=pili;
 //loop: if (x>10 and ply>88) { 
       ////goto loopx;
	    //printf(" sqfr=%d sqto=%d",  *sqfr,  *sqto ); 
	    //if (*pili>0)   printf(" pili-0=%d",  *pili);
	    //if (*(pili+1)>0)   printf(" pili-1=%d",  *(pili+1));
        //shooooop(); 
			    //}
       //if (*p!=*sqfr) {++p; ++x; goto loop;}  //++p in the if-statement....!?
       //*p=*sqto;
 //loopx: ;
//}



void delete_from_pili( char *pili,  char *sq)
{ char *p; p=pili;
 loop: if (*p!=*sq) {++p; goto loop;} // ++p in the if-statement....!?
       if   (*(p+1) equal 0) {*p=0; --*(pili+11);}
       else {--*(pili+11); *p=*(pili+*(pili+11)); *(pili+*(pili+11))=0;}
}

//void delete_from_pili( char *pili,  char *sq)
//{ char *p, x=0; p=pili;
// loop: if (x>10) goto loopx; //shooooop(); 
//	   if (*p!=*sq) {++p; ++x; goto loop;} // ++p in the if-statement....!?
//       if   (*(p+1) equal 0) {*p=0; --*(pili+11);}
//       else {--*(pili+11); *p=*(pili+*(pili+11)); *(pili+*(pili+11))=0;}
// loopx: ;
//}

void add_error()
{  ++tv_error; ++filtrc_error; printf(" ******* error ******* "); }

int everplay_and_black()
{   if (status != everplay or intern equal white) return false;
    else                                          return true;}

void add_pili( char *sq,  char *man)
{  if (*man>=w_p)
      {     if (*man equal w_p) add_to_pili(piliwp, sq);
       else if (*man equal w_n) add_to_pili(piliwn, sq);
       else if (*man equal w_b) add_to_pili(piliwb, sq);
       else if (*man equal w_r) add_to_pili(piliwr, sq);
       else                     add_to_pili(piliwq, sq);
      }
   else
      {     if (*man equal b_p) add_to_pili(pilibp, sq);
       else if (*man equal b_n) add_to_pili(pilibn, sq);
       else if (*man equal b_b) add_to_pili(pilibb, sq);
       else if (*man equal b_r) add_to_pili(pilibr, sq);
       else                     add_to_pili(pilibq, sq);
      }
}

void change_pili( char *sqfr,  char *sqto,  char *man)
{
 //  if (piliwb[0]==0 and ply<plyzzz and tv_nodes>nodeszzz) {printf("##01"); shop();}
   if (*man>=w_p)
      {     if (*man equal w_p) change_to_pili(piliwp, sqfr, sqto);
       else if (*man equal w_k) sqwk=*sqto;
       else if (*man equal w_n) change_to_pili(piliwn, sqfr, sqto);
       else if (*man equal w_b) //change_to_pili(piliwb, sqfr, sqto);
                                {//if (piliwb[0]==0) shop();
								 //if (tv_nodes==88122) printf(" bishop1=%d  bishop2=%d", piliwb[0], piliwb[1]  );	
								 change_to_pili(piliwb, sqfr, sqto);	
									
									
									
									
									
									
									}
       else if (*man equal w_r) change_to_pili(piliwr, sqfr, sqto);
       else                     change_to_pili(piliwq, sqfr, sqto);
      }
   else
      {     if (*man equal b_p) change_to_pili(pilibp, sqfr, sqto);
       else if (*man equal b_k) sqbk=*sqto;
       else if (*man equal b_n) change_to_pili(pilibn, sqfr, sqto);
       else if (*man equal b_b) change_to_pili(pilibb, sqfr, sqto);
       else if (*man equal b_r) change_to_pili(pilibr, sqfr, sqto);
       else                     change_to_pili(pilibq, sqfr, sqto);
      }
}

void change_castle_pili( char sq1,  char sq2,  char man){
     
 
//frc-jn - don't know what this is...........                               
// probably something about castling - moving a rook........ YES! 
   if (sq1==h1 or sq1==h8 or sq1==a1 or sq1==a8) { // make-move; not undo-move
              
    uli_sletigenx=uli_sletigenx exor randi_idx[sq1][bw_index(man)];
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[sq1][bw_index(man)];
    uli_sletigen =uli_sletigen  exor randi_id [sq1][bw_index(man)];
    uli_sletigenx=uli_sletigenx exor randi_idx[sq2][bw_index(man)];
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[sq2][bw_index(man)];
    uli_sletigen =uli_sletigen  exor randi_id [sq2][bw_index(man)];
   } 


           
 change_pili(&sq1, &sq2, &man);

}

void delete_pili( char *sq,  char *man)
{  if (*man>=w_p)
      {     if (*man equal w_p) delete_from_pili(piliwp, sq);
       else if (*man equal w_n) delete_from_pili(piliwn, sq);
       else if (*man equal w_b) delete_from_pili(piliwb, sq);
       else if (*man equal w_r) delete_from_pili(piliwr, sq);
       else                     delete_from_pili(piliwq, sq);
      }
   else
      {     if (*man equal b_p) delete_from_pili(pilibp, sq);
       else if (*man equal b_n) delete_from_pili(pilibn, sq);
       else if (*man equal b_b) delete_from_pili(pilibb, sq);
       else if (*man equal b_r) delete_from_pili(pilibr, sq);
       else                     delete_from_pili(pilibq, sq);
      }
}

void print_line();
void undo_move();
void make_move( char *fr,  char *to, int hop_ud);

void skipgarbage()
  { while ( getchar() !='\n' )   {}      }

void scanf_char( char *ch)
  {scanf("%c",ch); skipgarbage();}
void scanf_int(int *integer)
  {scanf("%d",integer); skipgarbage();}
void scanf_string()
  {scanf("%s",xxx); skipgarbage();}

double henttid()
// returnerer antal hundreddele sekunder siden programstart...
{++tv_henttid; 
#ifndef _WIN32
  {struct timespec ts;
   clock_gettime(CLOCK_MONOTONIC, &ts);
   timeused=(double)ts.tv_sec*100.0+(double)ts.tv_nsec/1.0e7;}
#else
  timeused=(double)clock()*(100.0/CLOCKS_PER_SEC);
#endif
  timeusedthismove=timeused-timemovestart;
  return timeused;
}

int timepctmovesofar()
{if (target_cs > 0.0) return (int)(((henttid()-timemovestart+pb_opponents_time)*100.0) / target_cs);
 return ((henttid()-timemovestart+pb_opponents_time) / ((double)secprmove+1));}

void p99_secsofar()
{
     sprintf(p99,"\n%8.2f sec.   ", (henttid()-timemovestart)/100);
     }


void writesecsofar_gi()
{p99_secsofar(); fprintf(gi,p99);}

void writesecsofar()
{p99_secsofar(); fprintf(fp,p99);}

      
int count_black_8_row()
{   int x=0;
      
    // FRC
   if (chess_variant == fischerandom || chess_variant == nocastle ||
       chess_variant == wildcastle) {
     if (sq[a8] equal b_r) ++x; if (sq[b8] equal b_r) ++x;
     if (sq[c8] equal b_r) ++x; if (sq[d8] equal b_r) ++x;
     if (sq[e8] equal b_r) ++x; if (sq[f8] equal b_r) ++x;
     if (sq[g8] equal b_r) ++x; if (sq[h8] equal b_r) ++x;         
     if (sq[a8] equal b_n) ++x; if (sq[b8] equal b_n) ++x; 
     if (sq[c8] equal b_n) ++x; if (sq[d8] equal b_n) ++x;
     if (sq[e8] equal b_n) ++x; if (sq[f8] equal b_n) ++x;
     if (sq[g8] equal b_n) ++x; if (sq[h8] equal b_n) ++x;   
     if (sq[a8] equal b_b) ++x; if (sq[b8] equal b_b) ++x; 
     if (sq[c8] equal b_b) ++x; if (sq[d8] equal b_b) ++x; 
     if (sq[e8] equal b_b) ++x; if (sq[f8] equal b_b) ++x;
     if (sq[g8] equal b_b) ++x; if (sq[h8] equal b_b) ++x;
     if (sq[a8] equal b_q) ++x; if (sq[b8] equal b_q) ++x;
     if (sq[c8] equal b_q) ++x; if (sq[d8] equal b_q) ++x;
     if (sq[e8] equal b_q) ++x; if (sq[f8] equal b_q) ++x;
     if (sq[g8] equal b_q) ++x; if (sq[h8] equal b_q) ++x;

//frc-jn - I use this to determine how far we are in the opening
// I would do something like this pseudocode:
// for z=a8 to h8
//     if (sq(z) < w_p ++x
// end-loop
// x=x-2       // opening over when black has only 2 pieces on the 8.th row.....
// if x<0 x=0    
}else{
      
    if (sq[a8] equal b_r) ++x; if (sq[h8] equal b_r) ++x;
    if (sq[b8] equal b_n) ++x; if (sq[g8] equal b_n) ++x;
    if (sq[c8] equal b_b) ++x; if (sq[f8] equal b_b) ++x;
    if (sq[d8] equal b_q) ++x; if (sq[e8] equal b_k) ++x;
}    
    return x;
} 
     
          

void is_castle_allowed()
{

  if (chess_variant==stationary || chess_variant==shatranj || chess_variant == nocastle) {
   
      p[0].w_o_o=not_allowed; p[0].w_o_o_o=not_allowed;
      p[0].b_o_o=not_allowed; p[0].b_o_o_o=not_allowed;
    }else{
          
      p[0].w_o_o=allowed; p[0].w_o_o_o=allowed;
      p[0].b_o_o=allowed; p[0].b_o_o_o=allowed; 
      }   
   
}


void normal_chess()
{  chess_variant=normal;     memcpy(men_value, nc_men_value, sizeof(men_value));
  
   memcpy(king,   nc_king,   20);     memcpy(queen,  nc_queen,  20);
   memcpy(rook,   nc_rook,   20);     memcpy(bishop, nc_bishop, 20);
   memcpy(knight, nc_knight, 20);
   variant = false;
   is_castle_allowed();
   }

void shatranj_chess() {
chess_variant=shatranj;
memcpy(bishop, shatranj_alfil, 6);
memcpy(queen, shatranj_ferz, 6);
men_value[2]=111; 
men_value[3]=555; 
men_value[4]=90; 
men_value[5]=925; 
men_value[6]=296; 
variant=true;
is_castle_allowed();
}

void fischerandom_chess() {
chess_variant=fischerandom;
is_castle_allowed();
}

void nocastle_chess() {
chess_variant=nocastle;
is_castle_allowed();
variant = false;
}

void wildcastle_chess() {
chess_variant=wildcastle;
is_castle_allowed();
variant = false;
}

void nightrider_chess() {
men_value[3]=560; 
men_letter[3]='H';
chess_variant=nightrider;
knight[0]=more_steps;
variant = true;
is_castle_allowed();
}

void extinct_chess() {
chess_variant=extinct;
variant = true;
var_extinct=true;
is_castle_allowed();
}
     
void stationary_chess() {
chess_variant=stationary; 
variant = true;
is_castle_allowed();
}

void knightmate_chess() {
memcpy(king, nc_knight, 20); 
memcpy(knight, nc_king, 20);
men_letter[7]='U';
men_letter[3]='M';
men_value[2]=74; 
men_value[3]=222; 
men_value[4]=296; 
men_value[5]=444; 
men_value[6]=851; 
chess_variant=knightmate;
variant = true;
is_castle_allowed();
}

void chancellor_chess() {
memcpy(queen, nc_rook, 20);
men_value[6]=900; 
chess_variant=q_is_rn; 
variant = true;
is_castle_allowed();
}

void archbishop_chess() {
memcpy(queen, nc_bishop, 20);
men_value[6]=800; 
chess_variant=q_is_bn; 
variant = true;
is_castle_allowed();
}


void rooksquare_chess() {
chess_variant=rooksquare;  
variant = true;
is_castle_allowed();
}

void grid_chess() {
chess_variant=gridchess;
variant = true;
is_castle_allowed();
}

void pawnfreeze_chess() {
chess_variant=pawnfreeze;
variant = true;
is_castle_allowed();
}                     

void knightwazir_chess() {
men_value[3]=500; 
chess_variant=knightwazir_variant;
memcpy(knight+9, wazir, 5);
variant = true;
is_castle_allowed();
}

void knightferz_chess() {
men_value[3]=500; 
chess_variant=knightferz;
memcpy(knight+9, ferz, 5);
variant = true;
is_castle_allowed();
}

void knightdabbaba_chess() {
men_value[3]=500; 
chess_variant=knightdabbaba;
memcpy(knight+9, dabbaba, 5);
variant = true;
is_castle_allowed();
}

void knightalfil_chess() {
men_value[3]=500; 
chess_variant=knightalfil;
memcpy(knight+9, alfil, 5);
variant = true;
is_castle_allowed();
}


int find_move_index_at_ply( char *fr,  char *to,  char fply)
{int x=0;
 loop:

 if (x>=max_moves_in_table) {
              return -1;}

 if (*fr equal move_fr [fply][x] and *to equal move_to [fply][x]) return x;
 ++x; goto loop;
}                
              

int find_move_index( char *fr,  char *to)
{int x=0;
 loop: 

 if (x>=max_moves_in_table) {

              printf("\nLooooooooooop! find-move-index %d %d \n\n", *fr, *to);
		      shop();            
              happens[1]='!';
              return -1;}

 if (*fr equal move_fr [0][x] and *to equal move_to [0][x]) return x;
 ++x; goto loop;
}


void show_board()
   {     char empty, x, y, piece;
		                    printf(" show_board ");
    if (!xboard) {             

    printf("\n white 0-0 & 0-0-0: ");
    if (p[ply].w_o_o   equal not_allowed) printf("-   "); else printf("+   ");
    if (p[ply].w_o_o_o equal not_allowed) printf("-   "); else printf("+   ");
    printf("   black 0-0 & 0-0-0: ");
    if (p[ply].b_o_o   equal not_allowed) printf("-   "); else printf("+   ");
    if (p[ply].b_o_o_o equal not_allowed) printf("-   "); else printf("+   ");
    printf(" e.p. : ");
    if (p[ply].e_p equal not_allowed) printf(" no");
    else                            print_a1_h8(&p[ply].e_p);
    if (wh_bl equal white) printf("\n     white to move ");
    else                   printf("\n     black to move ");
    printf("   K"); print_a1_h8(&sqwk); printf(" K"); print_a1_h8(&sqbk);
    empty=' ';
    for (x=a8; x>=a1; x=x-10)
       {if (empty equal '*') empty=' '; else empty='*';
        printf("\n                             ");
        for (y=x; y<=x+7; ++y)
           {printf(" ");
            if (empty equal '*') empty=' '; else empty='*';
            if (sq[y] equal sq_empty)
               printf("%c",empty);
            else
              {if (sq[y]<=b_p)
                    piece=(men_letter[sq[y] * -1] - 'A' + 'a');
               else piece=(men_letter[sq[y]     ]);
               if (sq[y] equal b_p) piece=men_letter[0] - 'A' + 'a';
               if (sq[y] equal w_p) piece=men_letter[0];
               printf("%c",piece);
              }
           }
       }
printf("\n ply=%d first_sel_ply=%d last_ply=%d sel_ply_now=%d", ply, first_sel_ply, last_ply, sel_ply_now);
   }	
}

void shopfake() {}
void shop() // show and stop
{    if (xboard) return;
    printf("pl##01##"); print_line();    show_board(); 
	 printf("\n nodes=%.0f (Shop)", tv_nodes); 

	press_any_key_to_continue();
}

void sq120_to_koordinat( char *ch1,  char *ch2,  char *ch3)
/*                             31 (a2) =>  2(rkke)   1(linie)    */
  {*ch3=(*ch1 - 10) / 10;
   *ch2=*ch1 - 10 - (10 * *ch3);}

void p99_a1_h8( char *ch1)
//  danner fx 'c8' hvis funktionen bliver kaldt med  char = 93
  { char ch2, ch3;
   sq120_to_koordinat(ch1, &ch2, &ch3);
   sprintf(p99,"%c%c",'a' - 1 + ch2, '0' + ch3); p99[2]=0;
  }

void print_a1_h8( char *ch1)
  {p99_a1_h8(ch1); printf(p99);
  }

void sprint_a1_h8( char *ch1)
  {p99_a1_h8(ch1); //drucke_text(p99);
  }

void pgn_a1_h8( char *ch1)
  {p99_a1_h8(ch1); fprintf(pgn,p99);}


int square_colour( char *sq)
{  if ((tablin[*sq] % 2) equal (tabrow[*sq] % 2)) return black;
   else                                           return white;
}



void print_kqrbnp( char ch1)
/* printer 'K' hvis input = 7(w_k), 'D' ved 6 o.s.v.  */
  {
   char poschar;
  
  if (!xboard) {
   poschar=ch1;
   if (poschar < 0) poschar= -1 * poschar;
  printf("%1c",men_letter[poschar]);
}
  }

void change_black_white()
  {if (wh_bl equal white) wh_bl = black;
   else                   wh_bl = white;
  }

void unpack_promotion( char *to,  char *to_9_10_11,
                                       char *promote_piece)
  {
                                      
    if (chess_variant != shatranj) {                                      
  switch (*to)
     {
      
      case prom_q_10 : *to_9_10_11=10; *promote_piece=w_q; break;
      case prom_q_9  : *to_9_10_11=9 ; *promote_piece=w_q; break;
      case prom_q_11 : *to_9_10_11=11; *promote_piece=w_q; break;
      case prom_n_10 : *to_9_10_11=10; *promote_piece=w_n; break;
      case prom_n_9  : *to_9_10_11=9 ; *promote_piece=w_n; break;
      case prom_n_11 : *to_9_10_11=11; *promote_piece=w_n; break;
      case prom_r_10 : *to_9_10_11=10; *promote_piece=w_r; break;
      case prom_r_9  : *to_9_10_11=9 ; *promote_piece=w_r; break;
      case prom_r_11 : *to_9_10_11=11; *promote_piece=w_r; break;
      case prom_b_10 : *to_9_10_11=10; *promote_piece=w_b; break;
      case prom_b_9  : *to_9_10_11=9 ; *promote_piece=w_b; break;
      case prom_b_11 : *to_9_10_11=11; *promote_piece=w_b; break;
      
      }
      }else{
            
            
       switch (*to)      // in shatanj you can only promote pawn to a ferz - JA
     {     
      case prom_q_10 : *to_9_10_11=10; *promote_piece=w_q; break;
      case prom_q_9  : *to_9_10_11=9 ; *promote_piece=w_q; break;
      case prom_q_11 : *to_9_10_11=11; *promote_piece=w_q; break;
      case prom_n_10 : *to_9_10_11=10; *promote_piece=w_q; break;
      case prom_n_9  : *to_9_10_11=9 ; *promote_piece=w_q; break;
      case prom_n_11 : *to_9_10_11=11; *promote_piece=w_q; break;
      case prom_r_10 : *to_9_10_11=10; *promote_piece=w_q; break;
      case prom_r_9  : *to_9_10_11=9 ; *promote_piece=w_q; break;
      case prom_r_11 : *to_9_10_11=11; *promote_piece=w_q; break;
      case prom_b_10 : *to_9_10_11=10; *promote_piece=w_q; break;
      case prom_b_9  : *to_9_10_11=9 ; *promote_piece=w_q; break;
      case prom_b_11 : *to_9_10_11=11; *promote_piece=w_q; break;
      }
      
   
      
     }
  }

int pre_val(int x)
{

if (magic>=300 and magic<=349) {
     if (x equal +100)                            // bonus for capturing piece just moved
              return (0+((magic-300)*10)); 
}


if (magic>=200 and magic<=249) {
   if (x equal +150)                           // s-kill 1 and s-kill 2
              return (((magic-75)*2));
   if (x equal -150)
              return (((magic-75)*-2));
   if (x equal +120)
              return (((magic-75)*2)-50);
   if (x equal -120)
              return (((magic-75)*-2)+50);
}

if (magic>=250 and magic<=299) {
   if (x equal +150)                         // only s-kill 2
              return (298);
   if (x equal -150)
              return (-298);
   if (x equal +120)
              return (298-((magic-250)*5));
   if (x equal -120)
              return (-298+((magic-250)*5));
}


if (s_kill equal 1) {
   if (x equal +150)
              return (298);
   if (x equal -150)
              return (-298);
   if (x equal +120)
              return (238);
   if (x equal -120)
              return (-238);
}




//if (s_kill equal 2)     // not used                             
  //{if (x equal +150 and simple_kill1_vu[ply]>(intmax100))
              //return simple_kill1_vu[ply];
   //if (x equal -150 and simple_kill1_vu[ply]<(intmin100))
              //return simple_kill1_vu[ply];
   //if (x equal +120 and simple_kill2_vu[ply]>(intmax100))
              //return simple_kill2_vu[ply];
   //if (x equal -120 and simple_kill2_vu[ply]<(intmin100))
              //return simple_kill2_vu[ply];
  //}

  return  x;
}

int SEE_fast_bigloss(char SEEsq)
{
    if (sq[SEEsq]<0) goto b_bigloss;	
	
    if (sq[SEEsq]>w_p and attack_b_min[SEEsq]>b_q)
	   {     if (sq[SEEsq]==w_q)
	           {     if (attack_b_min[SEEsq]==b_r) return 775;
		    	else if (attack_b_min[SEEsq]==b_p) return 1000;
		    	else                               return 900;				
		       }
	    else if (sq[SEEsq]==w_r)
	           {if (attack_b_min[SEEsq]==b_p)      return 450;
    	       }	
	    else if (sq[SEEsq]==w_b or sq[SEEsq]==w_n)
	           {if (attack_b_min[SEEsq]==b_p)      return 250;
    	       }	
		} 	
    return 0;

b_bigloss:
	
    if (sq[SEEsq]<b_p and attack_w_min[SEEsq]<w_q)
	   {     if (sq[SEEsq]==b_q)
	           {     if (attack_w_min[SEEsq]==w_r) return 775;
		    	else if (attack_w_min[SEEsq]==w_p) return 1000;
		    	else                               return 900;				
		       }
	    else if (sq[SEEsq]==b_r)
	           {if (attack_w_min[SEEsq]==w_p)      return 450;
    	       }	
	    else if (sq[SEEsq]==b_b or sq[SEEsq]==b_n)
	           {if (attack_w_min[SEEsq]==w_p)      return 250;
    	       }	
		} 		
    return 0;	
}



int find_SEE_value( char SEEsq)
{   int SEE[13][11], piece, oldpiece, SEEpiece, wmin, bmin, accwmin, accbmin, value, SEE_bigloss;
     char SEEidx[13], SEEix, SEEidxmax[13], *gangart; // , ch2, ch3;
	
     char x, widx, bidx, sq_cd2;
	 
     if (prefr!=0 and preto!=SEEsq) // do not trust attack-tables 
	    {if (sq[SEEsq]>w_p)
	       {if (sq[SEEsq+9]==b_p or sq[SEEsq+11]==b_p)
			   {     if (sq[SEEsq]==w_q) return 900;
			    else if (sq[SEEsq]==w_r) return 450;
			    else  return 250;
			   } 
		    else SEE_bigloss=0;	
			}
		 else
         if (sq[SEEsq]<b_p)
	       {if (sq[SEEsq-9]==w_p or sq[SEEsq-11]==w_p)
			   {     if (sq[SEEsq]==b_q) return 900;
			    else if (sq[SEEsq]==b_r) return 450;
			    else  return 250;
			   } 
		    else SEE_bigloss=0;	
			}
		  else SEE_bigloss=0;    
	    }
	 else {SEE_bigloss=SEE_fast_bigloss(SEEsq);	 
	       if (SEE_bigloss>0 and dotest==0) {value=SEE_bigloss; goto SEE_end;}
          }
	 
	 
// insert easy-calculations here	 
	 
	 
	 
	  
    if (sq[SEEsq]>0) oldpiece=men_value[sq[SEEsq]]; else oldpiece=0-men_value[0-sq[SEEsq]]; 
	piece=oldpiece;
	//if (discztrace>0 and ply<=1) 
		//{fprintf(fp," ** SEE %d ", oldpiece);
         //sq120_to_koordinat(&SEEsq, &ch2, &ch3);
         //fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);}
    SEEidxmax[0]=-1; SEEidxmax[1]=-1; SEEidxmax[2]=-1; SEEidxmax[3]=-1; 
	SEEidxmax[4]=-1; SEEidxmax[5]=-1; SEEidxmax[6]=-1; SEEidxmax[7]=-1;  // [8] not used 
	SEEidxmax[9]=-1; SEEidxmax[10]=-1; SEEidxmax[11]=-1; SEEidxmax[12]=-1; 
    

    gangart=knight; 

 

a_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto a_dir_90; /* ikke flere retninger */
   sq_cd2=SEEsq; 

   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal w_n) 
		{++SEEidxmax[9];  SEE[9][SEEidxmax[9]]  =  men_value[w_n]; goto a_dir_10;}
   else if (sq[sq_cd2] equal b_n) 
		{++SEEidxmax[10]; SEE[10][SEEidxmax[10]]=0-men_value[w_n]; goto a_dir_10;}
  
   goto a_dir_10;
	
a_dir_90:


   x=-1; 
   gangart=rook; 


b_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto b_dir_90; /* ikke flere retninger */

   ++x; 

   sq_cd2=SEEsq+*gangart;
   if (sq[sq_cd2] equal w_k)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_k]; goto b_dir_10;}
   if (sq[sq_cd2] equal b_k)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_k]; goto b_dir_10;}
   goto b_dir_22;
 

b_dir_20:                    /* et skridt mere i den givne retning */
   sq_cd2 += *gangart;
b_dir_22:
   if (sq[sq_cd2] equal sq_empty) 
		 goto b_dir_20;
   if (sq[sq_cd2] equal sq_illegal) goto b_dir_10; /* udenfor brættet */

   if (sq[sq_cd2] equal w_r)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_r]; goto b_dir_20;}
   if (sq[sq_cd2] equal b_r)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_r]; goto b_dir_20;} 
   if (chess_variant != shatranj) {
       if (sq[sq_cd2] equal w_q)
	      {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_q]; goto b_dir_20;}
       if (sq[sq_cd2] equal b_q)
	      {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_q]; goto b_dir_20;}
   }

   goto b_dir_10; 
	
b_dir_90: 

   if (chess_variant == shatranj) {
       int ai;
       const int alfil_dirs[4] = {-18, 22, 18, -22};
       for (ai = 0; ai < 4; ++ai) {
           int sqa = (int)SEEsq + alfil_dirs[ai];
           if (sqa >= a1 && sqa <= h8) {
               if (sq[sqa] equal w_b && SEEidxmax[11] < 9) {++SEEidxmax[11]; SEE[11][SEEidxmax[11]] = men_value[w_b];}
               else if (sq[sqa] equal b_b && SEEidxmax[12] < 9) {++SEEidxmax[12]; SEE[12][SEEidxmax[12]] = -men_value[w_b];}
           }
       }
       gangart = nc_bishop;
   } else {
       gangart = bishop;
   }

c_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto c_dir_90; /* ikke flere retninger */

   ++x;  

   sq_cd2=SEEsq+*gangart;
   if (chess_variant == shatranj) {
       if (sq[sq_cd2] equal w_k)      {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_k];}
       else if (sq[sq_cd2] equal b_k) {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_k];}
       else if (sq[sq_cd2] equal w_p and *gangart<0) {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_p];}
       else if (sq[sq_cd2] equal b_p and *gangart>0) {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_p];}
       else if (sq[sq_cd2] equal w_q) {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_q];}
       else if (sq[sq_cd2] equal b_q) {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_q];}
       goto c_dir_10;
   }
   if (sq[sq_cd2] equal sq_empty) 
		 goto c_dir_20;
   if (sq[sq_cd2] equal w_k)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_k]; goto c_dir_10;}
   if (sq[sq_cd2] equal b_k)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_k]; goto c_dir_10;}
   if (sq[sq_cd2] equal w_p and *gangart<0)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_p]; goto c_dir_20;}
   if (sq[sq_cd2] equal b_p and *gangart>0)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_p]; goto c_dir_20;}


   goto c_dir_22;


c_dir_20:                    /* et skridt mere i den givne retning */
   sq_cd2 += *gangart;
c_dir_22:
   if (sq[sq_cd2] equal sq_empty) 
		 goto c_dir_20;
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; /* udenfor brættet */

   if (sq[sq_cd2] equal w_b)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_b]; goto c_dir_20;}
   if (sq[sq_cd2] equal b_b)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_b]; goto c_dir_20;} 
   if (sq[sq_cd2] equal w_q)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=  men_value[w_q]; goto c_dir_20;}
   if (sq[sq_cd2] equal b_q)
	  {++SEEidxmax[x]; SEE[x][SEEidxmax[x]]=0-men_value[w_q]; goto c_dir_20;} 

   goto c_dir_10; 
	
c_dir_90:  


    SEEidx[0]=0; SEEidx[1]=0; SEEidx[2]=0; SEEidx[3]=0; 
    SEEidx[4]=0; SEEidx[5]=0; SEEidx[6]=0; SEEidx[7]=0;  
    SEEidx[9]=0; SEEidx[10]=0; SEEidx[11]=0; SEEidx[12]=0; value=0;
	if (oldpiece>0) {accwmin=oldpiece; accbmin=0;}
	else	        {accbmin=oldpiece; accwmin=0;}

f_s_p:
    wmin= 9999; bmin=-9999;
    if (SEEidx[9] <=SEEidxmax[9])  {widx=9;  wmin=  men_value[w_n];}
    if (SEEidx[10]<=SEEidxmax[10]) {bidx=10; bmin=0-men_value[w_n];}
    if (SEEidx[11]<=SEEidxmax[11] && men_value[w_b]<wmin)  {widx=11; wmin=  men_value[w_b];}
    if (SEEidx[12]<=SEEidxmax[12] && -men_value[w_b]>bmin) {bidx=12; bmin=0-men_value[w_b];}

	x=-1;
find_smallest_pieces:
	++x; SEEix=SEEidx[x];
    if (SEEix<=SEEidxmax[x])
        {SEEpiece=SEE[x][SEEix];
		 if (SEEpiece>0)
            {if (SEEpiece<wmin) {wmin=SEEpiece; widx=x;}}
		 else
		    {if (SEEpiece>bmin) {bmin=SEEpiece; bidx=x;}}
	    }
	if (x<7) goto find_smallest_pieces;

	if (wmin==9999 and bmin==-9999) 
		{if (oldpiece>0) value=accbmin;  
		 else            value=accwmin;  
		 goto SEE_end; 
	    }

    if (wmin<9999) ++SEEidx[widx]; if (bmin>-9999) ++SEEidx[bidx];

    if (magic==44 and SEEsq==e5 and (wmin==1 or bmin==1)) 
         printf("\n wwwwwwwwwwwwwwwwwwwwwwwwwmin=1 ");


	if (oldpiece>0) 
		{if (wmin==9999) // white cannot capture
		   {if (SEEidx[bidx]<=SEEidxmax[bidx] and SEE[bidx][SEEidx[bidx]]>0)  // a white piece is behind...
            	{//wmin=SEE[bidx][SEEidx[bidx]]; widx=bidx; ++SEEidx[widx];				
				 x=-1;                 // perhaps black can find another piece to capture with
fff:             ++x;
                 if (magic==44 and SEEsq==e5) printf(" x=%d ", x); 
				 if (x==bidx) goto fff3; // don't look at myself  
                 if (SEEidx[x]==SEEidxmax[x] and SEE[x][SEEidx[x]]<0) // this black piece can capture instead 
					{//	if (magic==44 and SEEsq==e5) printf(" if1 ");
						--SEEidx[bidx]; bidx=x; bmin=SEE[bidx][SEEidx[bidx]]; ++SEEidx[bidx]; goto b_capture;} // it has no piece behind  
	   			 SEEix=SEEidx[x]+1;
                 if (SEEix<=SEEidxmax[x] and SEE[x][SEEix]<0)         // this black piece can capture  
					{//	if (magic==44 and SEEsq==e5) printf(" if2 ");
						--SEEidx[bidx]; bidx=x; bmin=SEE[bidx][SEEidx[bidx]]; ++SEEidx[bidx]; goto b_capture;}  // it has a black piece behind
fff3:	    
             	 if (x<7) goto fff; 
				 else {//	if (magic==44 and SEEsq==e5) printf(" slut-else ");
					   	widx=bidx; wmin=SEE[widx][SEEidx[widx]]; ++SEEidx[widx]; goto b_capture;}
				 
				 //if (SEEidx[bidx]<=SEEidxmax[bidx] and SEE[bidx][SEEidx[bidx]]>0)
				  //  {widx=bidx; wmin=SEE[widx][SEEidx[widx]]; ++SEEidx[widx];}
		              }
		    else 
				{
				 goto b_capture; 
		     	}
           }
		 else goto b_capture;
        }
     else
		{if (bmin==-9999) // black cannot capture
		   {if (SEEidx[widx]<=SEEidxmax[widx] and SEE[widx][SEEidx[widx]]<0)  // a black piece is behind...
            	{//bmin=SEE[widx][SEEidx[widx]]; bidx=widx; ++SEEidx[bidx];
				 x=-1;                 // perhaps white can find another piece to capture with
fff5:            ++x; 
				 if (x==widx) goto fff7; // don't look at myself  
                 if (SEEidx[x]==SEEidxmax[x] and SEE[x][SEEidx[x]]>0) // this white piece can capture instead 
                      {--SEEidx[widx]; widx=x; wmin=SEE[widx][SEEidx[widx]]; ++SEEidx[widx]; goto w_capture;} // it has no piece behind  
	             SEEix=SEEidx[x]+1;
                 if (SEEix<=SEEidxmax[x] and SEE[x][SEEix]>0)         // this white piece can capture  
					{--SEEidx[widx]; widx=x; wmin=SEE[widx][SEEidx[widx]]; ++SEEidx[widx]; goto w_capture;}  // it has a white piece behind
fff7:	    
             	 if (x<7) goto fff5; 
				 else {bidx=widx; bmin=SEE[bidx][SEEidx[bidx]]; ++SEEidx[bidx]; goto w_capture;}
                }
		    else goto w_capture; 
           }
		 else goto w_capture;
        }


w_capture:

    if (magic==44 and SEEsq==e5) 
         printf("\n w-cap wmin=%d piece=%d accwmin=%d accbmin=%d value=%d \n", wmin, piece, accwmin, accbmin, value);
	if (wmin<9999) {value+=piece; piece=wmin;}
	if (value>accbmin) 
		{if (value>=accwmin) {value=accwmin; goto SEE_end;} else accbmin=value;}
	if (oldpiece>0) goto f_s_p;

b_capture:

    if (magic==44 and SEEsq==e5) 
         printf("\n b-cap bmin=%d piece=%d accwmin=%d accbmin=%d value=%d ", bmin, piece, accwmin, accbmin, value);
	if (bmin>-9999) {value+=piece; piece=bmin;}
	if (value<accwmin) 
		{if (value<=accbmin) {value=accbmin; goto SEE_end;} else accwmin=value;}
	if (oldpiece>0) goto w_capture;
    goto f_s_p;

SEE_end:
//	if (accbmin!=accwmin) happens[5]='S';
//		if (discztrace>0 and ply<=1) fprintf(fp," %d ** ", value);

if (dotest==1)
  {if (SEE_bigloss>0 and value>0) 
   {if ((100*abs(value-SEE_bigloss)/value)>40)
       {printf(" value=%d SEE_bigloss=%d", value, SEE_bigloss);  
       printf(" SEEsq=");  print_a1_h8(&SEEsq); 
       shop();}
   }      
   if (SEE_bigloss>0 and value==0)
       {printf(" valueZERO SEE_bigloss=%d", SEE_bigloss);  
       printf(" SEEsq=");  print_a1_h8(&SEEsq); 
       shop();}
  }

	return abs(value);
}


void b_find_start_SEE( char piecesquare)    
{	int res1, res2;
	//tur=1; metenemy=0; 
	//   quiet=true; is_w_piece_quiet(piecesquare);
	if (dotest==1) {res1=find_SEE_value(piecesquare); if (res1<50) res1=0;}

	     //if (attack_b_min[piecesquare]>=b_k) 
        	  //start_SEE[piecesquare]=find_SEE_value(piecesquare); 
	     //else start_SEE[piecesquare]=0;
	//goto qqq;

     if (attack_w_min[piecesquare]<=w_k)  // is piece attacked 
        {if (attack_b_min[piecesquare]>=b_k) // piece covered
		     {if (men_value[attack_w_min[piecesquare]] >=
                   (men_value[0-sq[piecesquare]] + men_value[0-attack_b_min[piecesquare]])
				 )
				  start_SEE[piecesquare]=0; // piece attacked, but ok covered 
			  else start_SEE[piecesquare]=find_SEE_value(piecesquare); 
             }
		 else {if (attack_w_min[piecesquare]==w_n or attack_w_min[piecesquare]==w_k)  // ??????????????


// or   skal indlægges......


			   	start_SEE[piecesquare]=men_value[0-sq[piecesquare]]; // piece not covered from behind
			   else start_SEE[piecesquare]=find_SEE_value(piecesquare);
              }
   	    }
     else start_SEE[piecesquare]=0; // piece not attacked

//qqq:
//	if (quiet==true) start_SEE[piecesquare]=0; 
//	else             start_SEE[piecesquare]=find_SEE_value(piecesquare);
	if (start_SEE[piecesquare]<50) start_SEE[piecesquare]=0;
    res2=start_SEE[piecesquare];
    		 if (discztrace>0 and ply<=discztrace and piecesquare==b6) 
			     fprintf(fp," b_find_start_SEE-b6:%d ", res2);
	if (res2>sq_worst_score1) 
		{sq_worst_score2=sq_worst_score1; sq_worst2=sq_worst1;
         sq_worst_score1=res2; sq_worst1=piecesquare;
        } 
	else if (res2>sq_worst_score2)
		{sq_worst_score2=res2; sq_worst2=piecesquare;
        }

if (dotest==1 and ply<=iteration and res1!=res2)      // dotest==111
     {
 printf("pl##02##"); print_line();    show_board();
 printf(" checksq=");  print_a1_h8(&piecesquare); 
 printf(" attack_b_min[piecesquare]=%d", attack_b_min[piecesquare]);  
 printf(" attack_w_min[piecesquare]=%d", attack_w_min[piecesquare]);
 printf(" sq[piecesquare]=%d", sq[piecesquare]);
 printf(" res1=%d", res1); printf(" res2=%d", res2);
 printf(" ");   press_any_key_to_continue();                      
     }

//if (ply<=1 and piecesquare==f2)  {printf(" res2=%d", res2);  press_any_key_to_continue();}   


}


void b_find_SEE( char piecesquare)        
{ 
	 char movingpiece, dirfr, dirto, sw1, x1, metAbspiece, attack, metpiece, metenemy, blocked, tur;
	int res1, res2;

    //if (ply<=1 and piecesquare==f2 and prefr==b2 and preto==b3)
        //printf(" sw_worst=%d", sw_worst); 


    if (sw_worst==0)
       {if (piecesquare==sq_worst1 or piecesquare==sq_worst2) {// w_worst_SEE=0  ???????
			                                                    goto b_find_SEE_x;} 
       } 
	tur=1; metenemy=0; 
igen:

    attack=attack_w_min[piecesquare]; 
	if (piecesquare==preto) 
		{if (attack>w_k and attack_w_min[prefr]>w_k) goto w_use_start_SEE;  
		 else goto w_calc_new_SEE;
	    }
	dirfr=tab_dir[piecesquare][prefr]; dirto=tab_dir[piecesquare][preto];
    movingpiece=sq[preto]; 

    if (tur==2) goto w_calc_new_SEE;

//goto w_calc_new_SEE; 

 //printf(" premove=");
 //print_a1_h8(&prefr); print_a1_h8(&preto); 
 //printf(" checksq=");  print_a1_h8(&piecesquare); 
 //printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto); 
 //printf(" ");   press_any_key_to_continue();

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" attack=%d", attack);
//if (movingpiece==w_r) printf(" moving rook");
	//}

    if (movingpiece==b_k) 
		{if (dirfr!=21 and dirfr!=0 and piecesquare+dirfr==prefr) // K was next to the piece  
           {if (attack<=w_k)	     // piece attacked 	
              {if (dirto==21 or dirto==0 or piecesquare+dirto!=preto) 
					goto w_calc_new_SEE; // K going away from piece 
               else; // did K open for an enemy piece...
			  }
	        else; // did K open for an enemy piece... 
		   }
		 else  // K was NOT next to the piece
           {if (dirto!=0 and dirto!=21 and piecesquare+dirto==preto) // K moved next to the piece 
              {if (attack<=w_k)  // piece attacked 					
				 {if (attack_b_min[preto]==b_k and attack_w_min[prefr]>w_k) // no lines opened  
					 {if (start_SEE[piecesquare]>0) 
                           goto w_calc_new_SEE; // more covered... 
//     pretobefore?!?
                      else goto w_use_start_SEE; // more covered, no lines opened  
				     }
				  if (start_SEE[piecesquare]>0)  goto w_calc_new_SEE; // more covered 
                  else if (dirfr==dirto and pretobefore==sq_empty) 
						goto w_use_start_SEE; // more covered, no lines opened  				        	
					
					//if (dirfr==21 or dirfr==dirto) // K came near the piece 
				     //{if (start_SEE[piecesquare]>0)  goto w_calc_new_SEE; // more covered 
                      //else goto w_use_start_SEE; // more covered, no lines opened   
				     //}
                  else;
				 }
	           else;    // did K open for an enemy piece... 
			  }
			else // K never near the piece
				{if (dirfr==21 or dirfr==0)
                   {if (dirto==0) goto w_use_start_SEE; // no lines affected 
				    else if (dirto==21)
                         {if (pretobefore!=w_n) goto w_use_start_SEE; // no lines affected 
						 }
			       }
				}
		   }
	    }

	if (dirfr==0) goto w_check_to;

	if (dirfr==21) 
	   {if (movingpiece==b_n and attack<=w_k) goto w_calc_new_SEE;  
	    else goto w_check_to;
	   }

    if (movingpiece==b_p) 
       {if (attack<=w_k and (prefr-9==piecesquare or prefr-11==piecesquare)) 
		   goto w_calc_new_SEE;
       }  

    x1=piecesquare; sw1=0;

	x1+=dirfr; metpiece=sq[x1];

 	if (metpiece==b_p)
         {if (dirfr>0) goto w_f3; 
          else goto w_check_to;}
 	if (metpiece==w_p)  
         {if (dirfr<0) {metenemy=1; goto w_f3;}  
          else goto w_check_to;}
    goto w_f3b;
	
w_f3:
	x1+=dirfr; metpiece=sq[x1]; 
w_f3b:
	if (x1!=prefr) goto w_f4; 
	sw1=1;
w_f4:
	if (metpiece==sq_empty) goto w_f3;
	if (metpiece==sq_illegal) goto w_f9;    // tjek moving piece....
	metAbspiece=abs(metpiece);
 
	if (sw1==1) goto w_f7_after_the_fr_square; 

	if (metAbspiece==w_n or metAbspiece==w_k) goto w_check_to;  
	if (metAbspiece==w_q)     
        {if (metpiece==w_q) metenemy=1;
		 if (dirfr==dirto and x1==preto and 
                    ((pretobefore==sq_empty) 
				       or
				      ((attack>w_k) and
				         (    pretobefore==w_n or pretobefore==w_p               // pawn???
				          or (pretobefore==w_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==w_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
            )    goto w_use_start_SEE; else goto w_f3;   
        }
	if (metAbspiece==w_r)
       {if (abs(dirfr)==9 or abs(dirfr)==11) goto w_check_to;
         else {if (metpiece==w_r) metenemy=1;
			   if (dirfr==dirto and x1==preto and 
		        	((pretobefore==sq_empty) 
				       or
				      ((attack>w_k) and
				         (    pretobefore==w_n or pretobefore==w_p               // pawn???
				          or (pretobefore==w_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==w_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
                 )  
			      goto w_use_start_SEE; else goto w_f3; 
              }   
       }   
	if (metAbspiece==w_b)
        {if (abs(dirfr)==1 or abs(dirfr)==10) goto w_check_to; 
         else {if (metpiece==w_b) metenemy=1;
			   if (dirfr==dirto and x1==preto and 
                    ((pretobefore==sq_empty) 
				       or
				      ((attack>w_k) and
				         (    pretobefore==w_n or pretobefore==w_p               // pawn???
				          or (pretobefore==w_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==w_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
                 )  
			      goto w_use_start_SEE; else goto w_f3; 
			  }
        } 

w_f7_after_the_fr_square: 
	if (metAbspiece==w_n or metAbspiece==w_p or metAbspiece==w_k) goto w_f9;  
	if (metAbspiece==w_r)
       {if (abs(dirfr)==9 or abs(dirfr)==11) goto w_f9;
        if (metpiece==w_r) goto w_calc_new_SEE; //{metenemy=1; goto w_f3;}
        else if (attack>w_k) goto w_f3; else goto w_calc_new_SEE;
       } 

	if (metAbspiece==w_b)
       {if (abs(dirfr)==1 or abs(dirfr)==10) goto w_f9;
        if (metpiece==w_b) goto w_calc_new_SEE; // {metenemy=1; goto w_f3;}
        else if (attack>w_k) goto w_f3; else goto w_calc_new_SEE;
       } 
	if (metAbspiece==w_q)
       {if (metpiece==w_q) goto w_calc_new_SEE; // {metenemy=1; goto w_f3;}
        else if (attack>w_k) goto w_f3; else goto w_calc_new_SEE;
       } 
w_f9:

 //printf(" premove=");
 //print_a1_h8(&prefr); print_a1_h8(&preto); 
 //printf(" checksq=");  print_a1_h8(&piecesquare); 
 //printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto);
 //printf(" movingpiece=%d", movingpiece);
 //printf(" ");   press_any_key_to_continue(); 

	if (attack>w_k and metenemy==0) goto w_check_to; 

	if (movingpiece==b_q) goto w_calc_new_SEE;
	if (movingpiece==b_p or movingpiece==b_k or movingpiece==b_n) goto w_check_to;    
	if (movingpiece==b_r and (abs(dirfr)==9 or abs(dirfr)==11)) goto w_check_to;  
	if (movingpiece==b_b and (abs(dirfr)==1 or abs(dirfr)==10)) goto w_check_to;  
    goto w_calc_new_SEE;


w_check_to:
	if (dirto==0) goto w_use_start_SEE;

//  goto w_calc_new_SEE; 

	if (dirto==21) 
	   {if ((pretobefore==w_n and start_SEE[piecesquare]>0) or 
			(movingpiece==b_n and start_SEE[piecesquare]>0)) goto w_calc_new_SEE;  
	    else goto w_use_start_SEE; 
	   }

	if (attack>w_k and
		(pretobefore==sq_empty or pretobefore<w_b  // CppCheck says this is always true... hmmmm
         or (pretobefore==w_r and (abs(dirto)==9 or abs(dirto)==11)) 
		 or (pretobefore==w_b and (abs(dirto)==1 or abs(dirto)==10))			
		)		
	   ) goto w_use_start_SEE;    

    x1=piecesquare; sw1=0; metenemy=0; blocked=0;

	x1+=dirto; metpiece=sq[x1];

 	if (metpiece==b_p)
         {if (dirto>0) 
				{if (x1!=preto) goto w_t3; // was there before...
                 else if (attack<=w_k) goto w_calc_new_SEE;
                      else goto w_use_start_SEE;
			    }   
          else goto w_t3b;
	     }
 	if (metpiece==w_p)  
         {if (dirto<0) {//metenemy=1;  var der i forvejen...
				           goto w_t3;}  
          else goto w_use_start_SEE;}
    goto w_t3b;
  
w_t3:
	x1+=dirto; metpiece=sq[x1]; 
w_t3b:
	if (x1!=preto) goto w_t4; 
	sw1=1; 

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" pretobefore=%d", pretobefore);
	//}

	if (pretobefore>=w_b or pretobefore==w_p)
       {if (pretobefore==w_q) goto w_calc_new_SEE;
		if (pretobefore==w_p and x1==(piecesquare+dirto) and (dirto==-9 or dirto==-11)) 
			goto w_calc_new_SEE;
        if (pretobefore==w_b and (abs(dirto)==9 or abs(dirto)==11)) goto w_calc_new_SEE;
        if (pretobefore==w_r and (abs(dirto)==1 or abs(dirto)==10)) goto w_calc_new_SEE;
		blocked=1;
	    if (movingpiece==b_p or movingpiece==b_k or movingpiece==b_n or    
	         (movingpiece==b_r and (abs(dirto)==9 or abs(dirto)==11)) or  
	         (movingpiece==b_b and (abs(dirto)==1 or abs(dirto)==10))  
	       )  
			 goto w_use_start_SEE;  // still blocked 
		else if (attack>w_k and start_SEE[piecesquare]==0) goto w_use_start_SEE;  
	   }

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" blocked=%d", blocked);
//printf(" start_SEE[piecesquare]=%d", start_SEE[piecesquare]);
	//}

    if (blocked==0)
         {if  (movingpiece==b_q) goto w_calc_new_SEE; // Q before R or B
		  if  ((movingpiece==b_b and (abs(dirto)==9 or abs(dirto)==11)) or  
	           (movingpiece==b_r and (abs(dirto)==1 or abs(dirto)==10))  
	          )
	           {//if (dotest==1) 
				   goto w_calc_new_SEE; // 100% correct but slower... kun 2079 mod 2062
// 99.99% ok and fast... 
		        //if (start_SEE[piecesquare]==0) goto w_use_start_SEE; else goto w_calc_new_SEE;
			   }    
		 }

 if (attack<=w_k)
         { if  (movingpiece==b_q or    
	           (movingpiece==b_b and (abs(dirto)==9 or abs(dirto)==11)) or  
	           (movingpiece==b_r and (abs(dirto)==1 or abs(dirto)==10))  
	          )
	            goto w_calc_new_SEE;  //  
		 }

	goto w_t3;  

w_t4:
	if (metpiece==sq_empty) goto w_t3;
	if (metpiece==sq_illegal) goto w_use_start_SEE;
	if (metpiece>=w_p) metenemy=1;  // tjek direction mm.............................
	metAbspiece=abs(metpiece);

	if (sw1==1) goto w_t7_after_the_to_square;

	if (metAbspiece==w_n) goto w_use_start_SEE;
	if (metAbspiece==w_q) goto w_t3;

    if (metAbspiece==w_k)
	    {if (metpiece==w_k)  goto w_use_start_SEE; 
		 else              goto w_t3; // kun hvis den er moving piece.......
        }
 
	if (metAbspiece==w_p)
	  {if (metpiece==b_p)
         {if (dirto>0 and piecesquare+dirto==x1)  goto w_t3; 
          else goto w_use_start_SEE;}
       else  
         {if (dirto<0 and piecesquare+dirto==x1)  goto w_t3; 
          else goto w_use_start_SEE;}
	  }
  
	if (metAbspiece==w_r)
       {if (abs(dirto)==9 or abs(dirto)==11) goto w_use_start_SEE;
	    else goto w_t3;}   
	if (metAbspiece==w_b)
        {if (abs(dirto)==1 or abs(dirto)==10) goto w_use_start_SEE;
	    else goto w_t3;}
	

w_t7_after_the_to_square: 
	if (metAbspiece==w_p or metAbspiece==w_k or metAbspiece==w_n) goto w_use_start_SEE;  
	if (metAbspiece==w_r and (abs(dirto)==9 or abs(dirto)==11)) goto w_use_start_SEE;
	if (metAbspiece==w_b and (abs(dirto)==1 or abs(dirto)==10)) goto w_use_start_SEE;

    goto w_calc_new_SEE;


w_use_start_SEE:
	new_SEE[piecesquare]=start_SEE[piecesquare];
	goto w_calc_exit_SEE; 

w_calc_new_SEE:
	new_SEE[piecesquare]=find_SEE_value(piecesquare);
	if (new_SEE[piecesquare]<50) new_SEE[piecesquare]=0;
	if (tur==1) {tur=2; res1=new_SEE[piecesquare];}

w_calc_exit_SEE:
	if (new_SEE[piecesquare]>w_worst_SEE) w_worst_SEE=new_SEE[piecesquare];

	    		 if (discztrace>0 and ply<=discztrace and piecesquare==b6) 
			     fprintf(fp," b_pre_evt_redo_SEE-b6:%d ", new_SEE[piecesquare]);

     if (discztrace>0 and ply<=discztrace and w_worst_SEE==310 and tv_nodes<55)
		    fprintf(fp," worst310 sq:%d ", piecesquare);



if (dotest==1)
    {if (tur==1) {tur=2; res1=new_SEE[piecesquare]; goto igen;}    
	 res2=new_SEE[piecesquare];
     if (ply<=iteration and res1!=res2) 
		                  {
 printf(" premove=");
 print_a1_h8(&prefr); print_a1_h8(&preto); 
 printf(" checksq=");  print_a1_h8(&piecesquare); 
 printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto); 
 printf(" attack_b_min[piecesquare]=%d", attack_b_min[piecesquare]);  
 printf(" attack_w_min[piecesquare]=%d", attack_w_min[piecesquare]);
 printf(" sq[piecesquare]=%d", sq[piecesquare]);
 printf(" res1=%d", res1); printf(" res2=%d", res2);
 printf(" ");   shop();
                          }                         
	}

//if (ply<=1 and piecesquare==f2 and prefr==b2 and preto==b3) 
		                  //{
 //printf("pl##01##"); print_line();    show_board();
 //printf(" premove=");
 //print_a1_h8(&prefr); print_a1_h8(&preto); 
 //printf(" checksq=");  print_a1_h8(&piecesquare); 
 //printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto); 
 //printf(" attack_b_min[piecesquare]=%d", attack_b_min[piecesquare]);  
 //printf(" attack_w_min[piecesquare]=%d", attack_w_min[piecesquare]);
 //printf(" sq[piecesquare]=%d", sq[piecesquare]);
 //printf(" res1=%d", res1); printf(" res2=%d", res2);
 //printf(" ");   press_any_key_to_continue();
                          //}                         
	 




b_find_SEE_x:
	;
}

void b_pre_makestart_SEE(void)
{   char x;            
          sq_worst_score1=0; sq_worst_score2=0; sq_worst1=0; sq_worst2=0;
          for (x=0; pilibq[x]!=0; ++x)
              {b_find_start_SEE(pilibq[x]);}
          for (x=0; pilibr[x]!=0; ++x)  
              {b_find_start_SEE(pilibr[x]);}
          for (x=0; pilibb[x]!=0; ++x)
              {b_find_start_SEE(pilibb[x]);}
          for (x=0; pilibn[x]!=0; ++x)
              {b_find_start_SEE(pilibn[x]);}
          for (x=0; pilibp[x]!=0; ++x) 
              {b_find_start_SEE(pilibp[x]);}
}

void b_pre_evt_redo_SEE(void) 
{   char x, y;            
          w_worst_SEE=0;

y=1;          if (sq[sq_worst1]<=b_p)     //=b_n........ 
		     {sw_worst=1; b_find_SEE(sq_worst1); sw_worst=0; 
              if (w_worst_SEE>250)  goto evt_redo_x;
             }   
y=21;          if (sq[sq_worst2]<=b_p)      //b_n........ 
		     {sw_worst=1; b_find_SEE(sq_worst2); sw_worst=0; 
              if (w_worst_SEE>250)  goto evt_redo_x;
             }  
 y=31;         for (x=0; pilibq[x]!=0; ++x)
              {b_find_SEE(pilibq[x]);}
	      if (w_worst_SEE>=men_value[w_r]) goto evt_redo_x; 
     y=41;         for (x=0; pilibr[x]!=0; ++x)  
              {b_find_SEE(pilibr[x]);}
	      if (w_worst_SEE>=men_value[w_b]) goto evt_redo_x; 
y=51;          for (x=0; pilibb[x]!=0; ++x)
              {b_find_SEE(pilibb[x]);}
	      if (w_worst_SEE>=men_value[w_n]) goto evt_redo_x; 
y=61;          for (x=0; pilibn[x]!=0; ++x)
              {b_find_SEE(pilibn[x]);}
	      if (w_worst_SEE>=men_value[w_p]) goto evt_redo_x; 
y=71;          for (x=0; pilibp[x]!=0; ++x) 
              {b_find_SEE(pilibp[x]);}
evt_redo_x:
	;
	
			 if (discztrace>0 and ply<=discztrace and w_worst_SEE==310 and tv_nodes<55)
		    fprintf(fp," worst310 y:%d ", y);	
	
}



void w_find_start_SEE( char piecesquare) 
{	int res1, res2;
	//tur=1; metenemy=0; 
	//   quiet=true; is_w_piece_quiet(piecesquare);
	if (dotest==1) {res1=find_SEE_value(piecesquare); if (res1<50) res1=0;}

	     //if (attack_b_min[piecesquare]>=b_k) 
        	  //start_SEE[piecesquare]=find_SEE_value(piecesquare); 
	     //else start_SEE[piecesquare]=0;
	//goto qqq;

     if (attack_b_min[piecesquare]>=b_k)  // is piece attacked 
        {if (attack_w_min[piecesquare]<=w_k) // piece covered
		     {if (men_value[0-attack_b_min[piecesquare]] >=
                   (men_value[sq[piecesquare]] + men_value[attack_w_min[piecesquare]])
				 )
				  start_SEE[piecesquare]=0; // piece attacked, but ok covered 
			  else start_SEE[piecesquare]=find_SEE_value(piecesquare); 
             }
		 else {if (attack_b_min[piecesquare]==b_n or attack_b_min[piecesquare]==b_k)  // ????????????????????
		 
		 
		 
// or   skal indlægges...		 
		 
		 
		 
			   	start_SEE[piecesquare]=men_value[sq[piecesquare]]; // piece not covered from behind
			   else start_SEE[piecesquare]=find_SEE_value(piecesquare);
              }
   	    }
     else start_SEE[piecesquare]=0; // piece not attacked

//qqq:
//	if (quiet==true) start_SEE[piecesquare]=0; 
//	else             start_SEE[piecesquare]=find_SEE_value(piecesquare);
	if (start_SEE[piecesquare]<50) start_SEE[piecesquare]=0;
    res2=start_SEE[piecesquare];
        		 if (discztrace>0 and ply<=discztrace and piecesquare==b6) 
			     fprintf(fp," w_find_start_SEE-b6:%d ", res2);
	if (res2>sq_worst_score1) 
		{sq_worst_score2=sq_worst_score1; sq_worst2=sq_worst1;
         sq_worst_score1=res2; sq_worst1=piecesquare;
        } 
	else if (res2>sq_worst_score2)
		{sq_worst_score2=res2; sq_worst2=piecesquare;
        }

if (dotest==1 and ply<=iteration and res1!=res2)     // dotest==111
     {
 printf("pl##03##"); print_line();    show_board();
 printf(" checksq=");  print_a1_h8(&piecesquare); 
 printf(" attack_b_min[piecesquare]=%d", attack_b_min[piecesquare]);  
 printf(" attack_w_min[piecesquare]=%d", attack_w_min[piecesquare]);
 printf(" sq[piecesquare]=%d", sq[piecesquare]);
 printf(" res1=%d", res1); printf(" res2=%d", res2);
 printf(" ");   press_any_key_to_continue();                      
     }
}


void w_find_SEE( char piecesquare)   // prefr and preto is used as input...        
{ 
	 char movingpiece, dirfr, dirto, sw1, x1, metAbspiece, attack, metpiece, metenemy, blocked, tur;
	int res1, res2;
    if (sw_worst==0)
       {if (piecesquare==sq_worst1 or piecesquare==sq_worst2) {goto w_find_SEE_x;} 
       } 
	tur=1; metenemy=0; 
igen:

    attack=attack_b_min[piecesquare]; 
	if (piecesquare==preto) 
		{if (attack<b_k and attack_b_min[prefr]<b_k) goto w_use_start_SEE;
		 else goto w_calc_new_SEE;
	    }
	dirfr=tab_dir[piecesquare][prefr]; dirto=tab_dir[piecesquare][preto];
    movingpiece=sq[preto]; 

    if (tur==2) goto w_calc_new_SEE;

//goto w_calc_new_SEE; 

 //printf(" premove=");
 //print_a1_h8(&prefr); print_a1_h8(&preto); 
 //printf(" checksq=");  print_a1_h8(&piecesquare); 
 //printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto); 
 //printf(" ");   press_any_key_to_continue();

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" attack=%d", attack);
//if (movingpiece==w_r) printf(" moving rook");
	//}

    if (movingpiece==w_k) 
		{if (dirfr!=21 and dirfr!=0 and piecesquare+dirfr==prefr) // K was next to the piece  
           {if (attack>=b_k)	     // piece attacked 	
              {if (dirto==21 or dirto==0 or piecesquare+dirto!=preto) 
					goto w_calc_new_SEE; // K going away from piece 
               else; // did K open for an enemy piece...
			  }
	        else; // did K open for an enemy piece... 
		   }
		 else  // K was NOT next to the piece
           {if (dirto!=0 and dirto!=21 and piecesquare+dirto==preto) // K moved next to the piece 
              {if (attack>=b_k)  // piece attacked 					
				 {if (attack_w_min[preto]==w_k and attack_b_min[prefr]<b_k) // no lines opened  
					 {if (start_SEE[piecesquare]>0) 
                           goto w_calc_new_SEE; // more covered... 
//     pretobefore?!?
                      else goto w_use_start_SEE; // more covered, no lines opened  
				     }
				  if (start_SEE[piecesquare]>0)  goto w_calc_new_SEE; // more covered 
                  else if (dirfr==dirto and pretobefore==sq_empty) 
						goto w_use_start_SEE; // more covered, no lines opened  				        	
					
					//if (dirfr==21 or dirfr==dirto) // K came near the piece 
				     //{if (start_SEE[piecesquare]>0)  goto w_calc_new_SEE; // more covered 
                      //else goto w_use_start_SEE; // more covered, no lines opened   
				     //}
                  else;
				 }
	           else;    // did K open for an enemy piece... 
			  }
			else // K never near the piece
				{if (dirfr==21 or dirfr==0)
                   {if (dirto==0) goto w_use_start_SEE; // no lines affected 
				    else if (dirto==21)
                         {if (pretobefore!=b_n) goto w_use_start_SEE; // no lines affected 
						 }
			       }
				}
		   }
	    }

	if (dirfr==0) goto w_check_to;

	if (dirfr==21) 
	   {if (movingpiece==w_n and attack>=b_k) goto w_calc_new_SEE;  
	    else goto w_check_to;
	   }

    if (movingpiece==w_p) 
       {if (attack>=b_k and (prefr+9==piecesquare or prefr+11==piecesquare)) 
		   goto w_calc_new_SEE;
       }  

    x1=piecesquare; sw1=0;

	x1+=dirfr; metpiece=sq[x1];

 	if (metpiece==w_p)
         {if (dirfr<0) goto w_f3; 
          else goto w_check_to;}
 	if (metpiece==b_p)  
         {if (dirfr>0) {metenemy=1; goto w_f3;}  
          else goto w_check_to;}
    goto w_f3b;
	
w_f3:
	x1+=dirfr; metpiece=sq[x1]; 
w_f3b:
	if (x1!=prefr) goto w_f4; 
	sw1=1;
w_f4:
	if (metpiece==sq_empty) goto w_f3;
	if (metpiece==sq_illegal) goto w_f9;    // tjek moving piece....
	metAbspiece=abs(metpiece);
 
	if (sw1==1) goto w_f7_after_the_fr_square; 

	if (metAbspiece==w_n or metAbspiece==w_k) goto w_check_to;  
	if (metAbspiece==w_q)     
        {if (metpiece==b_q) metenemy=1;
		 if (dirfr==dirto and x1==preto and 
                    ((pretobefore==sq_empty) 
				       or
				      ((attack<b_k) and
				         (    pretobefore==b_n or pretobefore==b_p               // pawn???
				          or (pretobefore==b_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==b_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
            )    goto w_use_start_SEE; else goto w_f3;   
        }
	if (metAbspiece==w_r)
       {if (abs(dirfr)==9 or abs(dirfr)==11) goto w_check_to;
         else {if (metpiece==b_r) metenemy=1;
			   if (dirfr==dirto and x1==preto and 
		        	((pretobefore==sq_empty) 
				       or
				      ((attack<b_k) and
				         (    pretobefore==b_n or pretobefore==b_p               // pawn???
				          or (pretobefore==b_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==b_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
                 )  
			      goto w_use_start_SEE; else goto w_f3; 
              }   
       }   
	if (metAbspiece==w_b)
        {if (abs(dirfr)==1 or abs(dirfr)==10) goto w_check_to; 
         else {if (metpiece==b_b) metenemy=1;
			   if (dirfr==dirto and x1==preto and 
                    ((pretobefore==sq_empty) 
				       or
				      ((attack<b_k) and
				         (    pretobefore==b_n or pretobefore==b_p               // pawn???
				          or (pretobefore==b_r and (abs(dirfr)==9 or abs(dirfr)==11)) 
				          or (pretobefore==b_b and (abs(dirfr)==1 or abs(dirfr)==10))
						 )
					  )
				    )
                 )  
			      goto w_use_start_SEE; else goto w_f3; 
			  }
        } 

w_f7_after_the_fr_square: 
	if (metAbspiece==w_n or metAbspiece==w_p or metAbspiece==w_k) goto w_f9;  
	if (metAbspiece==w_r)
       {if (abs(dirfr)==9 or abs(dirfr)==11) goto w_f9;
        if (metpiece==b_r) goto w_calc_new_SEE; //{metenemy=1; goto w_f3;}
        else if (attack<b_k) goto w_f3; else goto w_calc_new_SEE;
       } 

	if (metAbspiece==w_b)
       {if (abs(dirfr)==1 or abs(dirfr)==10) goto w_f9;
        if (metpiece==b_b) goto w_calc_new_SEE; // {metenemy=1; goto w_f3;}
        else if (attack<b_k) goto w_f3; else goto w_calc_new_SEE;
       } 
	if (metAbspiece==w_q)
       {if (metpiece==b_q) goto w_calc_new_SEE; // {metenemy=1; goto w_f3;}
        else if (attack<b_k) goto w_f3; else goto w_calc_new_SEE;
       } 
w_f9:

 //printf(" premove=");
 //print_a1_h8(&prefr); print_a1_h8(&preto); 
 //printf(" checksq=");  print_a1_h8(&piecesquare); 
 //printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto);
 //printf(" movingpiece=%d", movingpiece);
 //printf(" ");   press_any_key_to_continue(); 

	if (attack<b_k and metenemy==0) goto w_check_to; 

	if (movingpiece==w_q) goto w_calc_new_SEE;
	if (movingpiece==w_p or movingpiece==w_k or movingpiece==w_n) goto w_check_to;    
	if (movingpiece==w_r and (abs(dirfr)==9 or abs(dirfr)==11)) goto w_check_to;  
	if (movingpiece==w_b and (abs(dirfr)==1 or abs(dirfr)==10)) goto w_check_to;  
    goto w_calc_new_SEE;


w_check_to:
	if (dirto==0) goto w_use_start_SEE;

//  goto w_calc_new_SEE; 

	if (dirto==21) 
	   {if ((pretobefore==b_n and start_SEE[piecesquare]>0) or 
			(movingpiece==w_n and start_SEE[piecesquare]>0)) goto w_calc_new_SEE;  
	    else goto w_use_start_SEE; 
	   }

	if (attack<b_k and
		(pretobefore==sq_empty or pretobefore>b_b  // CppCheck says this is always true... hmmmm
         or (pretobefore==b_r and (abs(dirto)==9 or abs(dirto)==11)) 
		 or (pretobefore==b_b and (abs(dirto)==1 or abs(dirto)==10))			
		)		
	   ) goto w_use_start_SEE;    

    x1=piecesquare; sw1=0; metenemy=0; blocked=0;

	x1+=dirto; metpiece=sq[x1];

 	if (metpiece==w_p)
         {if (dirto<0) 
				{if (x1!=preto) goto w_t3; // was there before...
                 else if (attack>=b_k) goto w_calc_new_SEE;
                      else goto w_use_start_SEE;
			    }   
          else goto w_t3b;
	     }
 	if (metpiece==b_p)  
         {if (dirto>0) {//metenemy=1;  var der i forvejen...
				           goto w_t3;}  
          else goto w_use_start_SEE;}
    goto w_t3b;
  
w_t3:
	x1+=dirto; metpiece=sq[x1]; 
w_t3b:
	if (x1!=preto) goto w_t4; 
	sw1=1; 

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" pretobefore=%d", pretobefore);
	//}

	if (pretobefore<=b_b or pretobefore==b_p)
       {if (pretobefore==b_q) goto w_calc_new_SEE;
		if (pretobefore==b_p and x1==(piecesquare+dirto) and (dirto==9 or dirto==11)) 
			goto w_calc_new_SEE;
        if (pretobefore==b_b and (abs(dirto)==9 or abs(dirto)==11)) goto w_calc_new_SEE;
        if (pretobefore==b_r and (abs(dirto)==1 or abs(dirto)==10)) goto w_calc_new_SEE;
		blocked=1;
	    if (movingpiece==w_p or movingpiece==w_k or movingpiece==w_n or    
	         (movingpiece==w_r and (abs(dirto)==9 or abs(dirto)==11)) or  
	         (movingpiece==w_b and (abs(dirto)==1 or abs(dirto)==10))  
	       )  
			 goto w_use_start_SEE;  // still blocked 
		else if (attack<b_k and start_SEE[piecesquare]==0) goto w_use_start_SEE;  
	   }

//if (piecesquare==d3 and prefr==h1 and preto==h3)
	//{
//printf(" blocked=%d", blocked);
//printf(" start_SEE[piecesquare]=%d", start_SEE[piecesquare]);
	//}

    if (blocked==0)
         {if  (movingpiece==w_q) goto w_calc_new_SEE; // Q before R or B
		  if  ((movingpiece==w_b and (abs(dirto)==9 or abs(dirto)==11)) or  
	           (movingpiece==w_r and (abs(dirto)==1 or abs(dirto)==10))  
	          )
	           {if (dotest==1) goto w_calc_new_SEE; // 100% correct but slower...
// 99.99% ok and fast... 
		        if (start_SEE[piecesquare]==0) goto w_use_start_SEE; else goto w_calc_new_SEE;
			   }    
		 }

 if (attack>=b_k)
         { if  (  movingpiece==w_q or    
	           (movingpiece==w_b and (abs(dirto)==9 or abs(dirto)==11)) or  
	           (movingpiece==w_r and (abs(dirto)==1 or abs(dirto)==10))  
	          )
	            goto w_calc_new_SEE;  //  
		 }

	goto w_t3;  

w_t4:
	if (metpiece==sq_empty) goto w_t3;
	if (metpiece==sq_illegal) goto w_use_start_SEE;
	if (metpiece<=b_p) metenemy=1;  // tjek direction mm.............................
	metAbspiece=abs(metpiece);

	if (sw1==1) goto w_t7_after_the_to_square;

	if (metAbspiece==w_n) goto w_use_start_SEE;
	if (metAbspiece==w_q) goto w_t3;

    if (metAbspiece==w_k)
	    {if (metpiece==b_k)  goto w_use_start_SEE; 
		 else              goto w_t3; // kun hvis den er moving piece.......
        }
 
	if (metAbspiece==w_p)
	  {if (metpiece==w_p)
         {if (dirto<0 and piecesquare+dirto==x1)  goto w_t3; 
          else goto w_use_start_SEE;}
       else  
         {if (dirto>0 and piecesquare+dirto==x1)  goto w_t3; 
          else goto w_use_start_SEE;}
	  }
  
	if (metAbspiece==w_r)
       {if (abs(dirto)==9 or abs(dirto)==11) goto w_use_start_SEE;
	    else goto w_t3;}   
	if (metAbspiece==w_b)
        {if (abs(dirto)==1 or abs(dirto)==10) goto w_use_start_SEE;
	    else goto w_t3;}
	

w_t7_after_the_to_square: 
	if (metAbspiece==w_p or metAbspiece==w_k or metAbspiece==w_n) goto w_use_start_SEE;  
	if (metAbspiece==w_r and (abs(dirto)==9 or abs(dirto)==11)) goto w_use_start_SEE;
	if (metAbspiece==w_b and (abs(dirto)==1 or abs(dirto)==10)) goto w_use_start_SEE;

    goto w_calc_new_SEE;


w_use_start_SEE:
	new_SEE[piecesquare]=start_SEE[piecesquare];
	goto w_calc_exit_SEE; 

w_calc_new_SEE:
	new_SEE[piecesquare]=find_SEE_value(piecesquare);
	if (new_SEE[piecesquare]<50) new_SEE[piecesquare]=0;
	if (tur==1) {tur=2; res1=new_SEE[piecesquare];}

w_calc_exit_SEE:
	
	    		 if (discztrace>0 and ply<=discztrace and piecesquare==b6) 
			     fprintf(fp," w_pre_evt_redo_SEE-b6:%d ", new_SEE[piecesquare]);
	
	if (new_SEE[piecesquare]>w_worst_SEE) w_worst_SEE=new_SEE[piecesquare];


if (dotest==1)
    {if (tur==1) {tur=2; res1=new_SEE[piecesquare]; goto igen;}    
	 res2=new_SEE[piecesquare];
     if (ply<=iteration and res1!=res2) 
		                  {
 printf("pl##04##"); print_line();    show_board();
 printf(" premove=");
 print_a1_h8(&prefr); print_a1_h8(&preto); 
 printf(" checksq=");  print_a1_h8(&piecesquare); 
 printf(" dirfr=%d", dirfr); printf(" dirto=%d", dirto); 
 printf(" attack_b_min[piecesquare]=%d", attack_b_min[piecesquare]);  
 printf(" attack_w_min[piecesquare]=%d", attack_w_min[piecesquare]);
 printf(" sq[piecesquare]=%d", sq[piecesquare]);
 printf(" res1=%d", res1); printf(" res2=%d", res2);
 printf(" ");   press_any_key_to_continue();
                          }                         
	}
w_find_SEE_x:
	;
}

void w_pre_makestart_SEE(void)
{   char x;            
          sq_worst_score1=0; sq_worst_score2=0; sq_worst1=0; sq_worst2=0;         
          for (x=0; piliwq[x]!=0; ++x)
              {w_find_start_SEE(piliwq[x]);}
          for (x=0; piliwr[x]!=0; ++x)  
              {w_find_start_SEE(piliwr[x]);}
          for (x=0; piliwb[x]!=0; ++x)
              {w_find_start_SEE(piliwb[x]);}
          for (x=0; piliwn[x]!=0; ++x)
              {w_find_start_SEE(piliwn[x]);}
          for (x=0; piliwp[x]!=0; ++x) 
              {w_find_start_SEE(piliwp[x]);}
}

void w_pre_evt_redo_SEE(void) 
{   char x;            
          w_worst_SEE=0;
          if (sq[sq_worst1]>=w_p)    // ....... 
		     {sw_worst=1; w_find_SEE(sq_worst1); sw_worst=0; 
              if (w_worst_SEE>250)  goto evt_redo_x;
             }   
          if (sq[sq_worst2]>=w_p)   // <=b_n........ 
		     {sw_worst=1; w_find_SEE(sq_worst2); sw_worst=0; 
              if (w_worst_SEE>250)  goto evt_redo_x;
             } 
          for (x=0; piliwq[x]!=0; ++x)
              {w_find_SEE(piliwq[x]);}
	      if (w_worst_SEE>=men_value[w_r]) goto evt_redo_x; 
          for (x=0; piliwr[x]!=0; ++x)  
              {w_find_SEE(piliwr[x]);}
	      if (w_worst_SEE>=men_value[w_b]) goto evt_redo_x; 
          for (x=0; piliwb[x]!=0; ++x)
              {w_find_SEE(piliwb[x]);}
	      if (w_worst_SEE>=men_value[w_n]) goto evt_redo_x; 
          for (x=0; piliwn[x]!=0; ++x)
              {w_find_SEE(piliwn[x]);}
	      if (w_worst_SEE>=men_value[w_p]) goto evt_redo_x; 
          for (x=0; piliwp[x]!=0; ++x) 
              {w_find_SEE(piliwp[x]);}
evt_redo_x:
	;
}

int skill_bonus(int skillnumber)     
{ int wtv;

  return 0; 
	
  if (skillnumber==1) wtv=tv_s_kill1[ply];	    // scorer  27% 
  else                wtv=tv_s_kill2[ply];	
	
  if (wtv<5)  return wtv*50;
  else        return 250; 	
}

char meet_w_qrb(char fr, char to)
{ signed char dir, x, x2;

  dir=tab_dir[to][fr]; if (dir==0 or dir==21) return 0;
  x=fr+dir;
meet:
  if (sq[x]==sq_empty) {x+=dir; goto meet;}
  if (sq[x]<w_b) return 0;  
  if ((chess_variant!=shatranj and sq[x]==w_q) or 
		        	   (chess_variant!=shatranj and sq[x]==w_b and (abs(dir)==9 or abs(dir)==11)) or
                       (sq[x]==w_r and (abs(dir)==1 or abs(dir)==10))
      ); 
  else return 0;
  
  x2=x; x+=dir;  
meet2: // is there a black qrb behind?
  if (sq[x]==sq_empty) {x+=dir; goto meet2;}
  if (sq[x]>b_b) return sq[x2];  
  if ((chess_variant!=shatranj and sq[x]==b_q) or 
		        	   (chess_variant!=shatranj and sq[x]==b_b and (abs(dir)==9 or abs(dir)==11)) or
                       (sq[x]==b_r and (abs(dir)==1 or abs(dir)==10))
      ) return -1; 
  return sq[x2];	  
    	
}


char meet_b_qrb(char fr, char to)
{ signed char dir, x, x2;

  dir=tab_dir[to][fr]; if (dir==0 or dir==21) return 0;
  x=fr+dir;
meet:
  if (sq[x]==sq_empty) {x+=dir; goto meet;}
  if (sq[x]>b_b) return 0;  
  if ((chess_variant!=shatranj and sq[x]==b_q) or 
		        	   (chess_variant!=shatranj and sq[x]==b_b and (abs(dir)==9 or abs(dir)==11)) or
                       (sq[x]==b_r and (abs(dir)==1 or abs(dir)==10))
      ); 
  else return 0;	
  
    x2=x; x+=dir;  
meet2: // is there a white qrb behind?
  if (sq[x]==sq_empty) {x+=dir; goto meet2;}
  if (sq[x]<w_b) return sq[x2]; ;  
  if ((chess_variant!=shatranj and sq[x]==w_q) or 
		        	   (chess_variant!=shatranj and sq[x]==w_b and (abs(dir)==9 or abs(dir)==11)) or
                       (sq[x]==w_r and (abs(dir)==1 or abs(dir)==10))
      ) return -1; 
  return sq[x2];  
  
  
  
}




void w_prevalue_moves()

  {int man, w_min, b_min, pre_value, mat_10_0, SEE_value, fr1, fr2;
    char fr, to, to_9_10_11, promote_piece, sqfr, sqto, frsq_a1h8, oldnew, hmovehit=0; 
    char s_kill1_fr, s_kill1_to, s_kill2_fr, s_kill2_to;
//	char skm21fr, skm21to, skm22fr, skm22to, skp21fr, skp21to, skp22fr, skp22to;
    char wpiece, att, attw, attb; //, wdir, wsq;
   int p1=7, p2=7, p3=7;
   ++tv_pre_va;
//if (hash.hash_fr == 126 or hash.hash_to ==126) ++tv_hash_error;
   s_kill1_fr=simple_kill1_fr[ply]; s_kill1_to=simple_kill1_to[ply];
   s_kill2_fr=simple_kill2_fr[ply]; s_kill2_to=simple_kill2_to[ply];
//   if (ply>1) {skm21fr=simple_kill1_fr[ply-2]; skm21to=simple_kill1_to[ply-2];
//               skm22fr=simple_kill2_fr[ply-2]; skm22to=simple_kill2_to[ply-2];
//              }
//   else       {skm21fr=0; skm21to=0; skm22fr=0; skm22to=0;}           
   if (s_kill==0) {s_kill1_fr=0; s_kill2_fr=0;}
   mat_10_0=(w_materiel[ply]+b_materiel[ply]-two_kings)/(startmateriel/10);
//   mat_10_0=((abs(w_materiel[ply])+abs(b_materiel[ply])-two_kings)/(startmateriel/10));

   if (magic>=400)
	{if (magic>=400 and magic<420) p1=magic-400;
     if (magic>=420 and magic<440) p2=magic-420;
     if (magic>=440 and magic<460) p3=magic-440;
	}

     //if (ply<(iteration+1)) oldnew=1;    // olne
     //else               
		//oldnew=0;
//    if (hash.hash_fr>=a1 and ply<=first_sel_ply) oldnew=0; else   // hmmm, if there is no hit.....
//    if (hash.hash_fr>=a1) oldnew=0; else   // hmmm, if there is no hit.....
                          oldnew=1;

//if (hash.hash_fr>=a1) oldnew=9;  

   //for (move_point=0; move_fr[ply][move_point] != stop; ++move_point)
      //{fr=move_fr[ply][move_point]; to=move_to[ply][move_point]; 
       //if (fr equal hash.hash_fr and to equal hash.hash_to)
          //{move_value[ply][move_point]=int_max+2;        ++tv_hash_pre_va_hit;
           //if (info_out > 0 and ply==1) printf("hash-pre-hit=");
////           if (discztrace>0 and ply<=discztrace) fprintf(fp," P>");
           //oldnew=0; //goto *** NIX moves must be validated *** w_pre_slut;
		  //}
 ////      else        move_value[ply][move_point]=0;
	  //}


w_again:

   if (oldnew==1) w_pre_makestart_SEE(); 



   preval_to=(ply_1>=0 && move_pointer[ply_1]>=0 && move_pointer[ply_1]<max_moves_in_table) ? move_to[ply_1][move_pointer[ply_1]] : 0; frsq_a1h8=0; 
   for (move_point=0; move_fr[ply][move_point] != stop; ++move_point)
      {fr=move_fr[ply][move_point]; to=move_to[ply][move_point]; 


// always remember to discard moves
//if (oldnew<99)   {       
       if (fr==sqwk and attack_b_min[to]>=b_k)        // king in check - illegal 
		{pre_value=w_discard_move; realmoves[ply]--;
         goto w_pre_slut;}
        if (fr==sqwk and fr==e1)
			{if (to==g1)
			   {if (attack_b_min[e1]>=b_k or attack_b_min[f1]>=b_k or attack_b_min[g1]>=b_k)
		            {pre_value=w_discard_move; realmoves[ply]--;
                    }
                     goto w_pre_slut;
			   }		    
		   	 if (to==c1)
			   {if (attack_b_min[e1]>=b_k or attack_b_min[d1]>=b_k or attack_b_min[c1]>=b_k)
		            {pre_value=w_discard_move; realmoves[ply]--;
                    }
                     goto w_pre_slut;
			   }
		    }
			
		    
		    
//    if (piliwb[0]==0 and ply<plyzzz and tv_nodes>nodeszzz) {printf("##88"); shop();}
//   {pilizzz=1; check_pili();}
 
 
 			
       if (to<=h8) // promotion always used
		   {if (sel_ply_now==true)
              {if (dotest==5 and any_sel_moves==false)
                {if (sel_move(&fr, &to)>0)
				   {printf("err any-sel-moves %d %d uli_id_index=%12d", fr, to, uli_id_index); shop();}
			    }
//												   if (any_sel_moves==false) shop();
//			   if (any_sel_moves==false or sel_move(&fr, &to)==0)  // not a selektive move 
		   if (any_sel_moves==false)
		       {pre_value=w_discard_move; //shooooop(); 
                goto w_pre_slut;
			   }
			    if (any_sel_moves==false or sel_move(&fr, &to)==0)  // not a selektive move 
		       {pre_value=w_discard_move;
                goto w_pre_slut;
			   }
		      }
            //if (move_opens_for_king_attack(&fr, &to, &sqwk)==true) 
		            //{pre_value=w_discard_move;
                     //goto w_pre_slut;}
		   }
//		         }
       
       if (fr equal hash.hash_fr and to equal hash.hash_to and magic != 10)
          {pre_value=int_max+2;        ++tv_hash_pre_va_hit; hmovehit=1;
           if (info_out > 0 and ply==1) printf("hash-pre-hit=");
//           if (discztrace>0 and ply<=discztrace) fprintf(fp," P>");
           
			oldnew=0;  // ikke med når vi prøver oldnew 9/10 
//			hash.hash_fr=0; oldnew=10;   // med når vi prøver oldnew 9/10 
			
			goto w_pre_slut;
		  }
       else        pre_value=0; 

//if (oldnew>8) goto w_pre_slut;  



			
	   sqfr=sq[fr]; 

       if (to>h8)
         {unpack_promotion(&to, &to_9_10_11, &promote_piece);
          to=fr + to_9_10_11;
          man=300;
          if      (promote_piece equal w_q) pre_value += 100;
          else if (promote_piece equal w_n) pre_value += 90;
          else                              pre_value += 50;
          if (attack_b_min[to]<b_k)         pre_value +=500;  // only for Q; not N
         }
       else man=men_value[sqfr]; /* værdi af brik, der flyttes */
   sqto=sq[to];
   pre_value+=(centrum[to]-centrum[fr])*p1/7; 

   if (is_this_a_sel_ply[ply]==1)  
			{if (sel_move_mark[0]==50)          pre_value+=750;} // a check  750
   else if (is_move_a_check(&fr, &to)==true)    pre_value+=350; // a check    // 350  



   if (sqfr==w_k) {pre_value-=mat_10_0;     // not good to move king in the opening
			         if (fr==e1 and (to==g1 or to==c1)) pre_value+=30;  // castle is a good move
			        }

   if (mat_10_0>=8 and fr<=h1 and to>h1) pre_value+=10;  // pieces out in the opening
			        

   if (sqfr==w_p) {if (sq[to+9] <b_p) pre_value-=sq[to+9]*4*p2/49; // bonus for pawn-attacks
                   if (sq[to+11]<b_p) pre_value-=sq[to+11]*4*p2/49;
                   if (to>h5)                     // bonus moving passed pawn
				      {pre_value+=(70+tabrow[to]);
                       if (to<a7 and (sq[to+9]==b_p or sq[to+10]==b_p or sq[to+11]==b_p))
 		                   pre_value-=30;
				      }		
		}

   if (sqfr==w_q and attack_b_min[to]==b_k and attack_w_min[to]<w_q)  pre_value+=200; // a good check
// this is not good enough (may be covered from behind) - should be put in the code below

   if (to equal preval_to) pre_value+=pre_val(+100);

//   if (attack_w_min[to]<=w_k) pre_value+=10*px/7; // move to covered square (could be itself)

   if (sqfr==w_k) 
       {if (mat_10_0>6 and to!=g1 and to!=c1 and to!=b1) pre_value-=15;
		goto wp10;
	   }	

   if (ply>first_sel_ply+ant_sel_ply) goto w_fr_exit;  // checksearch
if (oldnew==0) 
		{ 
   if (fr==frsq_a1h8) {pre_value+=(fr2-fr1); goto w_fr_exit;}
   fr1=pre_value; frsq_a1h8=fr; 
   {                                   // look at piece on the *** from-square ***
       if (attack_b_min[fr]>=b_k) // piece attacked
         {pre_value+=(20+attack_b_min[fr]);                                  // bonus for moving attacked piece 
          if (attack_w_min[fr]>w_k) pre_value += man;                          // piece not defended; lost
          else  {w_min=men_value[attack_w_min[fr]];       // defended by w_min
				 b_min=men_value[0-(attack_b_min[fr])  ]; // attacked by b_min
                 if ((man+w_min) > b_min)                                       
                   pre_value += find_SEE_value(fr);  
                }   
         };
   }
   fr2=pre_value;
		}
w_fr_exit:




//       wsq=0;
//       if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=0;
if (oldnew==1) 
		{
       if (attack_b_min[to]>=b_k)  // look at the *** to-square *** - if it is attacked
          pre_value-=(20+attack_b_min[to]);   // punishment for moving into attack
        }
		
else
        {
       if (attack_b_min[to]>=b_k)  // look at the *** to-square *** - if it is attacked
          {pre_value-=(20+attack_b_min[to]);                                  // punishment for moving into attack
           goto wp12;
		  }
	   else   goto wp10;
        }



wp10: // check if piece is attacked from behind
 
// if not attacked
if (oldnew==0)		goto wp33;


// husk evt noget som pre_value-=(20+attack_b_min[to]); 

wp12:
       sq[to]=sqfr; sq[fr]=sq_empty; 
		if (oldnew==1) {change_pili(&fr, &to, &sqfr);      
		// what about en passant..... hmmmm
		//delete_pili(&to, &to_before);

       prefr=fr; preto=to; pretobefore=sqto;
 
       if (sqfr==w_k) start_SEE[to]=0;
       else 
	   { attb=attack_b_min[to];
	     if (attb<b_n) {att=meet_b_qrb(fr, to); if (att<0 and att>attb) attb=att;}
// NB: attack is NOT updated with the move fr-to here!
          if (attb>=b_k)  // is piece directly attacked 
             {attw=attack_w_min[to];
	          if (attw>w_n) {att=meet_w_qrb(fr, to); if (att>0 and att<attw) attw=att;}					
			  if (attw<=w_k)   // piece covered  
			    {if (attw!=sqfr) // (not by itself)
     		     {if (men_value[0-attb] >=
  // hmmmmm - kan være truet af en mindre brik bagfra.....   		     
                        (men_value[sq[to]] + men_value[attw])
    				 )
     				   start_SEE[to]=0; // piece attacked, but ok covered 
			      else start_SEE[to]=find_SEE_value(to); 
                 }
                else {//if (sqfr==w_n) start_SEE[to]=men_value[sqfr]; // knight not covered from behind 
		            //else if (attack_w_min[fr]>w_q) start_SEE[to]=men_value[sqfr]; // moving piece is not covered
//		             else if (meet_w_qrb(fr, to)==0) start_SEE[to]=men_value[sqfr]; // moving piece is not covered by qrb/direction
		             //else 
					    start_SEE[to]=find_SEE_value(to);  // covered from behind; make complete calculation   
				    }     
                }
                
         // kan være dækket bag den angribende brik (qrbp)  
                
//              else //start_SEE[to]=men_value[sqfr];	                
//               else {if (sqfr==w_n) start_SEE[to]=men_value[sqfr]; // knight not covered from behind 
//		             else if (attack_w_min[fr]>w_q) start_SEE[to]=men_value[sqfr]; // moving piece is not covered
//		             else if (meet_w_qrb(fr, to)==0) start_SEE[to]=men_value[sqfr]; // moving piece is not covered by qrb/direction
		             else 
					    start_SEE[to]=find_SEE_value(to);  // covered from behind; make complete calculation   
//				    }                  
	    	 } 
	    	 else start_SEE[to]=0;
//           else {if (sqfr==w_n) start_SEE[to]=0; // knight not attacked from behind 
//		         else if (attack_b_min[fr]<b_q) start_SEE[to]=0; // moving piece is not attacked
//		         else if (meet_b_qrb(fr, to)==0) start_SEE[to]=0; // moving piece is not attacked by qrb/direction
//		         else start_SEE[to]=find_SEE_value(to);  // attacked from behind; make complete calculation   
//				  }  
       } 	   

	         
	   
       if (start_SEE[to]<50) start_SEE[to]=0;

       
//if (dotest==1 and abs(start_SEE[to]-w_find_start_SEE(to))>50)      // dotest==111
if (dotest==1 and abs(start_SEE[to]-find_SEE_value(to))>50) 
     {
 printf("pl## W72##");  
 printf(" checksq=");  print_a1_h8(&to);   printf(" from=");  print_a1_h8(&fr);  
 printf(" attack_b_min[to]=%d", attack_b_min[to]);  
 printf(" attack_w_min[to]=%d", attack_w_min[to]);
 printf(" sq[to]=%d", sq[to]);
 printf(" start_SEE[to]=%d", start_SEE[to]); printf(" find_SEE_value(to)=%d", find_SEE_value(to));
 printf(" ");   shop();                      
     }	   
	   
	  
       
       
       
       
       
       w_pre_evt_redo_SEE();        
                        }       
//       w_pre_find_worst_SEE(); 
        else
			           {

	   SEE_value = find_SEE_value(to);    //(man - w_min); 
                       }
       sq[fr]=sqfr; sq[to]=sqto; 
		if (oldnew==1) {change_pili(&to, &fr, &sqfr);
       //add_pili(&to, &sq[to]); 
if (move_to[ply][move_point]<=h8)
	   pre_value -= w_worst_SEE; 
                       }
		else 
			           {
     pre_value -= SEE_value;
                       }
//   if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=0-SEE_value;

//   if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=0-start_SEE[to];

wp33:


       if (sqto != sq_empty) 
			{pre_value += men_value[0-(sqto)]   // value of captured piece
			              +((0-sqto)*p3/7);    // + a little extra 
// no!			 if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]+=men_value[0-(sqto)];
             if (sqfr==w_p and sqto==b_p)                 // pawn captures pawn
				 {if (sq[to-9]>sq[to-11]) wpiece=sq[to-9];    // did the captured pawn...
                  else                    wpiece=sq[to-11];   // ...attack N, B, R or Q? 
                  if (wpiece>w_p and wpiece<w_k)              // if so...
					  pre_value+=(300+(men_value[wpiece]/2)); //    add a bonus
			     }
       
            }
 
 
       if (fr equal s_kill1_fr and to equal s_kill1_to)
 				pre_value+=(60+skill_bonus(1));     //pre_val(+150);
       else
        if (fr equal s_kill2_fr and to equal s_kill2_to)
 				pre_value+=(40+skill_bonus(2)); //pre_val(+120);
// 	    else  if ((fr equal skm21fr and to equal skm21to) or
//                  (fr equal skm22fr and to equal skm22to)
//				 )  	    
// 				pre_value+=75;			
 


w_pre_slut:


// a dirty way to try running without prevalue....
       if (bishoppair equal 21) pre_value=0;

       move_value[ply][move_point]=pre_value;

//       if (is_this_a_sel_ply[ply]==1 and pre_value<-80)
//           move_fr[ply][move_point]=3; // skip this move 
	}
//	if (oldnew==9) {++tv_hashmovemissed; oldnew=1; goto w_again;}
	prefr=0; // is used in find_SEE_value
	if (hmovehit==0 and hash.hash_fr>=a1 and sel_ply_now==0) 
		{++tv_hashmovemissed;
		 if (discztrace>0 and ply<=discztrace) fprintf(fp," HashmoveMissed");
         if (dotest==8 and ply<5 and (show_hash_idx==uli_id_index or show_hash_idx>599999))
           {
             printf(" HashmoveMissed:"); 
		     print_a1_h8(&hash.hash_fr); print_a1_h8(&hash.hash_to); 
		     printf("(%ul %12d %12d)", uli_id_index, hash.hash_id, hash.hash_idx);  shop();
           }
        } 
  }



void b_prevalue_moves()

  {int man, w_min, b_min, pre_value, mat_10_0, SEE_value, fr1, fr2;
    char fr, to, to_9_10_11, promote_piece, sqfr, sqto, frsq_a1h8, oldnew, hmovehit=0; 
    char s_kill1_fr, s_kill1_to, s_kill2_fr, s_kill2_to;
    char wpiece, att, attw, attb; //, wdir, wsq;
   int p1=7, p2=7, p3=7;
   ++tv_pre_va;
//if (hash.hash_fr == 126 or hash.hash_to ==126) ++tv_hash_error;
   s_kill1_fr=simple_kill1_fr[ply]; s_kill1_to=simple_kill1_to[ply];
   s_kill2_fr=simple_kill2_fr[ply]; s_kill2_to=simple_kill2_to[ply];
   if (s_kill==0) {s_kill1_fr=0; s_kill2_fr=0;}
   mat_10_0=(w_materiel[ply]+b_materiel[ply]-two_kings)/(startmateriel/10);
//   mat_10_0=((abs(w_materiel[ply])+abs(b_materiel[ply])-two_kings)/(startmateriel/10));

   if (magic>=400)
	{if (magic>=400 and magic<420) p1=magic-400;
     if (magic>=420 and magic<440) p2=magic-420;
     if (magic>=440 and magic<460) p3=magic-440;
	}

     //if (ply<(iteration+1)) oldnew=1;    // olne
     //else               
		//oldnew=0;
		
//    if (hash.hash_fr>=a1 and ply<=first_sel_ply) oldnew=0; else   // hmmm, if there is no hit.....
//    if (hash.hash_fr>=a1) oldnew=0; else   // hmmm, if there is no hit.....
                          oldnew=1;

if (oldnew==1)   b_pre_makestart_SEE(); 

   preval_to=(ply_1>=0 && move_pointer[ply_1]>=0 && move_pointer[ply_1]<max_moves_in_table) ? move_to[ply_1][move_pointer[ply_1]] : 0; frsq_a1h8=0; 
   for (move_point=0; move_fr[ply][move_point] != stop; ++move_point)
      {fr=move_fr[ply][move_point]; to=move_to[ply][move_point];
       
//if (oldnew<99)  {
   if (fr==sqbk and attack_w_min[to]<=w_k)     // king in check - illegal 
		{pre_value=b_discard_move; realmoves[ply]--;
         goto b_pre_slut;}

   if (fr==sqbk and fr==e8)
			{if (to==g8)
			   {if (attack_w_min[e8]<=w_k or attack_w_min[f8]<=w_k or attack_w_min[g8]<=w_k)
		            {pre_value=b_discard_move; realmoves[ply]--;
                    }
                     goto b_pre_slut;
			   }		    
		   	 if (to==c8)
			   {if (attack_w_min[e8]<=w_k or attack_w_min[d8]<=w_k or attack_w_min[c8]<=w_k)
		            {pre_value=b_discard_move; realmoves[ply]--;
                    }
                     goto b_pre_slut;
			   }
		    }

       if (to<=h8) // promotion always used
		   {if (sel_ply_now==true)
              {if (dotest==5 and any_sel_moves==false)
                {if (sel_move(&fr, &to)>0)
				   {printf("err any-sel-moves %d %d uli_id_index=%12d", fr, to, uli_id_index); shop();}
			    }
			   if (any_sel_moves==false or sel_move(&fr, &to)==0)  // not a selektive move 
		       {pre_value=b_discard_move;
                goto b_pre_slut;
			   }
		      }
            //if (move_opens_for_king_attack(&fr, &to, &sqbk)==true) 
		            //{pre_value=b_discard_move;
                     //goto b_pre_slut;}
		   }
//		    } 

       if (fr equal hash.hash_fr and to equal hash.hash_to and magic != 10)
          {pre_value=int_min-2;        ++tv_hash_pre_va_hit; hmovehit=1; 
           if (info_out > 0 and ply==1) printf("hash-pre-hit=");
//           if (discztrace>0 and ply<=discztrace) fprintf(fp," P>");
           oldnew=0; goto b_pre_slut;
		  }

       else pre_value=0; 

		sqfr=sq[fr];

//		 if (discztrace>0 and ply<=discztrace and fr==b8 and to==b6)
//		    fprintf(fp," start-pre_value:%d ", pre_value);			
//		
//		   if (ply<=4 and fr==2 and  
//                                     move_fr[0][move_pointer[0]]==c5 and 
//				                     move_to[0][move_pointer[0]]==d4		                     
//                                     and 
//                                     move_fr[1][move_pointer[1]]==d3 and 
//				                     move_to[1][move_pointer[1]]==d4        
//                                     and 
//                                     move_fr[2][move_pointer[1]]==e6 and 
//				                     move_to[2][move_pointer[1]]==e7
//									 )
//									 {
//											printf(" ***b-preval %d for move ", pre_value);        
//       		                                print_a1_h8(&fr); print_a1_h8(&to);
//	                                 }  

       if (to>h8)
         {unpack_promotion(&to, &to_9_10_11, &promote_piece);
          to=fr - to_9_10_11;
          man=300;
          if      (promote_piece equal w_q) pre_value -= 100;
          else if (promote_piece equal w_n) pre_value -= 90;
          else                              pre_value -= 50;
          //shop();
          if (attack_w_min[to]>w_k)         pre_value -=500;  // only for Q; not N
         }
//       else 
	      man=men_value[0-sqfr]; /* værdi af brik, der flyttes */
   sqto=sq[to];
   pre_value-=(centrum[to]-centrum[fr])*p1/7;   

   if (is_this_a_sel_ply[ply]==1) 
			{if (sel_move_mark[0]==50)          pre_value-=750;} // a check   750
   else if (is_move_a_check(&fr, &to)==true)    pre_value-=350; // a check    // 350    

   if (sqfr==b_k) {pre_value+=mat_10_0;     // not good to move king in the opening
			         if (fr==e8 and (to==g8 or to==c8)) pre_value-=30;  // castle is a good move
			        }

   if (mat_10_0>=8 and fr>=a8 and to<a8) pre_value-=10;  // pieces out in the opening

//		 if (discztrace>0 and ply<=discztrace and fr==b8 and to==b6)
//		    fprintf(fp," pre_valueqqq:%d ", pre_value);

   if (sqfr==b_p) {if (sq[to-9] >w_p) pre_value-=sq[to-9]*4*p2/49; // bonus for pawn-attacks
                   if (sq[to-11]>w_p) pre_value-=sq[to-11]*4*p2/49;
                   if (to<a4)                     // bonus moving passed pawn
				      {pre_value-=(75-tabrow[to]);
                       if (to>h2 and (sq[to-9]==w_p or sq[to-10]==w_p or sq[to-11]==w_p))
 		                   pre_value+=30;
				      }			
		          }

   if (sqfr==b_q and attack_w_min[to]==w_k and attack_b_min[to]>b_q)  pre_value-=200; // a good check
// this is not good enough (may be covered from behind) - should be put in the code below

   if (to equal preval_to) pre_value-=pre_val(+100);

//   if (attack_b_min[to]>=b_k) pre_value-=10*px/7; // move to covered square (could be itself)

   if (sqfr==b_k) 
       {if (mat_10_0>6 and to!=g8 and to!=c8 and to!=b8) pre_value+=15;
		goto bp10;
	   }

   if (ply>first_sel_ply+ant_sel_ply) goto b_fr_exit;  // checksearch
if (oldnew==0) { 
   if (fr==frsq_a1h8) {pre_value+=(fr2-fr1); goto b_fr_exit;}
   fr1=pre_value; frsq_a1h8=fr; 
   {                                   // look at piece on the from-square
       if (attack_w_min[fr]<=w_k)                               // piece attacked
         {pre_value-=(20-attack_w_min[fr]);                                  // bonus for moving attacked piece 
          if (attack_b_min[fr]<b_k) pre_value -= man;                          // piece not defended; lost
          else {b_min=men_value[0-attack_b_min[fr]];     // defended by b_min
	            w_min=men_value[attack_w_min[fr]  ];     // attacked by w_min
                if ((man+b_min) > w_min)                                            
                   pre_value -= find_SEE_value(fr); 
               }  
         };
   }
   fr2=pre_value;
		}
b_fr_exit:
	
//			 if (discztrace>0 and ply<=discztrace and fr==b8 and to==b6)
//		    fprintf(fp," pre_value:%d ", pre_value);	
	
	

//       wsq=0;
//       if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=0;
if (oldnew==1) {
       if (attack_w_min[to]<=w_k)  // look at the to square - if it is attacked
         {pre_value+=(20-attack_w_min[to]);                                  // punishment for moving into attack
         }
               }
else
			   {
       if (attack_w_min[to]<=w_k)  // look at the to square - if it is attacked
         {pre_value+=(20-attack_w_min[to]);                                  // punishment for moving into attack
		  goto bp12;
		 }
	   else   goto bp10;
               }



bp10: // check if piece is attacked from behind

// if not attacked
if (oldnew==0)		goto bp33;


// husk evt noget som pre_value-=(20+attack_b_min[to]); 

bp12:


		 if (discztrace>0 and ply<=discztrace and fr==b8 and to==b6)
		    fprintf(fp," pre_valuebp12:%d oldnew:%d", pre_value, oldnew);	
	
	
   if (ply<=4 and fr==2 and  
                                     move_fr[0][move_pointer[0]]==c5 and 
				                     move_to[0][move_pointer[0]]==d4		                     
                                     and 
                                     move_fr[1][move_pointer[1]]==d3 and 
				                     move_to[1][move_pointer[1]]==d4        
                                     and 
                                     move_fr[2][move_pointer[1]]==e6 and 
				                     move_to[2][move_pointer[1]]==e7
									 )
									 {
											printf(" ***7 b-preval %d for move ", pre_value);        
       		                                print_a1_h8(&fr); print_a1_h8(&to);
	                                 }	
	
	
	
	
	
	
	
	
if (oldnew==0)
   {
       sq[to]=sqfr; sq[fr]=sq_empty;      // what about en passant..... hmmmm
	   SEE_value = find_SEE_value(to);    //(man - w_min); 
       sq[fr]=sqfr; sq[to]=sqto; 
       pre_value += SEE_value;
	   //if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=SEE_value;
   }
else
   {
       sq[to]=sqfr; sq[fr]=sq_empty; change_pili(&fr, &to, &sqfr);      

       prefr=fr; preto=to; pretobefore=sqto;
        
       if (sqfr==b_k) start_SEE[to]=0;
       else 
	   { attw=attack_w_min[to];
	     if (attw>w_n) {att=meet_w_qrb(fr, to); if (att>0 and att<attw) attw=att;}
// NB: attack is NOT updated with the move fr-to here!
          if (attw<=w_k)  // is piece directly attacked 
             {attb=attack_b_min[to];
	          if (attb<b_n) {att=meet_b_qrb(fr, to); if (att<0 and att>attb) attb=att;}					
			  if (attb>=b_k) // piece covered  
			    {if (attb!=sqfr) //   (not by itself)
     		     {if (men_value[attw] >=
                        (men_value[0-sq[to]] + men_value[0-attb])
    				 )
     				   start_SEE[to]=0; // piece attacked, but ok covered 
		           else start_SEE[to]=find_SEE_value(to);  // covered from behind; make complete calculation   
				  }

                else  start_SEE[to]=find_SEE_value(to); 
                 }
				 
	// kan være dækket af en brik bag ved den angribende brik			 
				  
//              else start_SEE[to]=men_value[0-sqfr];				 
				                
//            else  
//		        {if (sqfr==b_n) start_SEE[to]=men_value[0-sqfr]; // knight not covered from behind 
//		             else if (attack_b_min[fr]<b_q) start_SEE[to]=men_value[0-sqfr]; // moving piece is not covered
//		             else if (meet_b_qrb(fr, to)==0) start_SEE[to]=men_value[0-sqfr]; // moving piece is not covered by qrb/direction
		             else start_SEE[to]=find_SEE_value(to);  // covered from behind; make complete calculation   
//				  }                  

//            else   
//		        {if (sqfr==b_n) start_SEE[to]=men_value[0-sqfr]; // knight not covered from behind 
//		             else if (attack_b_min[fr]<b_q) start_SEE[to]=men_value[0-sqfr]; // moving piece is not covered
////		             else if (meet_b_qrb(fr, to)==0) start_SEE[to]=men_value[0-sqfr]; // moving piece is not covered by qrb/direction
//		             else start_SEE[to]=find_SEE_value(to);  // covered from behind; make complete calculation   
//				  }   
             } 	
	    	 else start_SEE[to]=0;			 
			 			             
//           else {if (sqfr==b_n) start_SEE[to]=0; // knight not attacked from behind 
//		         else if (attack_w_min[fr]>w_q) start_SEE[to]=0; // moving piece is not attacked
//		         else if (meet_w_qrb(fr, to)==0) start_SEE[to]=0; // moving piece is not attacked by qrb/direction
//		         else start_SEE[to]=find_SEE_value(to);  // attacked from behind; make complete calculation   
//				  }  
       } 
	   
	   
       if (start_SEE[to]<50) start_SEE[to]=0;


//if (dotest==1 and abs(start_SEE[to]-b_find_start_SEE(to))>50)      // dotest==111
if (dotest==1 and abs(start_SEE[to]-find_SEE_value(to))>50)  
     {
 printf("pl##72##");  
 printf(" checksq=");  print_a1_h8(&to);   printf(" from=");  print_a1_h8(&fr);  
 printf(" attack_b_min[to]=%d", attack_b_min[to]);  
 printf(" attack_w_min[to]=%d", attack_w_min[to]);
 printf(" sq[to]=%d", sq[to]);
 printf(" start_SEE[to]=%d", start_SEE[to]); printf(" find_SEE_value(to)=%d", find_SEE_value(to));
 printf(" ");   shop();                      
     }	   
	   
	   
	   
	             
       b_pre_evt_redo_SEE();        
       
       sq[fr]=sqfr; sq[to]=sqto; change_pili(&to, &fr, &sqfr);

if (move_to[ply][move_point]<=h8)
	   pre_value += w_worst_SEE; 
	   
		 if (discztrace>0 and ply<=discztrace and fr==b8 and to==b6)
		    fprintf(fp," pre_value:%d w_worst_SEE:%d", pre_value, w_worst_SEE);	   
	   

//       if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]=start_SEE[to]; 
   }
bp33:
       if (sqto != sq_empty) 
			{pre_value -= (men_value[sqto]   // value of captured piece
			              +(sqto*p3/7));    // + a little extra..............................??? 
//			 if (ply==last_ply-1) prevalue_to_for_last_ply[move_point]-=men_value[sqto];
             if (sqfr==b_p and sqto==w_p)                 // pawn captures pawn
				 {if (sq[to+9]<sq[to+11]) wpiece=sq[to+9];    // did the captured pawn...
                  else                    wpiece=sq[to+11];   // ...attack N, B, R or Q? 
                  if (wpiece<b_p and wpiece>b_k)              // if so...
					  pre_value-=(300+(men_value[0-wpiece]/2)); //    add a bonus
			     }       
            }
 
 
    if (ply<=4 and fr==2 and  
                                     move_fr[0][move_pointer[0]]==c5 and 
				                     move_to[0][move_pointer[0]]==d4		                     
                                     and 
                                     move_fr[1][move_pointer[1]]==d3 and 
				                     move_to[1][move_pointer[1]]==d4        
                                     and 
                                     move_fr[2][move_pointer[1]]==e6 and 
				                     move_to[2][move_pointer[1]]==e7
									 )
									 {
											printf(" ***9 b-preval %d for move ", pre_value);        
       		                                print_a1_h8(&fr); print_a1_h8(&to);
	                                 }	
 
 
 
 
 
 
       if (fr equal s_kill1_fr and to equal s_kill1_to) 
			pre_value-=(60+skill_bonus(1));    //pre_val(-150);
       else 
       if (fr equal s_kill2_fr and to equal s_kill2_to)
         	pre_value-=(40+skill_bonus(2));    //pre_val(-120);
       


b_pre_slut:

// a dirty way to try running without prevalue....
       if (bishoppair equal 21) pre_value=0;

       move_value[ply][move_point]=pre_value;
       
   if (ply<=4 and fr==b2 and  
                                     move_fr[0][move_pointer[0]]==c5 and 
				                     move_to[0][move_pointer[0]]==d4		                     
                                     and 
                                     move_fr[1][move_pointer[1]]==d3 and 
				                     move_to[1][move_pointer[1]]==d4        
                                     and 
                                     move_fr[2][move_pointer[1]]==e6 and 
				                     move_to[2][move_pointer[1]]==e7
									 )
									 {
											printf(" ***b-preval %d for move ", pre_value);        
       		                                print_a1_h8(&fr); print_a1_h8(&to);
	                                 }

//       if (is_this_a_sel_ply[ply]==1 and pre_value>+80)
//           move_fr[ply][move_point]=3; // skip this move 

	}
	prefr=0; // is used in find_SEE_value
	if (hmovehit==0 and hash.hash_fr>=a1 and sel_ply_now==0) 
		{++tv_hashmovemissed;
		 if (discztrace>0 and ply<=discztrace) fprintf(fp," HashmoveMissed");
         if (dotest==8 and ply<5 and (show_hash_idx==uli_id_index or show_hash_idx>599999)) 
			{
             printf(" HashmoveMissed:"); 
		     print_a1_h8(&hash.hash_fr); print_a1_h8(&hash.hash_to);
             printf("(%ul %12d %12d)", uli_id_index, hash.hash_id, hash.hash_idx);  shop();
            }
        } 
  }

 


void get_next_good_move()
   {
gngm2:

   if (dotest==1 and move_pointer[ply]>=mobilitet[ply])
	{  printf("  ****pointer>mobilitet****  "); 
//		printf("   move_pointer[ply]>mobilitet[ply]");    shop(); 
	}



   get_next_good_move2();
   if (abs(move_value[ply][move_pointer[ply]])==b_discard_move) 
      move_pointer[ply]=mobilitet[ply];   //-1;



		//and move_fr[ply][move_pointer[ply]]!=stop)
     //{// movepointer = mobilitet....   er hurtigere 
      //++move_pointer[ply];
	     //goto gngm2;
	 //}
  }



void get_next_good_move2()
/* Dette ser noget rodet ud, men der sker simpelthen det, at man sikrer
   sig, at det bedste af de resterende træk kommer op som det forreste
   af de resterende træk og altså bliver prøvet først.
*/
  { char gem_i, best_i, anne, *lars, *torben; register  char i, *x;
   int best_z, *jens, dina; register int *hanne;
    char wchar; int wint, wx;

   if (ply==0 and move_pointer[0]==0 and iteration>1 and move_fr[0][0]!=stop)
		// why is this fix needed?
	{wx=find_move_index(&best_move_fr[0], &best_move_to[0]);
     if (wx!=-1) //{happens[5]='5'; goto x_gngm;}   
      {wchar=move_fr[0][0];   move_fr[0][0]=move_fr[0][wx];       move_fr[0][wx]=wchar;
       wchar=move_to[0][0];   move_to[0][0]=move_to[0][wx];       move_to[0][wx]=wchar;
       wint=move_value[0][0]; move_value[0][0]=move_value[0][wx]; move_value[0][wx]=wint;
	   goto x_gngm; 
      }
    }

   i=move_pointer[ply]; gem_i=i; best_i=i;
   hanne=&move_value[ply][i];
   x=&move_fr[ply][i];

  if (wh_bl equal white) 
   {best_z=int_min; 
   for (lars=x; *x!=stop; ++x)
      {if (*hanne>best_z)
         {best_z=*hanne; best_i=i; torben=x; jens=hanne;}
       ++i; ++hanne;
      };
   }
  else
   {best_z=int_max;
   for (lars=x; *x!=stop; ++x)
      {if (*hanne<best_z)
         {best_z=*hanne; best_i=i; torben=x; jens=hanne;}
       ++i; ++hanne;
      };
   }


   if (gem_i != best_i)
     {anne=move_to[ply][gem_i];
                 move_to[ply][gem_i]=move_to[ply][best_i];
                                move_to[ply][best_i]=anne;
      anne=*lars; *lars=*torben; *torben=anne;
      dina=move_value[ply][gem_i];
                 move_value[ply][gem_i]=*jens;
                                *jens=dina;
///      dina=oldpre_value[ply][gem_i];
///                 oldpre_value[ply][gem_i]=oldpre_value[ply][best_i];
///                                oldpre_value[ply][best_i]=dina;
     }
x_gngm: 
  
;
}




int move_opens_for_king_attack( char *fr,  char *to,  char *kingsq)
 {

    char dir, *idx2, king, dd; // *gangart, 

   dir=tab_dir[*fr][*kingsq];
   if (dir==0 or dir==21) goto mofka_exit;    // nightrider.... hmmmmmmmm

   //printf("\n discovered dir=%d   man=%d", dir, man); 
   //shooooop();

   if (abs(dir)==abs(tab_dir[*fr][*to])) goto mofka_exit; // nothing is opened 

   king=sq[*kingsq];
   if         (king==w_k) {if (attack_b_min[*fr]<b_k) goto mofka_exit;}
   else    if (king==b_k) {if (attack_w_min[*fr]>w_k) goto mofka_exit;} 
   idx2=&sq[*fr]; //gangart=dir;

i_m_a_c_105:                    /* et skridt mere i den givne retning */
   idx2 += dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_105;
   if (*idx2 equal king) {goto i_m_a_c_150;}
   goto mofka_exit;

i_m_a_c_150:

   dir=0-dir;

   //printf("\n discovered 0-dir=%d   man=%d", dir, man); 
   //shooooop(); 
   idx2=&sq[*fr]; //gangart=dir;
   dd=*fr;
i_m_a_c_155:                    /* et skridt mere i den givne retning */
   idx2 += dir; dd+=dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_155;
   if (king==w_k)
	     {if ((chess_variant!=shatranj and *idx2==b_q) or 
		        	   (chess_variant!=shatranj and *idx2==b_b and (abs(dir)==9 or abs(dir)==11)) or
                       (*idx2==b_r and (abs(dir)==1 or abs(dir)==10))
			 )
			   goto in_check;
		 }
    else
         {if ((chess_variant!=shatranj and *idx2==w_q) or 
		        	   (chess_variant!=shatranj and *idx2==w_b and (abs(dir)==9 or abs(dir)==11)) or
                       (*idx2==w_r and (abs(dir)==1 or abs(dir)==10))
			 )
			   goto in_check;
		 }

goto mofka_exit; 
		
in_check:

return true;		
		
 
//   
// test for nightrider...

mofka_exit:
return false;
}




void is_move_a_check_full( char *fr,  char *to)
 

{
    char man, absman, dir, *gangart, *idx2, enemy_king, sq_enemy_king, dd, oldto, to_9_10_11; // sw=0, 

   checking_direction1=0; checking_direction2=0; 
   sq_checked_king=0; sq_checking_man=0;

   if (*to>h8) /* ved forvandling skal to-feltet beregnes */
     {oldto=*to; unpack_promotion(to, &to_9_10_11, &man);
      if (*fr>h6) *to=*fr + to_9_10_11; else {*to=*fr - to_9_10_11; man=0-man;}

      if (discztrace>0 and ply<=discztrace) 
		 fprintf(fp," to+man=%d,%d,%d,%d", *to, man, to_9_10_11, oldto);
	 }
   else {oldto=0;
         if (sq[*fr] equal sq_empty) man=sq[*to]; else man=sq[*fr];
	    }
   
   absman=abs(man);  

   //printf("\n *fr=%d   *to=%d", *fr, *to); 
   //shooooop(); 


   if (man >= w_p) {sq_enemy_king=sqbk; enemy_king=b_k;}
   else            {sq_enemy_king=sqwk; enemy_king=w_k;}

   if (absman equal w_k) goto discovered;

   if (chess_variant equal shatranj) {
       if (absman == w_q) {
           int d = (int)sq_enemy_king - (int)*to;
           if (d == 9 or d == -9 or d == 11 or d == -11) {
               sq_checked_king = sq_enemy_king; sq_checking_man = *to;
               checking_direction1 = (char)d;
           }
           goto discovered;
       }
       if (absman == w_b) {
           int d = (int)sq_enemy_king - (int)*to;
           if (d == 18 or d == -18 or d == 22 or d == -22) {
               sq_checked_king = sq_enemy_king; sq_checking_man = *to;
               checking_direction1 = (char)d;
           }
           goto discovered;
       }
   }

   dir=tab_dir[*to][sq_enemy_king];  
 
		 if (dir==0 and knight[0] != more_steps)  goto discovered;
		 else {if (absman==w_n) 
			      {if (dir==21) {sq_checked_king=sq_enemy_king; sq_checking_man=*to; 
				                 checking_direction1=sq_enemy_king - *to; goto discovered;}  // zdir1
			       else {if (dir==0 and knight[0] equal more_steps) 
					               {gangart=knight; goto i_m_a_c_10;}
			  	         else  goto discovered; 
			            }
		          }
               
               else 
	             if (dir==0 or dir==21 or 
		        	   (absman==w_r and (abs(dir)==9 or abs(dir)==11)) or
                       (absman==w_b and (abs(dir)==1 or abs(dir)==10))  
                    )
			         goto discovered;
	          }
	    


        if (man equal w_p)
          {if (*to + 9 == sq_enemy_king or *to + 11 == sq_enemy_king)      // zdir1  
                {sq_checked_king=sq_enemy_king; sq_checking_man=*to; checking_direction1=dir; goto discovered;}
           else  goto discovered;
          }
        if (man equal b_p)
          {if (*to - 9 == sq_enemy_king or *to - 11 == sq_enemy_king)  
                {sq_checked_king=sq_enemy_king; sq_checking_man=*to; checking_direction1=dir; goto discovered;}
           else  goto discovered;
          }

   //printf("\n dir=%d   man=%d", dir, man); 
   //shooooop();



   idx2=&sq[*to]; //gangart=dir;

i_m_a_c_5:                    /* et skridt mere i den givne retning */
   idx2 += dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_5;  // zdir1
   if (*idx2 equal enemy_king) {sq_checked_king=sq_enemy_king; sq_checking_man=*to; checking_direction1=dir; goto discovered;}
   goto i_m_a_c_90;


i_m_a_c_10:    // nightrider                /* ny retning */
   if (*++gangart equal stop)  goto discovered; /* ikke flere retninger */
   if (*to > sq_enemy_king and *gangart > 0) goto i_m_a_c_10; /* forkert */
   if (*to < sq_enemy_king and *gangart < 0) goto i_m_a_c_10; /* retning */
   idx2=&sq[*to];

i_m_a_c_20:                    /* et skridt mere i den givne retning */
   idx2 += *gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_20;  
   if (*idx2 equal enemy_king) {sq_checked_king=sq_enemy_king; sq_checking_man=*to; 
		                        checking_direction1=sq_enemy_king - *to; goto discovered;}  // zdir1
   goto i_m_a_c_10;


i_m_a_c_90:

   if (variant && chess_variant!=normal and absman==w_q) 
		{if (chess_variant==q_is_rn or chess_variant==q_is_bn) 
			{if (dir==21) {sq_checked_king=sq_enemy_king; sq_checking_man=*to; 
				           checking_direction1=sq_enemy_king - *to; goto discovered;}} // zdir1
        }

discovered:

   dir=tab_dir[*fr][sq_enemy_king];
   if (dir==0 or dir==21) goto full_exit;    // nightrider.... hmmmmmmmm

   //printf("\n discovered dir=%d   man=%d", dir, man); 
   //shooooop();

   if (abs(dir)==abs(tab_dir[*fr][*to])) goto full_exit; // nothing is opened 
 
   idx2=&sq[*fr]; //gangart=dir;

i_m_a_c_105:                    /* et skridt mere i den givne retning */
   idx2 += dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_105;
   if (*idx2 equal enemy_king) {goto i_m_a_c_150;}
   goto full_exit;

i_m_a_c_150:

   dir=0-dir;

   //printf("\n discovered 0-dir=%d   man=%d", dir, man); 
   //shooooop(); 
   idx2=&sq[*fr]; //gangart=dir;
   dd=*fr;
i_m_a_c_155:                    /* et skridt mere i den givne retning */
   idx2 += dir; dd+=dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_155;
   if (enemy_king==w_k)
	     {if ((chess_variant!=shatranj and *idx2==b_q) or 
		        	   (chess_variant!=shatranj and *idx2==b_b and (abs(dir)==9 or abs(dir)==11)) or
                       (*idx2==b_r and (abs(dir)==1 or abs(dir)==10))
			 )
			   goto in_check;
		 }
    else
         {if ((chess_variant!=shatranj and *idx2==w_q) or 
		        	   (chess_variant!=shatranj and *idx2==w_b and (abs(dir)==9 or abs(dir)==11)) or
                       (*idx2==w_r and (abs(dir)==1 or abs(dir)==10))
			 )
			   goto in_check;
		 }

goto full_exit; 
		
in_check:

//int move_opens_for_king_attack( char *fr,  char *to,  char *kingsq)
   if (checking_direction1==0) {checking_direction1=0-dir;  // zdir1
		                        sq_checked_king=sq_enemy_king; sq_checking_man=dd;}
   else                        checking_direction2=0-dir; 		
		
 
//   
// test for nightrider...

full_exit:
	if (oldto>0) *to=oldto;

}




int is_move_a_check( char *fr,  char *to)
/* denne funktion undersger, om et trk giver skak */
/* input er et trk (fra og til), skakbrttet(sq), wh_bl, sq_b/w_k[ply] */
/* bemrk at ved ply==last_ply er trkket udfrt p brttet.... */
/* denne funktion returnerer false/true */
/* formlet er at udvlge de skakgivende trk til den selektive search. */
/* rokade og forvandling tages der ikke hensyn til her, da disse trk altid
   er med i den selektive search alligevel */

{
    char man, absman, dir, *gangart, *idx2, enemy_king, sq_enemy_king; //, sw=0;

   if (sq[*fr] equal sq_empty) man=sq[*to]; else man=sq[*fr];
   
   absman=abs(man); 


 

   if (absman equal w_k) return false;

   if (man >= w_p) {sq_enemy_king=sqbk; enemy_king=b_k;}
   else            {sq_enemy_king=sqwk; enemy_king=w_k;}


//goto old_stuff;
   if (chess_variant equal shatranj) {
       if (absman == w_q) {
           int d = (int)sq_enemy_king - (int)*to;
           return (d == 9 or d == -9 or d == 11 or d == -11);
       }
       if (absman == w_b) {
           int d = (int)sq_enemy_king - (int)*to;
           return (d == 18 or d == -18 or d == 22 or d == -22);
       }
   }

   dir=tab_dir[*to][sq_enemy_king];  
 
		 if (dir==0 and knight[0] != more_steps) return false;
		 else {if (absman==w_n) 
			      {if (dir==21) return true; 
			       else {if (dir==0 and knight[0] equal more_steps) 
					               {gangart=knight; goto i_m_a_c_10;}
			  	         else return false; 
			            }
		          }
               
               else 
	             if (dir==0 or dir==21 or 
		        	   (absman==w_r and (abs(dir)==9 or abs(dir)==11)) or
                       (absman==w_b and (abs(dir)==1 or abs(dir)==10))  
                    )
			        return false;
	          }
	    


        if (man equal w_p)
          {if (*to + 9 == sq_enemy_king or *to + 11 == sq_enemy_king)  
                return true;
           else return false;
          }
        if (man equal b_p)
          {if (*to - 9 == sq_enemy_king or *to - 11 == sq_enemy_king)  
                return true;
           else return false;
          }

   idx2=&sq[*to]; //gangart=dir;

i_m_a_c_5:                    /* et skridt mere i den givne retning */
   idx2 += dir;   //*gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_5;
   if (*idx2 equal enemy_king) return true;
   goto i_m_a_c_90;


i_m_a_c_10:    // nightrider                /* ny retning */
   if (*++gangart equal stop) return false; /* ikke flere retninger */
   if (*to > sq_enemy_king and *gangart > 0) goto i_m_a_c_10; /* forkert */
   if (*to < sq_enemy_king and *gangart < 0) goto i_m_a_c_10; /* retning */
   idx2=&sq[*to];

i_m_a_c_20:                    /* et skridt mere i den givne retning */
   idx2 += *gangart;
   if (*idx2 equal sq_empty) goto i_m_a_c_20;
   if (*idx2 equal enemy_king) return true;
   goto i_m_a_c_10;


i_m_a_c_90:

   if (variant && chess_variant!=normal and absman==w_q) 
		{if (chess_variant==q_is_rn or chess_variant==q_is_bn) 
			{if (dir==21) return true;}
        }

//   return false;
     return move_opens_for_king_attack(fr, to, &sq_enemy_king);  // discovered check
}





int is_move_a_sel_move( char *fr,  char *to)
{  // int man, enemy_man, gain;
    char depth, wfr, wto, ch2, ch3;

/* finder selektive træk - not really seldelay, but...
   denne funktion kaldes ikke med rokade eller forvandling.   */



// passed pawns
   if (wh_bl equal white) 
  {
    if (*to>=a7 and sq[*fr] equal w_p) return 5;
    if (*to>=a5 and sq[*fr] equal w_p) 
       {if (sq[*to+9]  != b_p and sq[*to+10] != b_p and sq[*to+11] != b_p and 
            sq[*to+19] != b_p and sq[*to+20] != b_p and sq[*to+21] != b_p 
				// attack_b_min kan nu godt bruges her... hmmmm
           )
            if ((*to<=h5 and (w_materiel[ply]+b_materiel[ply]-(two_kings))<2000) or 
                (*to<=h6 and (w_materiel[ply]+b_materiel[ply]-(two_kings))<3500) 
               ) 
               return 4;
       }
  }
   else
  {
    if (*to<=h2 and sq[*fr] equal b_p) return 5;
    if (*to<=h4 and sq[*fr] equal b_p) 
       {if (sq[*to-9]  != w_p and sq[*to-10] != w_p and sq[*to-11] != w_p and 
            sq[*to-19] != w_p and sq[*to-20] != w_p and sq[*to-21] != w_p 
           ) 
            if ((*to>=a4 and (w_materiel[ply]+b_materiel[ply]-(two_kings))<2000) or 
                (*to>=a3 and (w_materiel[ply]+b_materiel[ply]-(two_kings))<3500) 
               ) 
               return 4;
       }
  }

   depth=ply - first_sel_ply; 
   if (depth>ant_sel_ply) goto a_check;  // checksearch   


   if (wh_bl equal white) goto w_moves;
   else                   goto b_moves;


w_moves: 

    //if (only_recapture equal true)     // use this......... hmmmmmmmm
      //{if (sq[*to] != sq_empty and
           //(men_value[sq[*to] * -1] +
            //w_materiel[ply]-b_materiel[ply]) >=
             //(w_materiel[0]-b_materiel[0])
          //)
            //return true;
       //else 
         //if (depth>2) return false;
         //else return is_move_a_check(fr, to); vvv goto a_move   
      //}

//    if (depth>ant_sel_ply) goto w_m_1;

//    if (depth equal 0 and sq[*to] != sq_empty) return 1;
          /* alle slag i frste ply i den selektive search tages med */
 
// a pawn attacks an enemy piece
    if (magic==14 and sq[*fr] equal w_p and
         (sq[*to+9] < b_p or sq[*to+11] < b_p)
       )                                              return 2;
 
// a pawn attacks two enemy pieces
    if (sq[*fr] equal w_p and
         (sq[*to+9] < b_p and sq[*to+11] < b_p)
       )                                              return 3;
//w_m_1:

if (sq[*to] != sq_empty) 
	 {if 
		((men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75)>best_score[ply])
			 return 20;
      else if (discztrace>0 and ply<=discztrace)
        {wfr=*fr; wto=*to;
         sq120_to_koordinat(&wfr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&wto, &ch2, &ch3);
         fprintf(fp,"%1c%1c skippes",'a' - 1 + ch2, '0' + ch3);
         fprintf(fp,"(men=%d score=%d ", men_value[sq[*to] * -1], best_score[ply]);
	     fprintf(fp,"w=%d b=%d ", w_materiel[ply], b_materiel[ply]); 
         fprintf(fp,"mat=%d)", men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75);
        }  
     }
   //{
    //if (iteration>0 /*or ply>(4+last_sel_ply+gem_check_search-2)*/ )  
     //{if (sq[*to] != sq_empty)
        //{man=men_value[sq[*fr]]; /* vrdi af brik */
         //enemy_man=men_value[sq[*to] * -1];
         //if (attack_b_min[*to]<b_k)
//// mangler: udaekket hvis daekket af K og truet af en anden brik......
             //gain=enemy_man;        /* en udkket brik sls */
         //else gain=enemy_man - man; /* modstanderen kan sl igen */
	     //if ((gain>-75 and depth<=2)  // allows BxN
			  //or (gain>75 and depth<=4)
			  //or (gain>175)			
		    //)
////         if ((w_materiel[ply]-b_materiel[ply]+gain) >
////             (w_materiel[0]-b_materiel[0]))
 ///* slag undersøges herefter kun, hvis de kan give materielt overskud */
            //return true;
        //}
     //}
   //}
//    if (iteration>0 and depth>6) return false;
//    else 
//		return is_move_a_check(fr, to);

	goto a_check;

b_moves: 

    //if (only_recapture equal true)
      //{if (sq[*to] != sq_empty and
           //(-men_value[sq[*to]     ] +
            //w_materiel[ply]-b_materiel[ply]) <=
             //(w_materiel[0]-b_materiel[0])
          //)
            //return true;
       //else if (depth>2) return false;
            //else return is_move_a_check(fr, to); vvv goto a_move 
      //}

//    if (depth>ant_sel_ply) goto b_m_1;

//    if (depth equal 0 and sq[*to] != sq_empty) return true;
          /* alle slag i frste ply i den selektive search tages med */

    if (magic==14 and sq[*fr] equal b_p and
         (sq[*to-9] > w_p or sq[*to-11] > w_p)
       )                                              return 2;

    if (sq[*fr] equal b_p and
         (sq[*to-9] > w_p and sq[*to-11] > w_p)
       )                                              return 3;

//b_m_1:
 
if (sq[*to] != sq_empty)
   {if ((w_materiel[ply]-b_materiel[ply]-men_value[sq[*to]]-75)<best_score[ply])
			 return 20;
    else if (discztrace>0 and ply<=discztrace)
        {wfr=*fr; wto=*to;
         sq120_to_koordinat(&wfr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&wto, &ch2, &ch3);
         fprintf(fp,"%1c%1c skippes",'a' - 1 + ch2, '0' + ch3);
         fprintf(fp,"(men=%d score=%d ", men_value[sq[*to]     ], best_score[ply]);
	     fprintf(fp,"w=%d b=%d ", w_materiel[ply], b_materiel[ply]); 
         fprintf(fp,"mat=%d)", men_value[sq[*to]     ]+w_materiel[ply]-b_materiel[ply]+75);
        }
    }  
   //{
    //if (iteration>0 /*or ply>(4+last_sel_ply+gem_check_search-2)*/     )
     //{if (sq[*to] != sq_empty)
        //{man=men_value[sq[*fr] * -1]; /* vrdi af brik */
         //enemy_man=men_value[sq[*to]];
         //if (attack_w_min[*to]>w_k)
             //gain=enemy_man;        /* en udkket brik sls */
         //else gain=enemy_man - man; /* modstanderen kan sl igen */
	     //if ((gain>-75 and depth<=2)  // allows BxN
			  //or (gain>75 and depth<=4)
			  //or (gain>175)			
		    //)
////         if ((w_materiel[ply]-b_materiel[ply]-gain) <
////             (w_materiel[0]-b_materiel[0]))
 ///* slag undersges herefter kun, hvis de kan give materielt overskud */
            //return true;
        //}
     //}
   //}
//    if (iteration>0 and depth>6) return false;
//    else 
//		return is_move_a_check(fr, to);

a_check:
   if (is_move_a_check(fr, to)==true) return 50;
   else return 0;

}

int sel_move( char *ch1,  char *ch2)
{   int dum;
    dum=is_move_a_sel_move(ch1, ch2);
    if (dum equal 0) ++tv_non_sel_move;
	sel_move_mark[0]=dum;    // tidligere blev move_point brugt som index 
    return dum;
}


int pawncovered( char x)
{  
     if (variant && sq[x]>=w_p){
                 
     if (sq[x-9]==w_p or sq[x-11]==w_p) 
        return true; 
        else 
        return false;
         }else{
               if (variant && sq[x+9]==b_p or variant && sq[x+11]==b_p) 
               return true; 
               else 
               return false;
               }  
}

void w_attack_quiet( char ch2)
{
    if (quiet==true and sq[ch2]<=b_p)             //pawnquiet
	  {if (attack_b_min[ch2]<b_k or      // not covered
             (attack_w_min[ch2]<abs(sq[ch2]) and (sq[ch2]!=b_b or attack_w_min[ch2]!=w_n))
          )
        quiet=false;  
      }
}

void b_attack_quiet( char ch2)
{
    if (quiet==true and sq[ch2]>=w_p)             //pawnquiet
	  {if (attack_w_min[ch2]>w_k or      // not covered
             (abs(attack_b_min[ch2])<sq[ch2] and (sq[ch2]!=w_b or attack_b_min[ch2]!=b_n))
          )
        quiet=false;  
      }
}

void generate_moves_2( char *gangart,  char ch1)
{
    char sc1;
    char ch2;


   if (variant && chess_variant equal pawnfreeze and pawncovered(ch1) equal true)
      goto g_m2_exit;

   if (sq[ch1]<b_k or sq[ch1]>w_k or (sq[ch1]<w_p and sq[ch1]>b_p))
		{printf(" ingen brik til ch1:"); print_a1_h8(&ch1);  
		  if (gen_moves_mode equal only_attack) printf(" gen_moves_mode equal only_attack");
		 printf(" black queen="); print_a1_h8(&pilibq[0]);
		shop();  }

   if (*sq_idx<b_k or *sq_idx>w_k or (*sq_idx<w_p and *sq_idx>b_p))
		{printf(" ingen brik til *sq_idx:"); print_a1_h8(sq_idx);  
		shop();  }
   if (pilibq[0]>0 and sq[pilibq[0]]!=b_q)
		{printf(" black queen ikke på:"); print_a1_h8(&pilibq[0]);
		shop();  }


   sc1 = *gangart;   /* husk at D,L & T gr lange ture */

g_m2_10:                    /* ny retning */
   if (*++gangart equal stop) goto g_m2_90; /* ikke flere retninger */

   ch2=ch1; sq_idx2=sq_idx;

g_m2_20:                    /* et skridt mere i den givne retning */
   sq_idx2 += *gangart; ch2 += *gangart;
   if (*sq_idx2 equal sq_illegal) goto g_m2_10; /* udenfor brættet */





   if (wh_bl equal white)
     {if (*sq_idx < attack_w_min[ch2])
        {attack_w_min[ch2]=*sq_idx; w_attack_quiet(ch2); //SkalFjernes}
		 if (attack_w_min[ch2]==-1) 
				{print_a1_h8(&ch1);   print_a1_h8(&ch2); shop();  }
      if (gen_moves_mode equal only_attack)
           {if (ch2 equal sqbk)
              {if (checking_direction1 equal 0)
                 {sq_checking_man=ch1;
                  checking_direction1=*gangart;  // zdir1
                  sq_checked_king=ch2;
                 }
               else checking_direction2=*gangart; /* dobbeltskak! */
              }
           }
      else if (ply > 0 and ch2 equal sqbk)
                  {make2_move_status=pseudo_move;
// ups - the king can be captured - the previous move was illegal
                  }

         } // SkalIndsættes        
     }
   else
     {if (*sq_idx > attack_b_min[ch2])
        {attack_b_min[ch2]=*sq_idx;  b_attack_quiet(ch2); //SkalFjernes}
		 if (attack_b_min[ch2]==-1) 
				{print_a1_h8(&ch1);   print_a1_h8(&ch2); shop();  }
      if (gen_moves_mode equal only_attack)
           {if (ch2 equal sqwk)
              {if (checking_direction1 equal 0)
                 {sq_checking_man=ch1;
                  checking_direction1=*gangart;
                  sq_checked_king=ch2;
                 }
               else checking_direction2=*gangart; /* dobbeltskak! */
              }
           }
      else if (ply > 0 and ch2 equal sqwk)
                  {make2_move_status=pseudo_move;
// ups - the king can be captured - the previous move was illegal
                  }


        } //SkalIndsættes        
     }



   if (wh_bl equal white and *sq_idx2 >= w_p) goto g_m2_10;
   if (wh_bl equal black and *sq_idx2 <= b_p) goto g_m2_10;
                   /* en brik af samme farve */

   if (gen_moves_mode equal only_attack) goto g_m2_80;
   if (*sq_idx equal w_k)
     {//if (attack_b_min[ch2]>=b_k) goto g_m2_10;
      //else
        {if ( ((ch2 - ch1) equal checking_direction1 and
                sq[sq_checking_man] != b_p
              )
                                                             or
              ((ch2 - ch1) equal checking_direction2 and
                sq[ch1 - checking_direction2] != b_p
              )
				or sq[ch2+9]==b_p or sq[ch2+11]==b_p 
            )
           goto g_m2_10;
         else goto g_m2_70;
        }
     }

   if (*sq_idx equal b_k)
     {//if (attack_w_min[ch2]<=w_k) goto g_m2_10;
      //else
        {if ( ((ch2 - ch1) equal checking_direction1 and
                sq[sq_checking_man] != w_p
              )
                                                             or
              ((ch2 - ch1) equal checking_direction2 and
                sq[ch1 - checking_direction2] != w_p
              )
				or sq[ch2-9]==w_p or sq[ch2-11]==w_p 
            )
           goto g_m2_10;
         else goto g_m2_70;
        }
     }
 
   if (checking_direction1 != 0 and sq_avoid_check[ch2] equal false)    
     goto g_m2_80;

g_m2_70:
        
   if (only_kingmoves_from==0 or only_kingmoves_from==ch1)
   {
//    if (sel_ply_now equal false or sel_move(&ch1, &ch2) > 0) 
  
      if (!variant or (variant && chess_variant!=gridchess) or 
           (variant && grid[ch1]!=grid[ch2]) 
         ) 
        
        {
         {
                            
          move_fr[ply][move_point]=ch1;
          move_to[ply][move_point++]=ch2;

         }
        }
   }        

g_m2_80:
   if (*sq_idx2 != sq_empty) goto g_m2_10;
   if (sc1 equal more_steps) goto g_m2_20;
   goto g_m2_10;

g_m2_90:
   ;
g_m2_exit:
   ;
}


void pawnmove_into_array( char *ch1,  char *ch2,  char prom) 
{
     
   //  int selmove;
    
     if (checking_direction1 equal 0 or sq_avoid_check[*ch2] equal true or *ch2 equal p[ply].e_p) 
  {


    if (variant && chess_variant!=gridchess && grid[*ch1]!=grid[*ch2] || 
         chess_variant == shatranj ||  chess_variant == knightmate ||
         chess_variant == nightrider || chess_variant==fischerandom || chess_variant==nocastle ||
         chess_variant==wildcastle || !variant) 
	 {

   //if (*ch1==h7 and *ch2==g8)
		//{printf(" pawn h7 til g8???");
		//shooooop();  }      
      
      if ((wh_bl equal white and *ch1<a7) or (wh_bl equal black and *ch1>h2)) {
                 
//                 if (sel_ply_now equal false or sel_move(ch1, ch2) > 0) {
                                 move_fr[ply][move_point]=*ch1;
                                 move_to[ply][move_point++]=*ch2;
//            }
            
       
        }else
		 {
        move_fr[ply][move_point]=*ch1;
        move_to[ply][move_point++]=prom; /* promotion to Q, R, B, N */
        
        if (chess_variant != shatranj) {
        if  (tv_pat>0 or ((intern equal white and best_score[0]<draw_score) or
                          (intern equal black and best_score[0]>draw_score))) {
                                  
                                  move_fr[ply][move_point]=*ch1;
                                  move_to[ply][move_point++]=prom+1;
                                  move_fr[ply][move_point]=*ch1;
                                  move_to[ply][move_point++]=prom+2;
                                  }
         move_fr[ply][move_point]=*ch1;
         move_to[ply][move_point++]=prom+3; // promotion to knight
        }
         }
     }
  }
}  
  

void generate_pawn_moves( char ch1)
{   char ch2;  

   if (variant && chess_variant equal pawnfreeze and pawncovered(ch1) equal true)
       goto gpm_exit;
       
   if (gen_moves_mode equal move_and_attack and only_kingmoves_from==0)
    {if (wh_bl equal white)
	 {
     ch2 = ch1 + 10;
      
      if (sq[ch2] equal sq_empty) {
         pawnmove_into_array(&ch1, &ch2, prom_q_10);
        
         if (chess_variant !=shatranj) {
        
         if (ch1<=h2)  
			 {   
             ch2 = ch1 + 20;
             if (sq[ch2] equal sq_empty) 
                pawnmove_into_array(&ch1, &ch2, 0); 
             
             }
           }
        }
     }
	 else
	 {
     ch2 = ch1 - 10;
      
      if (sq[ch2] equal sq_empty) {
         pawnmove_into_array(&ch1, &ch2, prom_q_10);
        
         if (chess_variant !=shatranj) {
        
         if (ch1>=a7) 
			 {   
             ch2 = ch1 - 20;
             if (sq[ch2] equal sq_empty) 
                pawnmove_into_array(&ch1, &ch2, 0); 
             
             }
           }
        }
     }
    }
   if (wh_bl equal white)
      {ch2 = ch1 + 9;
       attack_w_min[ch2]=w_p;  w_attack_quiet(ch2);     
       if (gen_moves_mode equal only_attack and ch2 equal sqbk)
		 {if (checking_direction1!=0)
             checking_direction2=9;
		 else
           {sq_checking_man=ch1;
            checking_direction1=9;
            sq_checked_king=ch2;
           }} 
      }
   else {ch2 = ch1 - 9;
         attack_b_min[ch2]=b_p;  b_attack_quiet(ch2);     
         if (gen_moves_mode equal only_attack and ch2 equal sqwk)
		  {if (checking_direction1!=0)
             checking_direction2=-9;
		  else
           {sq_checking_man=ch1;
            checking_direction1=-9;
            sq_checked_king=ch2;
           }}
         }
   if (gen_moves_mode equal move_and_attack and only_kingmoves_from==0) 
     {if ((wh_bl equal white and sq[ch2]<=b_p) or
          (wh_bl equal black and sq[ch2]>=w_p) or
          (ch2 equal p[ply].e_p                ))
          pawnmove_into_array(&ch1, &ch2, prom_q_9);
     }
   if (wh_bl equal white)
      {ch2 = ch1 + 11;
       attack_w_min[ch2]=w_p;   w_attack_quiet(ch2);    
       if (gen_moves_mode equal only_attack and ch2 equal sqbk)
		 {if (checking_direction1!=0)
             checking_direction2=11;
		 else
           {sq_checking_man=ch1;
            checking_direction1=11;
            sq_checked_king=ch2;
           }}
      }
   else {ch2 = ch1 - 11;
         attack_b_min[ch2]=b_p;  b_attack_quiet(ch2);
         if (gen_moves_mode equal only_attack and ch2 equal sqwk)
		  {if (checking_direction1!=0)
             checking_direction2=-11;
		   else
           {sq_checking_man=ch1;
            checking_direction1=-11;
            sq_checked_king=ch2;
           }}
         }
   if (gen_moves_mode equal move_and_attack and only_kingmoves_from==0)
     {if ((wh_bl equal white and sq[ch2]<=b_p) or
          (wh_bl equal black and sq[ch2]>=w_p) or
          (ch2 equal p[ply].e_p                ))
          pawnmove_into_array(&ch1, &ch2, prom_q_11);
     }
gpm_exit:
	 ;
}


void generate_moves()
  { char x;

  if (dotest==1)
	{
   for (x=a1; x<=h8; ++x)
      {if (tv_nodes>0 and (attack_w_min[x]<w_p or attack_w_min[x]>w_k+1))
		{printf(" attack min forkert1 "); shop();}		
	  }
 
      //if (ply<3 and sq[e1]!=w_k)
		//{printf(" e1 uden konge "); shop();}		
      if (sq[sqwk]!=w_k)
		{printf(" %d uden hvid konge ", sqwk); shop();}	
      if (sq[sqbk]!=b_k)
		{printf(" %d uden sort konge ", sqbk); shop();}
//     if (attack_b_min[e2]==-1)
//		{printf(" genmoves attack bmin e2=-1 "); shop();}	
  	}




   if (wh_bl equal white) memcpy(attack_w_min+a1, attack_w_nul+a1, h8-a1+2);
   else                   memcpy(attack_b_min+a1, attack_b_nul+a1, h8-a1+2);

  if (dotest==2 and wh_bl equal white and attack_w_min[b5]==w_b) 
		{printf(" after attack-nul "); shop();}


   move_point=0;


   if (checking_direction2 != 0 and gen_moves_mode equal move_and_attack ||
   variant && checking_direction2 != 0 and gen_moves_mode equal move_and_attack
    and chess_variant != stationary) {

        if (wh_bl equal white) only_kingmoves_from=sqwk; else only_kingmoves_from=sqbk;     

      //if (wh_bl equal white) {
                
      //sq_idx=&sq[sqwk]; 
      //generate_moves_2(king, sqwk);
      //}
    //// only kingmoves when in doublecheck
       //else                 {sq_idx=&sq[sqbk]; generate_moves_2(king, sqbk);}
       //goto g_m_exit;
                                     }
   else only_kingmoves_from=0;  


   if (wh_bl equal white)
         {for (x=0; piliwp[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[piliwp[x]]; generate_pawn_moves(piliwp[x]);}
          for (x=0; piliwr[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[piliwr[x]]; generate_moves_2(rook , piliwr[x]);}

  if (dotest==2 and sq[b5]==w_b and attack_w_min[b5]==w_b) 
		{printf(" before gen B-moves "); shop();}

          
          for (x=0; piliwb[x]!=0 and make2_move_status!=pseudo_move; ++x)
			  {sq_idx=&sq[piliwb[x]]; generate_moves_2(bishop, piliwb[x]);} 


  if (dotest==2 and sq[b5]==w_b and attack_w_min[b5]==w_b) 
		{printf(" after gen B-moves "); shop();} 
          
          for (x=0; piliwn[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[piliwn[x]]; generate_moves_2(knight, piliwn[x]);}      
        
          if ( (!variant and make2_move_status!=pseudo_move) or
               (variant and chess_variant!=stationary and make2_move_status!=pseudo_move) 
			 )
               {               
               sq_idx=&sq[sqwk]; 
               generate_moves_2(king , sqwk);
               }  

          for (x=0; piliwq[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[piliwq[x]]; generate_moves_2(queen, piliwq[x]);

               if ( variant && (chess_variant==q_is_rn or variant && chess_variant==q_is_bn))
                {sq_idx=&sq[piliwq[x]]; generate_moves_2(knight, piliwq[x]);}
              }
         }
   else
         {for (x=0; pilibp[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[pilibp[x]]; generate_pawn_moves(pilibp[x]);}
          for (x=0; pilibr[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[pilibr[x]]; generate_moves_2(rook , pilibr[x]);}
         
          for (x=0; pilibb[x]!=0 and make2_move_status!=pseudo_move; ++x)
			  {sq_idx=&sq[pilibb[x]]; generate_moves_2(bishop, pilibb[x]);               
              } 
          
          for (x=0; pilibn[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[pilibn[x]]; generate_moves_2(knight, pilibn[x]);}
        
          if ( (!variant and make2_move_status!=pseudo_move) or			
			    (variant and chess_variant!=stationary and make2_move_status!=pseudo_move) 
             ) 
			   {                                               
               sq_idx=&sq[sqbk]; 
               generate_moves_2(king , sqbk);
               }

          for (x=0; pilibq[x]!=0 and make2_move_status!=pseudo_move; ++x)
              {sq_idx=&sq[pilibq[x]]; generate_moves_2(queen, pilibq[x]);

               if (variant && (chess_variant==q_is_rn or variant && chess_variant==q_is_bn))
                {sq_idx=&sq[pilibq[x]]; generate_moves_2(knight, pilibq[x]);}

              }
         }

   if (only_kingmoves_from!=0 or gen_moves_mode!=move_and_attack) 
		goto g_m_exit; 

  
   if (   wh_bl equal white)        
     {
           
      
    if (chess_variant == wildcastle && sqwk == d1) {
          
          if (p[ply].w_o_o     equal allowed
          and sq[e1]           equal sq_empty
          and sq[f1]           equal sq_empty
          and sq[g1]           equal sq_empty
// attack not made          and attack_b_min[d1] equal b_k - 1
// attack not made          and attack_b_min[e1] equal b_k - 1
// attack not made          and attack_b_min[f1] equal b_k - 1
// attack not made          and attack_b_min[g1] equal b_k - 1
				)
         {move_fr[ply][move_point]  =d1;
          move_to[ply][move_point++]=g1;
          }
         }else{
          
          //normal castling     
          if (p[ply].w_o_o     equal allowed
          and sq[f1]           equal sq_empty
          and sq[g1]           equal sq_empty
// attack not made          and attack_b_min[e1] equal b_k - 1
// attack not made          and attack_b_min[f1] equal b_k - 1
// attack not made          and attack_b_min[g1] equal b_k - 1
				)
         {move_fr[ply][move_point]  =e1;
          move_to[ply][move_point++]=g1;
         }     
         }      
               
               
               
               
         if (chess_variant == wildcastle && sqwk == d1) {
                         
       if ( p[ply].w_o_o_o   equal allowed
          and sq[c1]           equal sq_empty
          and sq[b1]           equal sq_empty
// attack not made          and attack_b_min[d1] equal b_k - 1
// attack not made          and attack_b_min[c1] equal b_k - 1
				)
         {move_fr[ply][move_point]  =d1;
          move_to[ply][move_point++]=c1;
          }
          }else{      
         
         // normal castling
      if ( p[ply].w_o_o_o   equal allowed
          
          and sq[d1]           equal sq_empty
          and sq[c1]           equal sq_empty
          and sq[b1]           equal sq_empty
// attack not made          and attack_b_min[e1] equal b_k - 1
// attack not made          and attack_b_min[d1] equal b_k - 1
// attack not made          and attack_b_min[c1] equal b_k - 1
				)
         {move_fr[ply][move_point]  =e1;
          move_to[ply][move_point++]=c1;
         }
}
 
 
     }
   else
     {
         
         
         if (chess_variant == wildcastle && sqbk == d8) {
                           
         if (p[ply].b_o_o equal allowed
          and sq[e8]           equal sq_empty
          and sq[f8]           equal sq_empty
          and sq[g8]           equal sq_empty
// attack not made          and attack_w_min[d8] equal w_k + 1
// attack not made          and attack_w_min[f8] equal w_k + 1
// attack not made          and attack_w_min[g8] equal w_k + 1
				)
         {move_fr[ply][move_point]  =d8;
          move_to[ply][move_point++]=g8;
         }
         }else{
 
          // normal castling
         if (p[ply].b_o_o equal allowed
          and sq[f8]           equal sq_empty
          and sq[g8]           equal sq_empty
// attack not made          and attack_w_min[e8] equal w_k + 1
// attack not made          and attack_w_min[f8] equal w_k + 1
// attack not made          and attack_w_min[g8] equal w_k + 1
				)
         {move_fr[ply][move_point]  =e8;
          move_to[ply][move_point++]=g8;
         }
         }


         
         
          if (chess_variant == wildcastle && sqbk == d8) {
                           
          if (p[ply].b_o_o_o  equal allowed
          and sq[c8]           equal sq_empty
          and sq[b8]           equal sq_empty
// attack not made          and attack_w_min[d8] equal w_k + 1
// attack not made          and attack_w_min[c8] equal w_k + 1
				)
         {
          
          move_fr[ply][move_point]  =d8;               
          move_to[ply][move_point++]=c8;
          }
         }else{
            
          // normal castling
          if (p[ply].b_o_o_o  equal allowed
          and sq[d8]           equal sq_empty
          and sq[c8]           equal sq_empty
          and sq[b8]           equal sq_empty
// attack not made          and attack_w_min[e8] equal w_k + 1
// attack not made          and attack_w_min[d8] equal w_k + 1
// attack not made          and attack_w_min[c8] equal w_k + 1
				)
         {
          
          move_fr[ply][move_point]  =e8;               
          move_to[ply][move_point++]=c8;
         }}
         
       
    
}  
    
    
    
    
g_m_exit:

  if (dotest==1)
	{
//     if (attack_b_min[e2]==-1)
//		{printf(" attack bmin e2=-1 "); shop();}	
   for (x=a1; x<=h8; ++x)
      {if (tv_nodes>0 and (attack_w_min[x]<w_p or attack_w_min[x]>w_k+1))
		{printf(" attack min forkert2 "); shop();}		
		}
	}


;
  }
  

void clear_board()
  { char w1_char, w2_char, w3_char;
   for (w1_char=0; w1_char<120; w1_char++)
     {
         sq[w1_char]=sq_illegal;
         sq120_to_koordinat(&w1_char, &w2_char, &w3_char);
         if (w2_char>=1 and w2_char<=8 and w3_char>=1 and w3_char<=8)
             sq[w1_char]=sq_empty;
     }
  }

void turn_sqavoid( char truefalse)
  {int x;
   if (checking_direction1 != 0)
      {for (x=sq_checking_man; x != sq_checked_king; x+=checking_direction1)
         {if (x<a1 or x>h8)
		   {printf(" x<a1 or x>h8 x=%d sqking=%d dir1=%d", x, sq_checked_king, checking_direction1); 
				shop();}

          sq_avoid_check[x]=truefalse;
		
		 }

//	   if (truefalse==false)checking_direction1=0; // any use?! 
      }
  }




void make_move_array_basis()
  {   make2_move_status = normal_move; make_move_status = normal_move;
  
   gen_moves_mode=move_and_attack;
   generate_moves();

   turn_sqavoid(false);

   mobilitet[ply]=move_point; realmoves[ply]=move_point;

   if (make2_move_status equal pseudo_move) realmoves[ply]=123; // avoid mate/stalemate is set



   move_fr[ply][ move_point]=stop;
   move_pointer[ply]=0;
 }


void make_move_array_extra()
  {   int w; // , sdbonus;
 


//if (move_point<3 and ply>=first_sel_ply) sel_delay[ply]+=(4-move_point);

//     if ((ply>first_sel_ply+11) and is_this_a_sel_ply[ply]==1) sel_delay[ply] +=7;   // 10
//else if ((ply>first_sel_ply+7)  and is_this_a_sel_ply[ply]==1) sel_delay[ply] +=4;    // 6
 

// seldelay part 1
    //if (ply<10) sdbonus=11-ply;
	//else sdbonus=0;
 
   //{     if (move_point>8);
    //else if (move_point> 4) sel_delay[ply] +=sdbonus+3;
    //else if (move_point> 2) sel_delay[ply] +=sdbonus+6;   
    //else if (move_point==2) sel_delay[ply] +=sdbonus+10;
    //else                    sel_delay[ply] +=sdbonus+18;
   //}




// seldelay part 2
//if (move_point<2 and ply>=first_sel_ply) sel_delay[ply]+=(2-move_point);


// seldelay part 3 - fade out in the check-search
	w=(ply-(first_sel_ply+ant_sel_ply)); if (w>0) sel_delay[ply]-=4*w;  // checksearch 

//	if (discztrace>0 and ply<=discztrace)
//	    fprintf(fp," sd-mv=%d ",sel_delay[ply]);

sd3b:
// sel 3b
   if (ply>=first_sel_ply and sel_delay[ply]>=(qdynamic)          //          and magic==789
// 3.06 if (ply>=first_sel_ply and sel_delay[ply]>=(qdynamic+30+(2*iteration))          // and magic==789

		and king_in_check[ply] equal false      // remove this line --------- beep
		and nullmoveinthisline[ply] equal false)   // search 1 sel ply deeper
	{sel_delay[ply]-=(qdynamic); 
// 3.06 	{sel_delay[ply]-=(qdynamic+30+(2*iteration));
	 if (last_ply<max_ply) {++last_ply; gem_last_ply[ply]=last_ply; ++tv_delay2;
		                    if (discztrace>0 and ply<=discztrace) fprintf(fp," lastply=%d", last_ply);}
     goto sd3b;   
	}



   if (ply<last_ply)
     {if (is_this_a_sel_ply[ply]==0 and hash.hash_score_final>10 // disabled by 110 - should be 10  
			and 
                ( (wh_bl equal black and hash.hash_score>100+best_score[0]) or
                  (wh_bl equal white and hash.hash_score+100<best_score[0])
				)  // no effect - use score_previous_iteration 
         )	
			{hash.hash_fr=0;	
             if (discztrace>0 and ply<=discztrace) fprintf(fp," skip-hash-move");    // hmmmm 
            }
      if (make2_move_status != pseudo_move) 	
	      {if ( wh_bl equal black) b_prevalue_moves(); else w_prevalue_moves();
	      }
	 }
  }

void make_only_attack()
  {/* trkgeneratoren kres igennem, men kun attack-arrayet dannes */
//    char x;
   checking_direction1=0; checking_direction2=0;
   gen_moves_mode=only_attack;
   generate_moves();
 //m_checking_direction1  [ply]=checking_direction1; 
 //m_checking_direction2  [ply]=checking_direction2; 
 //m_sq_checked_king      [ply]=sq_checked_king; 
 //m_sq_checking_man      [ply]=sq_checking_man;

  }


void get_solution( char w3_char)
 
 /*er det en teststilling læses løsningen (som f.eks. er Qe8xNh5+!).
   Felterne fra og til (e8 og h5) findes ved at finde cifrene (8 og 5).
   Trækket omformes til internt format (solution_fr=95 og to=68).
   Forvandling kan ikke håndteres endnu og er sikkert ikke nødvendig.
*/

  { char file_x, row_x;
   solution_fr=false; solution_to=false;
   for (solution_mark='!'; w3_char<81; ++w3_char){
       
       if (xxx[w3_char] equal '?') {
                        solution_mark='?';
                        }
       
       else {
            if (xxx[w3_char] != ' ')
               {if (xxx[w3_char] >='1' and xxx[w3_char] <='8')
                  {file_x = file_x - 'a' + 1;
                   row_x = xxx[w3_char] - '1' + 1;
                   if (solution_fr equal false)
                         solution_fr = (10 + (10 * row_x)) + file_x;
                   else  solution_to = (10 + (10 * row_x)) + file_x;
                  }
                else file_x = xxx[w3_char];
               }
            }
       if ((xxx[w3_char] equal '\n') or
           (xxx[w3_char] equal '\0') or
           (xxx[w3_char] equal ' ' and solution_to != false))
          w3_char=99;
      }
  }


void remove_move(int x)
{   

   r:

    move_to   [0][x]=move_to   [0][x+1];
    move_fr   [0][x]=move_fr   [0][x+1];
    move_value[0][x]=move_value[0][x+1];
    if (move_fr[0][x] != stop) {++x; goto r;}
}



void set_pb_guessmove_last()
{   int x, y;  char wchar;
    x=find_move_index(&pb_move_fr, &pb_move_to);        happens[7]='Z';    // hmmmmmmmmmm
    y=mobilitet[0]-1;
    wchar=move_fr[0][y]; move_fr[0][y]=move_fr[0][x]; move_fr[0][x]=wchar;
    wchar=move_to[0][y]; move_to[0][y]=move_to[0][x]; move_to[0][x]=wchar;
}

void gen_moves_ply_zero()
{   char gemply=ply;  // slettes?     ingen effekt - stadig slag
   ply=0;

   move_pointer[0]=0;
   change_black_white();
   make_only_attack(); turn_sqavoid(true); 
   change_black_white();
   if (sel_ply_now equal true) {happens[16]='F'; sel_ply_now=false;}
   make_move_array_basis(); make_move_array_extra();
   { int gi = 0, gj = 0;
     while (move_fr[0][gi] != stop) {
         if (abs(move_value[0][gi]) != b_discard_move) {
             if (gi != gj) {
                 move_fr[0][gj] = move_fr[0][gi];
                 move_to[0][gj] = move_to[0][gi];
                 move_value[0][gj] = move_value[0][gi];
             }
             ++gj;
         }
         ++gi;
     }
     move_fr[0][gj] = stop;
     mobilitet[0] = gj;
     realmoves[0] = gj;
   }
   if ( (wh_bl equal white and attack_b_min[sqwk]>=b_k) or
        (wh_bl equal black and attack_w_min[sqbk]<=w_k)
      )
        king_in_check[0]=true;
   else king_in_check[0]=false;
   sel_delay[0]=0; LMR[0]=0; sel_vurd_done[0]=0; is_this_a_sel_ply[0]=0;
   ply=gemply;              // slettes?     ved ply 0 i mate-search.....
   if (pb_on equal true/* and iteration>0*/) set_pb_guessmove_last();
}

void initialize_best_score()
{int x;
 
   most_recent_best_score=best_score[0];
   for (x=0;x<=max_ply; x++)
 
    {if ((wh_bl equal white and x % 2 equal 0)   or
        (wh_bl equal black and x % 2 equal 1))
     {start_best_score[x]=(int_min + x);
      //mate_score[x]=(int_min + x);
		}
    else
     {start_best_score[x]=(int_max - x);
      //mate_score[x]=(int_max - x);
		}

//    if (iteration equal 0 and x % 2 equal 0)
//       start_best_score[x] = w_materiel[0]-b_materiel[0]+wh_bl*30;
//    if (matesearch_score equal no_good_found)
         best_score[0]=start_best_score[0];
//    else {best_score[0]=matesearch_score;}
   }
   mms[0]=start_best_score[0]; // fortegn ok....?  hmmmmmm
}

void tjek_attack()
{   int x;

   for (x=a1; x<=h8; ++x)
      { 
    if (attack_w_nul[x]!=w_k+1)      {
            printf(" nr=%d attack_w_nul[x]!=w_k+1 x=%d attack=%d ", attacknr, x, attack_w_nul[x]); shop(); }
    if (attack_b_nul[x]!=b_k-1)      {
            printf(" nr=%d attack_b_nul[x]!=b_k-1 x=%d attack=%d ", attacknr, x, attack_b_nul[x]); shop(); }			
    if (attack_w_min[x]!=attack_w_gem[x])      {
            printf(" nr=%d attack_w_min[x](%d)!=gem(%d) x=%d ", attacknr, attack_w_min[x], attack_w_gem[x], x); shop(); }			
    if (attack_b_min[x]!=attack_b_gem[x])      {
            printf(" nr=%d attack_b_min[x](%d)!=gem(%d) x=%d ", attacknr, attack_b_min[x], attack_b_gem[x], x); shop(); }			
			 }
}

void nulstil()
{   char x;
   p[0].pawnchange=false;
   make2_move_status = normal_move; make_move_status = normal_move;
   for (x=a1; x<=h8; sq_avoid_check[x++]=false);
   for (x=a1; x<=h8; ++x)
      {attack_w_nul[x]=w_k+1; attack_b_nul[x]=b_k-1;}
   ply=0; ply_1=-1; mate_ply=-1;
//    if (tv_nodes>0)      {
//            printf(" nulstil calc hashkey "); shop(); } 
   if (wh_bl==white) wh_bl=black; else wh_bl=white;   
   calculate_hashkey();
      if (wh_bl==white) wh_bl=black; else wh_bl=white; 
   p[0].hash_idx=uli_idx; p[0].hash_id=uli_id;
}

void roll_entries()
 {   int x=0;
  for (; x<game_pointer; ++x)
     {game_id[x]=game_id[x+1]; game_idx[x]=game_idx[x+1]; game_idx2[x]=game_idx2[x+1];}
 }

void store_hash_for_3xrepeat()
 {
  if (game_pointer<GAME_MAXINDEX) ++game_pointer;
  else                            roll_entries();
  game_id[game_pointer]=p[0].hash_id; game_idx[game_pointer]=p[0].hash_idx;
  game_idx2[game_pointer]=p[0].hash_idx2;
 }

void make_array_ply_zero()
// reads an epd-position...........................................................
  { char w1_char, w2_char, w3_char;
   if (discztrace>0) fprintf(fp,"%s ",xxx);
   strlcpy(gem_xxx,xxx,BUFFERSIZE);
   clear_board();                                             
   zero_to_pili(piliwp, w_p); zero_to_pili(pilibp, b_p);
   zero_to_pili(piliwn, w_n); zero_to_pili(pilibn, b_n);
   zero_to_pili(piliwb, w_b); zero_to_pili(pilibb, b_b);
   zero_to_pili(piliwr, w_r); zero_to_pili(pilibr, b_r);
   zero_to_pili(piliwq, w_q); zero_to_pili(pilibq, b_q);
 
  
// Reset for each game:
    is_castle_allowed(); // 22 july 2012 - turns on 4 x allowed 
//   p[0].w_o_o=allowed; p[0].w_o_o_o=allowed;   // turned on 2 juni 2012 and off again...
//   p[0].b_o_o=allowed; p[0].b_o_o_o=allowed;
   
   nullmoveinthisline[0]=false;           
   p[0].e_p=not_allowed; p[0].draw50=0; p[0].swnullhash=0;
   w3_char=0;sqwk=0;sqbk=0; mpc=0; score_previous_move=0;
   for (w1_char=a8; w1_char>=a1; w1_char=w1_char - 10)
     {w2_char=w1_char;
      if (xxx[w3_char] equal '/') w3_char++;
      do
       {
              if (xxx[w3_char] equal 'k' or xxx[w3_char] equal 'u')
            {sq[w2_char]=b_k; ++w3_char; sqbk=w2_char; ++w2_char;}
         else if (xxx[w3_char] equal 'K' or xxx[w3_char] equal 'U')
            {sq[w2_char]=w_k; ++w3_char; sqwk=w2_char; ++w2_char;}
         else if (xxx[w3_char] equal 'q' or xxx[w3_char] equal 'f')
            {sq[w2_char]=b_q; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'Q' or xxx[w3_char] equal 'F')
            {sq[w2_char]=w_q; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'r')
            {sq[w2_char]=b_r; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'R')
            {sq[w2_char]=w_r; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 's')
            {sq[w2_char]=b_r; ++w3_char;                    
             if (w2_char equal a8) p[0].b_o_o_o=not_allowed; //frc-jn - ok?!? - hmmmmmmm.....
             else
             if (w2_char equal h8) p[0].b_o_o=not_allowed;
           
             ++w2_char;
            }
         else if (xxx[w3_char] equal 'S')
            {sq[w2_char]=w_r; ++w3_char;                    
             if (w2_char equal a1) p[0].w_o_o_o=not_allowed;
             else
             if (w2_char equal h1) p[0].w_o_o  =not_allowed;
              
             ++w2_char;
            }
         else if (xxx[w3_char] equal 'n' or xxx[w3_char] equal 'h' or
                  xxx[w3_char] equal 'm')
            {sq[w2_char]=b_n; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'N' or xxx[w3_char] equal 'H' or
                  xxx[w3_char] equal 'M')
            {sq[w2_char]=w_n; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'b' or xxx[w3_char] equal 'e' or xxx[w3_char] equal 'a')
            {sq[w2_char]=b_b; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'B' or xxx[w3_char] equal 'E' or xxx[w3_char] equal 'A')
            {sq[w2_char]=w_b; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'p')
            {sq[w2_char]=b_p; ++w3_char; ++w2_char;}
         else if (xxx[w3_char] equal 'P')
            {sq[w2_char]=w_p; ++w3_char; ++w2_char;}
         else if (xxx[w3_char]>='1' and xxx[w3_char]<='8')
            {
             --xxx[w3_char]; ++w2_char;}
         else if (xxx[w3_char] equal '0'
                  or xxx[w3_char] equal '/' or xxx[w3_char] equal ' '
                  
       
                  )
            {
            ++w3_char;}
  
       }
         while (xxx[w3_char] != '/' and xxx[w3_char] != ' '
                and w3_char<81);        
     }

 /* mangler: check at der er en hvid og sort konge */

     if (xxx[++w3_char] equal 'w')
        wh_bl = white;
     else
        wh_bl = black;
        
     if (xxx[w3_char]!='w' and xxx[w3_char]!='b')      {
            printf(" wh-bl wrong "); shop(); }    
     
//	 ++w3_char;   
//	 if (xxx[w3_char]!='w' and xxx[w3_char]!='b')      { printf(" wh-bl 2 wrong "); shop(); }  		
			        
     intern=wh_bl;
   // FRC
   if (chess_variant !=fischerandom) {
   if (sq[a8] != b_r or sq[e8] != b_k)
      p[0].b_o_o_o = not_allowed;
   if (sq[h8] != b_r or sq[e8] != b_k)
      p[0].b_o_o   = not_allowed;
   if (sq[a1] != w_r or sq[e1] != w_k)
      p[0].w_o_o_o = not_allowed;
   if (sq[h1] != w_r or sq[e1] != w_k)
      p[0].w_o_o   = not_allowed;
   }

   w_materiel[0]=0; b_materiel[0]=0;
   for (w1_char=a1; w1_char<=h8; ++w1_char)
       {sq120_to_koordinat(&w1_char, &tablin[w1_char], &tabrow[w1_char]);
        if (sq[w1_char]<=b_p) b_materiel[0] += men_value[sq[w1_char] * -1];
        if (sq[w1_char]>=w_p) w_materiel[0] += men_value[sq[w1_char]     ];
        {     if (sq[w1_char] equal w_k) sqwk=w1_char;
         else if (sq[w1_char] equal b_k) sqbk=w1_char;
         else if (sq[w1_char]>=w_p or sq[w1_char]<=b_p)
                 add_pili(&w1_char, &sq[w1_char]);
        }
       }

   if (!xboard) get_solution(w3_char);

   nulstil();  game_pointer=-1; store_hash_for_3xrepeat();
   pb_move_ready=false; startmovetime=henttid();
  }

void print_pc_speed()
{   printf("\nPC-timetest:%5.2f ", pctid);            // should be 1
    printf("\nPC-speedfactor: %d ", speedfactor);     // should be 500
    if (pctid <= 0) // happens sometimes, but no pc is that fast...
          {speedfactor=500; printf("\n\n\n\nPC-timetest failed - leave Dabbaba and restart.\n");
    }
}

void pc_speed()
{  long int x;
   if (speedfactor>0) return;
   printf("running PC-speedtest...");
   pctid=henttid();
   for(x=0;x<112000;++x) {make_array_ply_zero();};  
   pctid=(henttid()-pctid)/100; if (pctid < 0.1) pctid=0.1;
   speedfactor=((500/pctid)); if (speedfactor > 5000) speedfactor = 5000;   
   print_pc_speed();
}

void p99_seconds_used()
{

   sprintf(p99,"\ntime: white:%6.2f black:%6.2f %s",
          wtid, btid, happens);
          
          if (ponder_on) {
          ponder_move();
          }  
          
}

void show_seconds_used()
{  p99_seconds_used(); printf(p99);}

void init_hash()
{  uint64_t qqq;
   hash.hash_id=0; hash.hash_fr=0; hash.hash_to=0;  hash.hash_idx2=0;  //ok?
   hash.hash_depth=-99; hash.hash_score_final=0; tv_hash_used_elem=0;   //ok?
   hash.hash_mpc=0; hash.hash_ply=-99; hash.hash_score=0;                //ok?

//  	printf(" nulstil hash (init) "); shop(); 
///*
   for (qqq=0; qqq<=hash_maxindex; ++qqq)
    { 
     hash.hash_idx=qqq; if (swhash>0) write_hash(qqq);  //ok?
    }
}

void store_pb_pos()
{  memcpy(sq+h8+22, sq+a1, 78); }

void new_game()
{
   if (!analyze_on && !xboard) {
       printf("\n\nReady for a new game now...\n\n");
   }
   result_sent = 0; resigncounter = 0; draw_offer = false;
   init_hash();
   
    if (!use_setboard && !analyze_on
	   ) {
   
    // normal chess starting position
   strlcpy(xxx,"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR/w",BUFFERSIZE);
   
   if (shatranj_variant) {
   strlcpy(xxx,"rnbkqbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBKQBNR/w",BUFFERSIZE);
   }else
   if (knightmate_variant) {
   strlcpy(xxx,"rmbqubmr/pppppppp/8/8/8/8/PPPPPPPP/RMBQUBMR/w",BUFFERSIZE);
   }else
   if (nightrider_variant) {
   strlcpy(xxx,"rhbqkbhr/pppppppp/8/8/8/8/PPPPPPPP/RHBQKBHR/w",BUFFERSIZE);
}


//if (analyze_on) {                
      // normal chess starting position
//   strcpy(xxx,"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR/w");    
//}          


   make_array_ply_zero(); 
} 
 //  show_board();
   printf("\n");
   pc_speed(); rnd_seed=pctid*100;
//   startmateriel=w_materiel[0]+b_materiel[0]-two_kings;   // does not always use the starting position.....
   startmateriel=8120;
   
   if (save_games equal true){
         fprintf(pgn,"\n");
        
         if (evermoves_160 equal 160) {
         p99_seconds_used(); 
         fprintf(pgn,p99);
         }

       fprintf(pgn,"\n\n[Event \"x\"]\n");
      }
   wtid=0; btid=0; pb_move_fr=d2; pb_move_to=d4; pb_move_ready=true;
   store_pb_pos(); sq[d2+99]=sq_empty; sq[d4+99]=w_p;  // hmmmmmmmmmmmmmmmmmmm
   more_time_first_move=0; score_previous_move=0; 
}

void print_vurdering(int vu_rd)
{  if (vu_rd<(intmin100)) vu_rd=vu_rd * -1;
   if   (vu_rd < (intmax100)) printf(" score: %d",vu_rd);
       

   else printf(" mate in %d",(1 + ((int_max - vu_rd) / 2)));

}

void line_with_numbers()
{ 
     
      printf("\n12345678901234567890123456789012345678901234567890");
     }

void print_line() /* udskriver en variant */
  { char fedtmule, fr, to, *nora, to_9_10_11, promote_piece, prom;
   printf("\n ply=%d ", ply);
   if (filztrace equal false and info_out > 0) printf("\n");
   if (filztrace equal true) printf("%6.0f ",tv_nodes);
 
   for (fedtmule=0; fedtmule<ply; ++fedtmule)
      {fr=move_fr[fedtmule][ move_pointer[fedtmule]];
       to=move_to[fedtmule][ move_pointer[fedtmule]];
       if (full_line equal 1 or
           fr!=prt_fr[fedtmule] or
           to!=prt_to[fedtmule] or
           fedtmule equal ply_1)
        {nora=&move_fr_before[fedtmule];
         print_kqrbnp(*nora);
         print_a1_h8(&fr);
         
         if (!xboard) {
         if (move_to_before[fedtmule] equal sq_empty) 
         printf("-");         
         else                                         printf("x"); /* e.p. */
         }
         
         if (gem_sel_vurd[fedtmule] equal 30111) prom=' ';
         else                                    prom='s';
         if (to>h8)
           {unpack_promotion(&to, &to_9_10_11, &promote_piece);
            if (*nora>=w_p) to=fr + to_9_10_11;
            else            to=fr - to_9_10_11;
            prom=men_letter[promote_piece];
           }
         else
           {
            if (king_in_check[fedtmule+1] equal true)
               {if (prom equal ' ') prom='+';
                else                prom='$';
               }
           }
         print_a1_h8(&to);
         if (prom!=' ') printf("%c",prom);
//             if (p[fedtmule].w_o_o   equal not_allowed) printf(" (- 0-0)   "); else printf(" (+ 0-0)   ");
         printf("(%d/%d) ",1+move_pointer[fedtmule], mobilitet[fedtmule]);
         prt_fr[fedtmule]=fr;
         prt_to[fedtmule]=to;
//		 press_any_key_to_continue();   // to avoid beeps if garbage is printed...
        }
       else printf("        ");
      }
      
//             if (p[ply].w_o_o   equal not_allowed) printf(" (- 0-0 ply)   "); else printf(" (+ 0-0 ply)   ");      
      
   if (filztrace equal true) ++full_line;
   if (full_line equal 10) full_line=1;
   print_vurdering(best_score[ply]);

   if (run_test==true and magic!=13)
     {line_with_numbers();printf("\n%s",solution_xxx);}
  }

int sbauerbewertung(int feld, int reihe, int linie)
{
/*--------------------------------------------------------------------*/
/*- Bewertung eines schwarzen Bauern. Neben den Parameter muessen    -*/
/*- auch die Bauernkontrollen, Bauernlinien und Turmlinien richtig   -*/
/*- belegt sein.                                                     -*/
/*- Gibt die Bewertung aus der Sicht von Schwarz zurueck.            -*/
/*--------------------------------------------------------------------*/
   int wert=0,j,altereihe, w1;

   altereihe=reihe; 
   reihe = 9-reihe;  /* Reihe umdrehen. Hoehere Reihe ist */
                                     /* damit wie bei WEISS besser.       */

    pawnstatus[feld]='N'; // normal is default

	if (feld>h5 and sq[feld-10]!=sq_empty)
	{     if (sq[feld-10] <b_p) wert+=bblockedpawn[feld]*materiel_10_0*2/16;
     else if (sq[feld-10]==w_p) wert+=bblockedpawn[feld]*materiel_10_0*4/16;
	 else                       wert+=bblockedpawn[feld]*materiel_10_0*3/16;
	}


    if      (linie>5)
       {if (tablin[sqwk]>5 and tablin[sqbk]<4) wert -= (reihe-3)*16*materiel_10_0/10;} // ahead to attack
	else if (linie<4)
       {if (tablin[sqwk]<4 and tablin[sqbk]>5) wert -= (reihe-3)*16*materiel_10_0/10;}
 
//   if (materiel_10_0<8) wert -= reihe*2*(10-materiel_10_0)/10;  // move pawns ahead
   wert-=(sbauercentrum[feld]*materiel_10_0/3);  // move pawns ahead - best in the centre

// pawns on row 5 not properly covered may become weak
   if (reihe==5 and materiel_10_0>3 and (sq[feld+9]!=b_p or sq[feld+11]!=b_p)) 
        wert+=5*(materiel_10_0-3);

// is pawn covered/attacked
   if (attack_b_min[feld]>b_p)
	{wert+=(3+reihe);
	 if (attack_w_min[feld]<=w_k) wert+=(3+reihe);
	}
   else if (attack_w_min[feld]<=w_k) wert+=reihe;   
	//{wert+=(2);
	 //if (attack_w_min[feld]>=w_p) wert+=2;
	//} 

// pawn attacks pawn
   if (reihe>5 or (reihe==5 and attack_w_min[feld-10]!=w_p)) goto sb1; // passed pawn 
   if (attack_w_min[feld]==w_p)                                        // attacked by pawn
      {if (attack_b_min[feld]==b_p) w1=10; else w1=20;                 // covered by pawn?
	   if (sq[feld-9]==b_p or sq[feld-11]==b_p) wert+=(w1+reihe);      // pawn covers other pawns - yes
       else wert+=w1*reihe/5;                                          // no
      }

sb1:

   if((sbauern[linie-1]==0) and (sbauern[linie+1]==0)) {
      pawnstatus[feld]='I'; 
      wert += (20/sbauern[linie]);  /* Isolani */   // before 10
      if(sbauern[linie]>1) { /* Isolierter Doppelbauer. */
         wert += 3;  // before 12
      }
   }
   if(sbauern[linie]>1) { /* Doppelbauer */
      wert += (15/sbauern[linie]);  // 15---->5    29 sep.
   }
   /* Duo oder unterstuetzter Bauer bekommt Bonus */
   /* Z.B. e5,d5 ist Duo, d6 unterstuetzt e5 */
//                  attack_w_min[to]>=w_p




   /* Rueckstaendiger Bauer wird nicht von eigenen gestuetzt und  */
   /* kann nicht nach vorne, weil gegnerische Bauern Feld vor ihm */
   /* kontrollieren.                                              */


   if (attack_b_min[feld] != b_p
       and attack_b_min[feld-10] != b_p and attack_b_min[feld+10] != b_p  // wb2 wc4 bb3 bd6 is kind of 'R'
       and (feld<a7 or attack_b_min[feld-20] != b_p)
      )      
		 // evt check if the pawns are blocked...		
	{
      pawnstatus[feld]='R';    
	  wert += 10;
      if ((attack_w_min[feld-10] equal w_p)   or
          (attack_w_min[feld-20] equal w_p and attack_b_min[feld-20] != b_p)
         )
         {wert += 15;
          if (wbauern[linie]==0)
             {wert += 10; // *** rook part 1.sa ***
              //if (piliwr[1]>0 and tablin[piliwr[1]] equal linie)
                 //wert+=36;
              //if (piliwr[0]>0 and tablin[piliwr[0]] equal linie)
                 //wert+=36;
             }
         }
    
      //else if (wbauern[linie]==0) { // Halboffene Linie 
         //if (piliwr[1]>0 and tablin[piliwr[1]] equal linie)
             //wert+=12;    // *** rook part 1.sb ***
         //if (piliwr[0]>0 and tablin[piliwr[0]] equal linie)
             //wert+=12;


      //}
   }

      if(wbauern[linie]==0) { /* Halboffene Linie */
         /*
         ** Bauer ist Freibauer, wenn auf halboffenen Linie und die
         ** weiteren Felder auf seiner Linie nicht von gegnerischen
         ** Bauern kontrolliert werden.
         */
         for(j=feld;j>h2;j-=10) {
            if(attack_w_min[j] equal w_p) 
			{
				//if (reihe equal 6)  // not a passed pawn, but...
				   //{wert-=20;
					//if (attack_w_min[feld-10]>w_k) wert-=10;
				   //}
               goto fertig;
            }
         }
         /* Freibauer gefunden.  */
                 
			pawnstatus[feld]='F'; 
            wert -= first_pp_value; first_pp_value=first_pp_value / 3;
            wert -= (reihe*45*(10-materiel_10_0)/10); /* Je weiter vorne, desto besser */   // 30
            if (reihe equal 5) wert -= 80; 
            if (reihe >     5) 
			    {wert -= 120; 
                 if (reihe equal 6 and sq[feld-10] equal sq_empty and attack_w_min[feld-10]>w_k) 
				    {wert-=28; 
                     if (sq[feld-20] equal sq_empty and attack_w_min[feld-20]>w_k) 
				         wert-=28;
                    }
                 else if (reihe equal 7 and sq[feld-10] equal sq_empty and attack_w_min[feld-10]>w_k) 
				          wert-=90;
                 if (reihe equal 6 and attack_b_min[feld-10]>=b_k) 
				    {wert-=20; 
                        if (attack_b_min[feld-20]>=b_k) 
				         wert-=20;
                    }
                 else if (reihe equal 7 and attack_b_min[feld-10]>=b_k) 
				          wert-=50;
                }
            
            if (feld<a6 and (sq[feld-9]==b_b or sq[feld-11]==b_b)) 
               wert-=30;
    
            if((attack_b_min[feld]==b_p) or
               (attack_b_min[feld-10]==b_p)) { /* Unterstuetzter Freibauer */
               wert -= reihe*5*(10-materiel_10_0)/10;
            }
            if (materiel_10_0<6)  // kings near the passed pawn in the endgame
              {wert -=(reihe*(10-materiel_10_0)*abs(linie-tablin[sqwk])/10);
		       wert -=(reihe*(10-materiel_10_0)*abs(altereihe-2-tabrow[sqwk])/10); 
               wert +=(reihe*(10-materiel_10_0)*abs(linie-tablin[sqbk])/10);
		       wert +=(reihe*(10-materiel_10_0)*abs(altereihe-1-tabrow[sqbk])/10);
              } 

            /* Freibauer von weisser Figur blockiert. Figur wird auch */
            /* nicht von eigenen Bauern bedroht.                      */
            if((sq[feld-10]>=w_p) and (attack_b_min[feld-10]!=b_p)) 
               {wert+= reihe*20*(10-materiel_10_0)/10;               
               }
               
          fertig:
                 ;
//             return wert;                      
         
      }
return wert;  //     return true;
   }



int wbauerbewertung(int feld,int reihe, int linie)
{
   int wert=0,j, w1;

    pawnstatus[feld]='N'; // normal is default

	if (feld<a4 and sq[feld+10]!=sq_empty)
	{     if (sq[feld+10] >w_p) wert-=wblockedpawn[feld]*materiel_10_0*2/16;
     else if (sq[feld+10]==b_p) wert-=wblockedpawn[feld]*materiel_10_0*4/16;
	 else                       wert-=wblockedpawn[feld]*materiel_10_0*3/16;
	}

    if      (linie>5)
       {if (tablin[sqbk]>5 and tablin[sqwk]<4) wert += (reihe-3)*16*materiel_10_0/10;} // ahead to attack
	else if (linie<4)
       {if (tablin[sqbk]<4 and tablin[sqwk]>5) wert += (reihe-3)*16*materiel_10_0/10;}

//   if (materiel_10_0<8) wert += reihe*2*(10-materiel_10_0)/10;  // move pawns ahead
   wert+=(wbauercentrum[feld]*materiel_10_0/3);  // move pawns ahead - best in the centre

// pawns on row 5 not properly covered may become weak
   if (reihe==5 and materiel_10_0>3 and (sq[feld-9]!=w_p or sq[feld-11]!=w_p)) 
        wert-=5*(materiel_10_0-3);

        
//	goto slut;


//if (sq[c4]==w_q and attack_w_min[c3]==8)
//        {printf(" vurd-WQ-c4 and c3 not covered"); shop();}

	
 if (dotest==77 and show_hash_idx==uli_id_index)
           {
             printf(" >>> feld=%d attackwmin=%d reihe=%d <<< ", feld, attack_w_min[feld], reihe); 
		}
// is pawn covered/attacked
   if (attack_w_min[feld]>w_k)
	{wert-=(3+reihe);
	 if (attack_b_min[feld]>=b_k) wert-=(3+reihe); // error with this one...
//	 if (attack_b_min[feld]>=b_k) wert-=0;  //////////(3+reihe);	 
	} 
   else if (attack_b_min[feld]>=b_k) wert-=reihe;
// else if (attack_b_min[feld]>=b_k) wert-=0; ////////reihe;
	//{wert-=(2);
	 //if (attack_b_min[feld]<=b_p) wert-=2;
	//}


// pawn attacks pawn
   if (reihe>5 or (reihe==5 and attack_b_min[feld+10]!=b_p)) goto wb1; // passed pawn 
   if (attack_b_min[feld]==b_p)                                        // attacked by pawn
      {if (attack_w_min[feld]==w_p) w1=10; else w1=20;                 // covered by pawn?
	   if (sq[feld+9]==w_p or sq[feld+11]==w_p) wert-=(w1+reihe);      // pawn covers other pawns - yes
       else wert-=w1*reihe/5;                                          // no
      }

wb1:
   
   if((wbauern[linie-1]==0) and (wbauern[linie+1]==0)) {
      pawnstatus[feld]='I'; 
      wert -= (20/wbauern[linie]);  /* Isolani */
      if(wbauern[linie]>1) { /* Isolierter Doppelbauer. */
         wert -= 3;   // before 12
      }
   }
   if(wbauern[linie]>1) { /* Doppelbauer */
      wert -= (15/wbauern[linie]);     
   }
   /* Duo oder unterstuetzter Bauer bekommt Bonus */
   /* Z.B. e5,d5 ist Duo, d6 unterstuetzt e5 */
//                  attack_w_min[to]>=w_p


   /* Rueckstaendier Bauer  */
   /* Rueckstaendiger Bauer wird nicht von eigenen gestuetzt und  */
   /* kann nicht nach vorne, weil gegnerische Bauern Feld vor ihm */
   /* kontrollieren.                                              */

   if (attack_w_min[feld] != w_p
       and attack_w_min[feld+10] != w_p and attack_w_min[feld-10] != w_p
	   and (feld>h2 or attack_w_min[feld+20] != w_p)
      )      
		 // evt check if the pawns are blocked...	
	  {
      wert -= 10;
	  pawnstatus[feld]='R'; 
      if ((attack_b_min[feld+10] equal b_p)   or
          (feld+20<100 and attack_b_min[feld+20] equal b_p and attack_w_min[feld+20] != w_p)
         )
         {wert -= 15;
          if (sbauern[linie]==0)
             {wert -= 10; 
             }
         }
      }
      
      if(sbauern[linie]==0) { /* Halboffene Linie */
         /*
         ** Bauer ist Freibauer, wenn auf halboffenen Linie und die
         ** weiteren Felder auf seiner Linie nicht von gegnerischen
         ** Bauern kontrolliert werden.
         */
         for(j=feld;j<a7;j+=10) 
            {if(attack_b_min[j] equal b_p) 
		    	{
				 //if (reihe equal 6)  // not a passed pawn, but...
				   //{wert+=20;
					//if (attack_b_min[feld+10]<b_k) wert+=10;
				   //}
                 goto fertig;
                }
            }
         
         /* Freibauer gefunden.  */
            pawnstatus[feld]='F';          
            wert += first_pp_value; first_pp_value=first_pp_value / 3;
            wert += (reihe*45*(10-materiel_10_0)/10); /* Je weiter vorne, desto besser */   // 30
            if (reihe equal 5) wert += 80;   // 30->80   16/4 
            if (reihe >     5) 
			    {wert += 120;                // 56->120  16/4 
                 if (reihe equal 6 and sq[feld+10] equal sq_empty and attack_b_min[feld+10]<b_k) 
				    {wert+=28; 
                     if (sq[feld+20] equal sq_empty and attack_b_min[feld+20]<b_k) 
				         wert+=28;
                    }
                 else if (reihe equal 7 and sq[feld+10] equal sq_empty and attack_b_min[feld+10]<b_k) 
				          wert+=90;
                 if (reihe equal 6 and attack_w_min[feld+10]<=w_k) 
				    {wert+=20; 
                     if (attack_w_min[feld+20]<=w_k) 
				         wert+=20;
                    }
                 else if (reihe equal 7 and attack_w_min[feld+10]<=w_k) 
				          wert+=50;
                }
   
            if (feld>h3 and (sq[feld+9]==w_b or sq[feld+11]==w_b)) 
               wert+=30;

            if((attack_w_min[feld]==w_p) or
               (attack_w_min[feld+10]==w_p)) { /* Unterstuetzter Freibauer */
               wert += reihe*5*(10-materiel_10_0)/10;
            }

            if (materiel_10_0<6)  // kings near the passed pawn in the endgame
              {wert -=(reihe*(10-materiel_10_0)*abs(linie-tablin[sqwk])/10);
		       wert -=(reihe*(10-materiel_10_0)*abs(reihe+1-tabrow[sqwk])/10); 
               wert +=(reihe*(10-materiel_10_0)*abs(linie-tablin[sqbk])/10);
		       wert +=(reihe*(10-materiel_10_0)*abs(reihe+2-tabrow[sqbk])/10);
              }

            /* Freibauer von schwarzer Figur blockiert. Figur wird auch */
            /* nicht von eigenen Bauern bedroht.                      */
            if((sq[feld+10]<=b_p) and (attack_w_min[feld+10]!=w_p)) 
               {wert-= reihe*20*(10-materiel_10_0)/10;               
               }
         fertig:
                ;
//             return wert;
         
      }
 slut:     
 return wert;   // return true;
   }
   
   


void init_bewertung(void)
{
   int i, x;


   // Raender mit initialisieren. Damit braucht man bei Randlinien nicht
   // extra abfragen.

   for(i=0;i<=9;++i) {                  
      wbauern[i]=0; sbauern[i]=0;

   }

   for (x=0; piliwp[x]>0; ++x) ++wbauern[tablin[piliwp[x]]];
   for (x=0; pilibp[x]>0; ++x) ++sbauern[tablin[pilibp[x]]];
 
   return;
}

void vrook_value( char rsq)    // rook part 2011
{
	     char x, rlin, rrow, ropen, piecesmet, piecesmet2, r678, piecesbehind, piecesbehind2;
	     char x2, y, z, updown;
	    int rvbonus, lincentre, cntpieces; 
	    x=rsq; rlin=tablin[rsq]; lincentre=7-abs(4-rlin); rrow=tabrow[rsq]; ropen=0, 
		piecesmet=0; r678=0; updown=+10;   
	    piecesbehind=0;    // 0:nothing 1:R  5:Q  6:Q+R 7:R+Q  

        vrook-=vrookstart;
        if (materiel_10_0>3) vrook+=lincentre; 
        if (rrow equal 7)            
			{vrook+=(((55+pilibp[11])*(materiel_10_0+3))/20);
             if (tabrow[sqbk] equal 8) vrook+=10; 
			}
	    else if (rrow > 5) vrook+=(((35+pilibp[11])*(materiel_10_0+rrow-5))/20);   
						         
firstlookbehind: 
		x-=10;   
        if (sq[x]==sq_illegal) {ropen=5; goto rvforw;} 
        if (sq[x]==sq_empty) goto firstlookbehind;
        if (sq[x]==w_r) {++piecesbehind; goto firstlookbehind;}  
	    if (sq[x]==w_q) {piecesbehind=piecesbehind+5; goto firstlookbehind;}

rvforw:
        x=rsq; piecesbehind2=piecesbehind; piecesbehind=0; piecesmet=0;
rvforward: 
		x+=updown;
	    if (sq[x]==sq_illegal) {++ropen; goto rvgobackward;}
        if (x>h5 and sq[x]<w_p and piecesmet==0 and piecesbehind==0)
		       {  
		        if (x>h7 or x<a7)rvbonus=0; else rvbonus=10; 
                if ((attack_b_min[x]<b_k) or 
			        (attack_b_min[x]<b_r and (attack_w_min[x]<=w_k or piecesbehind2>0)) or 
				     (attack_b_min[x]==b_r and (attack_w_min[x]<w_r or piecesbehind2>0))
				   ) rvbonus+=8;
		        else {//if (attack_b_min[x]<b_p and (attack_w_min[x]<=w_k or piecesbehind2>0)) rvbonus+=4;
			          goto nobonus;
			         }
			    if (x>h6 and tabrow[sqbk] equal 8) rvbonus+=5;
				if (sq[x]!=sq_empty) rvbonus+=4;
		++r678;
                vrook+=((rvbonus+pilibp[11])*materiel_10_0)/(r678*10);
		       }
nobonus:
        if (sq[x]==sq_empty) goto rvforward; 
	    if (sq[x]==w_p) {goto rvwp;}  		
	    if (sq[x]==w_q) 
		   {if (piecesmet==0) piecesbehind=piecesbehind+5;
		    else ++piecesmet;
			goto rvforward;
           } 
	    if (sq[x]==w_r) 
		    {if (piecesmet==0) ++piecesbehind;
		     else ++piecesmet;
			 goto rvforward;
            }

        if (sq[x]>w_p) {++piecesmet; goto rvforward;}  // friendly K / B / N     
  	            
	    if (sq[x]==b_p) {goto rvbp;}

// enemy K / Q / R / B / N 
        if (sq[x]<b_r) vrook+=8;
			  
	    if (piecesmet==0 and piecesbehind==0)
           {if (sq[x]==b_n or sq[x]==b_b)
			   {if (attack_b_min[x]<b_p) vrook+=5;}
	       }

	    ++piecesmet; goto rvforward;          
		 
rvwp: // rook sees his own pawn 
	    if (piecesbehind>4) cntpieces=piecesbehind-4; else cntpieces=piecesbehind;
        cntpieces+=piecesmet;
 
        if (pawnstatus[x]=='F') goto rvbehindF;  
        if (pawnstatus[x]=='R') vrook+=3;
	    if (updown==+10) vrook+=(2 * abs(tabrow[x]-rrow)-6)-cntpieces;  // hmm..

        x2=x; y=0; z=0;  // is the rook behind a pawn that can be pushed forward...
rvwp2:
        x2+=10; ++z;
        if (sq[x2]!=sq_illegal and sq[x2]!=w_p and sq[x2]!=b_p)
	      {if (sq[x2]!=sq_empty) ++y;
		   if (attack_b_min[x2]==b_p)
		       {if (attack_w_min[x2]==w_p or sq[x2+9]!=b_p or sq[x2+11]!=b_p)
				   {vrook+=15-z-(4*y);
				    if (x2<a3 and z==2) ++vrook;
				    if (sq[x2+9]==b_p  and sq[x2-1]!=sq_empty) vrook+=2; 
                    if (sq[x2+11]==b_p and sq[x2+1]!=sq_empty) vrook+=2;
			       }
		       }           
            else goto rvwp2;
	      }

//		if (sq[x+10]==sq_empty)
//		   {if (x>h2 or sq[x+20]==sq_empty) vrook+=lincentre-cntpieces;}  // hmm... dækket/truet af bønder...
        goto rvgobackward;

rvbehindF:  // rook sees his own passed pawn
	    if (cntpieces==1) cntpieces=2; cntpieces+=1;
        vrook+=(20+(updown/2))+(tabrow[x]*5*(10-materiel_10_0)/(10*cntpieces));   // ok?
        goto rvgobackward;

rvbp: // attacks enemy pawn 
        if (piecesbehind>4) cntpieces=piecesbehind-4; else cntpieces=piecesbehind;
        cntpieces+=piecesmet;  
        if (pawnstatus[x]=='F') goto rvattacksF;
        if (pawnstatus[x]=='R' or pawnstatus[x]=='I') vrook+=3;
	    if (updown==+10) vrook+=3*(tabrow[x]-cntpieces);  // hmmm
	         if (attack_b_min[x]<b_k) vrook+=6-cntpieces;  // hmmm
		else if (attack_b_min[x]!=b_p) vrook+=3-cntpieces; // hmmm 
	// bonde udækket...
        goto rvgobackward;

rvattacksF:  // rook attack enemy passed pawn 
        if (cntpieces==1) cntpieces=2; cntpieces+=1; 
        vrook+=(20-(updown/2))+((9-tabrow[x])*5*(10-materiel_10_0)/(10*cntpieces));    // ok?   met and behind...
        goto rvgobackward;

rvgobackward:
        if (ropen==6) {piecesmet2=0; updown=-99; goto rvopenfile;}
        if (ropen==5) ropen=0;
	    if (ropen>1) {goto rvopenfile;}
        if (updown>0) {updown=-10; goto rvforw;}

	    goto rvreturn;

rvopenfile:
	    vrook+=((50-(4*(piecesmet+piecesmet2)))*materiel_10_0)/10; 
 // 0:nothing 1:R  5:Q  6:Q+R 7:R+Q  
        if (piecesbehind2>0)
           {     if (piecesbehind2<6)  vrook+=3;
            else if (piecesbehind2==6) vrook+=8;
			else                       vrook+=6;
           } 
        if (updown>0) {updown=-10; goto rvforw;}  
	    goto rvreturn;

	rvreturn:
      return;
}


void vrookblack_value( char rsq)    // rook part 2011
{
	     char x, rlin, rrow, ropen, piecesmet, piecesmet2, r678, piecesbehind, piecesbehind2;
	     char x2, y,  z, updown;
   
	    int rvbonus, lincentre, cntpieces; 
	    x=rsq; rlin=tablin[rsq]; lincentre=7-abs(4-rlin); rrow=tabrow[rsq]; ropen=0, 
		piecesmet=0; r678=0; updown=-10; 
	    piecesbehind=0;    // 0:nothing 1:R  5:Q  6:Q+R 7:R+Q 

        vrook+=vrookstart;
        if (materiel_10_0>3) vrook-=lincentre;
        if (rrow equal 2)            
			{vrook-=(((55+piliwp[11])*(materiel_10_0+3))/20);
             if (tabrow[sqwk] equal 1) vrook-=10; 
			}
	    else if (rrow < 4) vrook-=(((35+piliwp[11])*(materiel_10_0+4-rrow))/20);
						         
firstlookbehind: 
		x+=10;    
        if (sq[x]==sq_illegal) {ropen=5; goto rvforw;} 
        if (sq[x]==sq_empty) goto firstlookbehind;
        if (sq[x]==b_r) {++piecesbehind; goto firstlookbehind;}  
	    if (sq[x]==b_q) {piecesbehind=piecesbehind+5; goto firstlookbehind;}

rvforw:
        x=rsq; piecesbehind2=piecesbehind; piecesbehind=0; piecesmet=0;
rvforward: 
		x+=updown;
	    if (sq[x]==sq_illegal) {++ropen; goto rvgobackward;}
        if (x<a4 and sq[x]>b_p and piecesmet==0 and piecesbehind==0)
		       {  
		        if (x<a2 or x>h2)rvbonus=0; else rvbonus=10; 
                if ((attack_w_min[x]>w_k) or 
			        (attack_w_min[x]>w_r and (attack_b_min[x]>=b_k or piecesbehind2>0)) or 
				     (attack_w_min[x]==w_r and (attack_b_min[x]>b_r or piecesbehind2>0))
				   ) rvbonus+=8;
		        else {//if (attack_w_min[x]>w_p and (attack_b_min[x]>=b_k or piecesbehind2>0)) rvbonus+=4;
			          goto nobonus;
			         }
			    if (x<a3 and tabrow[sqwk] equal 1) rvbonus+=5;
				if (sq[x]!=sq_empty) rvbonus+=4;

		++r678;
                vrook-=((rvbonus+piliwp[11])*materiel_10_0)/(r678*10);
		       }
nobonus:
        if (sq[x]==sq_empty) goto rvforward; 
	    if (sq[x]==b_p) {goto rvbp;}
		
	    if (sq[x]==b_q) 
		   {if (piecesmet==0) piecesbehind=piecesbehind+5;
		    else ++piecesmet;
			goto rvforward;
           } 
	    if (sq[x]==b_r) 
		    {if (piecesmet==0) ++piecesbehind;
		     else ++piecesmet;
			 goto rvforward;
            }

        if (sq[x]<b_p) {++piecesmet; goto rvforward;}  // friendly K / B / N     
  	            
	    if (sq[x]==w_p) {goto rvwp;}

// enemy K / Q / R / B / N 
        if (sq[x]>w_r) vrook-=8;
			  
	    if (piecesmet==0 and piecesbehind==0)
           {if (sq[x]==w_n or sq[x]==w_b)
			   {if (attack_w_min[x]>w_p) vrook-=5;}
	       }

	    ++piecesmet; goto rvforward;        
		 
rvbp: // rook sees his own pawn 
	    if (piecesbehind>4) cntpieces=piecesbehind-4; else cntpieces=piecesbehind;
        cntpieces+=piecesmet;
        if (pawnstatus[x]=='F') goto rvbehindF;  
        if (pawnstatus[x]=='R') vrook-=3;
	    if (updown==-10) vrook-=(2 * abs(rrow-tabrow[x])-6)+cntpieces;  // men and behind....
		if (sq[x-10]==sq_empty)
		   {if (x<a7 or sq[x-20]==sq_empty) vrook-=(lincentre-cntpieces);}  // mere... dækket/truet af bønder...
       

        x2=x; y=0; z=0;  // is the rook behind a pawn that can be pushed forward...
rvbp2:
        x2-=10; ++z;
        if (sq[x2]!=sq_illegal and sq[x2]!=w_p and sq[x2]!=b_p)
	      {if (sq[x2]!=sq_empty) ++y;
		   if (attack_w_min[x2]==w_p)
		       {if (attack_b_min[x2]==b_p or sq[x2-9]!=w_p or sq[x2-11]!=w_p)
				   {vrook-=15-z-(4*y);
				    if (x2>h6 and z==2) --vrook;
				    if (sq[x2-9]==w_p  and sq[x2+1]!=sq_empty) vrook-=2; 
                    if (sq[x2-11]==w_p and sq[x2-1]!=sq_empty) vrook-=2;
			       }
		       }           
            else goto rvbp2;
	      }

        goto rvgobackward;

rvbehindF:  // rook sees his own passed pawn
	    if (cntpieces==1) cntpieces=2; cntpieces+=1;
        vrook-=(20-(updown/2))+((9-tabrow[x])*5*(10-materiel_10_0)/(10*cntpieces));  // ok?
        goto rvgobackward;

rvwp: // attacks enemy pawn 
	    if (piecesbehind>4) cntpieces=piecesbehind-4; else cntpieces=piecesbehind;
        cntpieces+=piecesmet; 
        if (pawnstatus[x]=='F') goto rvattacksF;
        if (pawnstatus[x]=='R' or pawnstatus[x]=='I') vrook-=3;
	    if (updown==-10) vrook-=3*(9-tabrow[x]-cntpieces);   // hmmm  
	         if (attack_w_min[x]>w_k)  vrook-=6-cntpieces; // hmmm
		else if (attack_w_min[x]!=w_p) vrook-=3-cntpieces; // hmmm
	// bonde udækket...
        goto rvgobackward;

rvattacksF:  // rook attack enemy passed pawn 
	    if (cntpieces==1) cntpieces=2; cntpieces+=1;
        vrook-=(20+(updown/2))+(tabrow[x]*5*(10-materiel_10_0)/(10*cntpieces));   // ok?
        goto rvgobackward;

rvgobackward:
        if (ropen==6) {piecesmet2=0; updown=99; goto rvopenfile;}
        if (ropen==5) ropen=0;
	    if (ropen>1) {goto rvopenfile;}
        if (updown<0) {updown=10; goto rvforw;}

	    goto rvreturn;

rvopenfile:
	    vrook-=((50-(4*(piecesmet+piecesmet2)))*materiel_10_0)/10;
 // 0:nothing 1:R  5:Q  6:Q+R 7:R+Q  
        if (piecesbehind2>0)
           {     if (piecesbehind2<6)  vrook-=3;
            else if (piecesbehind2==6) vrook-=8;
			else                       vrook-=6;
           }    
	   
        if (updown<0) {updown=10; goto rvforw;}
	    goto rvreturn;

rvreturn:
      return;
}


int bewerte_stellung(/*int alpha,int beta,int seite*/)
{
   int poswert, q, p /*,wlaeufer,slaeufer*/;
   int buhhh;
    char x /*,f*/;

   /* Positionelle Bewertungsfaktoren wiegen starkes Materialungleichgewicht */
   /* nicht auf. Daher wird in diesem Fall auf Positionsbewertung verzichtet */
   /* Ausnahme: Spaetes Endspiel. Freibauern haben hohe Bewertung.           */
   /*           Leichtfigur ohne Bauern ist wirkungslos.                      */

                                              //        wert=0;

   /*
   ** Initialisiere die Turm und Bauernlinien und die Bauernkontrollen.
   ** Das koennte man wesentlich schneller auch bei der Ausfuehrung (und
   ** der Zuruecknahme) von  Zuegen inkrementell berechnen. Allerdings ist
   ** diese inkrementelle Berechnung auch wegen der Spezialfaelle Rochade,
   ** Enpassant und Umwandlung laestig und fehleranfaellig.
   ** Koennte auch in init_bewertung Figurenliste aufbauen und dann in
   ** der zweiten Runde diese Figurenliste durchgehen (und nicht mehr
   ** das gesamte Brett).
   ** Die schnellste Loesung besteht darin, auch diese Figurenliste
   ** inkrementell zu berechnen. Allerdings werden dann die Funktionen



   ** 'zugausfuehren' und zugzuruecknehmen' noch komplizierter.
   ** Nach dem KISS (Keep It Simple und Stupid) Prinzip wurde in MiniMAX
   ** diese Loesung gewaehlt.
   */
   init_bewertung();
   poswert=0;           buhhh=0;



   first_pp_value=40; if (piliwq[11]>0) first_pp_value+=40; 
// if (ply>88)  //   disabled   
   for (x=0; piliwp[x]>0; ++x)
      {p=poswert; ++buhhh; poswert+=wbauerbewertung(piliwp[x],
                                           tabrow[piliwp[x]],
                                           tablin[piliwp[x]]);
       if (pawninfo equal true)
              {print_a1_h8(&piliwp[x]); printf(":%d    ",poswert-p);}
      }
   first_pp_value=40; if (pilibq[11]>0) first_pp_value+=40; 
   
//if (ply>88)  //   disabled      
   for (x=0; pilibp[x]>0; ++x)
      {p=poswert; ++buhhh; poswert+=sbauerbewertung(pilibp[x],
                                           tabrow[pilibp[x]],
                                           tablin[pilibp[x]]);
       if (pawninfo equal true)
              {print_a1_h8(&pilibp[x]); printf(":%d    ",poswert-p);}
      }


   poswert=(poswert*wpawn)/32; q=abs(poswert);

   if (q>maxpawn)         maxpawn=q;



//   if (q>limitpawnscore) {limitpawnscore=q; ++pawnexceed;}
//   ++totalexcd;
   return poswert;

}

int opening()
{ int z, store_black_8;
             
z=0;   // playing style dropped .... jn2008

  store_black_8=black_8; black_8=4; //  temporary solution
   
/* BLACK */
  if (pilibq[0]!=0) 
		{if (pilibq[0]>h5 or pilibq[0]==a5) z-=(8*black_8);} 
  if (sq[a6] equal b_n or sq[h6] equal b_n or sq[a5] equal b_n or
      sq[h5] equal b_n) z+=60;
  if (sq[e6] equal b_p and sq[c8] equal b_b and sq[b7] equal b_p) z+=15;
  if (sq[d6] equal b_p and sq[f8] equal b_b and sq[g7] equal b_p) z+=15;
  if (sq[e7] != b_p) z-=10;
  if (sq[d7] != b_p) z-=10;
  if (sq[c7] != b_p) z-=5;
  if (sq[a7] equal b_p) z-=10;
  if (sq[h7] equal b_p) z-=10;

  if (sq[g5] equal b_p) z+=18;   if (sq[h5] equal b_p) z+=18;   if (sq[b5] equal b_p) z+=18;
  if (sq[a5] equal b_p) z+=18;   if (sq[f6] equal b_p) z+=18;   if (sq[c6] equal b_p) z+=18;
  if (sq[d6] equal b_p) z+=9;    if (sq[e6] equal b_p) z+=9;    if (sq[f5] equal b_p) z-=18; 

  if (sq[g7] equal b_b and sq[g6] equal b_p) z-=8;
  if (sq[b7] equal b_b and sq[b6] equal b_p) z-=5;

  if (sq[g8] != b_n) z-=33;
  if (sq[b8] != b_n) z-=23;
  if (sq[f8] != b_b) z-=17;
  if (sq[c8] != b_b) z-=14;

  if (sq[f8] equal b_b and sq[g7] == b_p and sq[e7] != sq_empty) z+=30;
  if (sq[c8] equal b_b and sq[b7] == b_p and sq[d7] != sq_empty) z+=20;
  if (sq[e7] equal b_p and sq[e6] != sq_empty) z+=25;
  if (sq[d7] equal b_p and sq[d6] != sq_empty) z+=25;
  if (sq[c7] equal b_p and sq[c6] != sq_empty
      and sq[d5] equal b_p and sq[d4] equal w_p) z+=11;
  if (pilibr[0]!=0 and pilibr[0]<a7) z+=20;
  if (pilibr[1]!=0 and pilibr[1]<a7) z+=20;
  if (sq[h8] equal b_k and sq[f7] equal b_p and (sq[g7] equal b_p or sq[g6] equal b_p)) z+=22;
  if (sq[a8] equal b_k and sq[c7] equal b_p and (sq[b7] equal b_p or sq[b6] equal b_p)) z+=22;
  if ((sq[f8] equal b_k or sq[g8] equal b_k) and sq[h8] equal b_r) z+=32;

/* WHITE */
  if (piliwq[0]!=0) 
		{if (piliwq[0]<b4) z+=(8*black_8);}
  if (sq[a3] equal w_n or sq[h3] equal w_n or sq[a4] equal w_n or
      sq[h4] equal w_n) z-=60;
  if (sq[e3] equal w_p and sq[c1] equal w_b and sq[b2] equal w_p) z-=15;
  if (sq[d3] equal w_p and sq[f1] equal w_b and sq[g2] equal w_p) z-=15;
  if (sq[e2] != w_p) z+=10;
  if (sq[d2] != w_p) z+=10;
  if (sq[c2] != w_p) z+=5;
  if (sq[a2] equal w_p) z+=10;
  if (sq[h2] equal w_p) z+=10;

  if (sq[g4] equal w_p) z-=18;   if (sq[h4] equal w_p) z-=18;   if (sq[b4] equal w_p) z-=18;
  if (sq[a4] equal w_p) z-=18;   if (sq[f3] equal w_p) z-=18;   if (sq[c3] equal w_p) z-=18;
  if (sq[d3] equal w_p) z-=9;    if (sq[e3] equal w_p) z-=9;    if (sq[f4] equal w_p) z+=18; 

  if (sq[g2] equal w_b and sq[g3] equal w_p) z+=8;
  if (sq[b2] equal w_b and sq[b3] equal w_p) z+=5;

  if (sq[g1] != w_n) z+=33;
  if (sq[b1] != w_n) z+=23;
  if (sq[f1] != w_b) z+=17;
  if (sq[c1] != w_b) z+=14;

  if (sq[f1] equal w_b and sq[g2] == w_p and sq[e2] != sq_empty) z-=30;
  if (sq[c1] equal w_b and sq[b2] == w_p and sq[d2] != sq_empty) z-=20;
  if (sq[e2] equal w_p and sq[e3] != sq_empty) z-=25;
  if (sq[d2] equal w_p and sq[d3] != sq_empty) z-=25;
  if (sq[c2] equal w_p and sq[c3] != sq_empty
      and sq[d4] equal w_p and sq[d5] equal b_p) z-=11;
  if (piliwr[0]!=0 and piliwr[0]>h2) z-=20;
  if (piliwr[1]!=0 and piliwr[1]>h2) z-=20;
  if (sq[h1] equal w_k and sq[f2] equal w_p and (sq[g2] equal w_p or sq[g3] equal w_p)) z-=22;
  if (sq[a1] equal w_k and sq[c2] equal w_p and (sq[b2] equal w_p or sq[b3] equal w_p)) z-=22;
  if ((sq[f1] equal w_k or sq[g1] equal w_k) and sq[h1] equal w_r) z-=32;


  // black + white

      {
             if (sq[e7] != b_p and sq[e6] != b_p) z-=(4+2*black_8);
             if (sq[d7] != b_p and sq[d6] != b_p) z-=(4+2*black_8);
             if (sq[e2] != w_p and sq[e3] != w_p) z+=(4+2*black_8);
             if (sq[d2] != w_p and sq[d3] != w_p) z+=(4+2*black_8);
             if (piliwn[1]>0 and tabrow[piliwn[1]]<4) z+=(black_8-2);
             if (piliwn[0]>0 and tabrow[piliwn[0]]<4) z+=(black_8-2);
             if (pilibn[1]>0 and tabrow[pilibn[1]]>5) z-=(black_8-2);
             if (pilibn[0]>0 and tabrow[pilibn[0]]>5) z-=(black_8-2);

             if (sq[e4]==w_p and sq[d4]==w_p) z+=(10+black_8);
             if (sq[c4]==w_p and sq[d4]==w_p) z+=(4+black_8);
             if (sq[e5]==b_p and sq[d5]==b_p) z-=(10+black_8);
             if (sq[c5]==b_p and sq[d5]==b_p) z-=(4+black_8);


             if (sq[e6]==b_p and (sq[d7]==b_b or sq[c8]==b_b)) z+=black_8;
             if (sq[e3]==w_p and (sq[d2]==w_b or sq[c1]==w_b)) z-=black_8;

             if ((sq[d5]==w_p or sq[d5]==b_p) and
                 (sq[c4]==w_b or sq[b3]==w_b)) z-=(black_8-2);
             if ((sq[e5]==w_p or sq[e5]==b_p) and
                 (sq[f4]==w_b or sq[g3]==w_b)) z-=(black_8-2);
             if ((sq[d4]==b_p or sq[d4]==w_p) and
                 (sq[c5]==b_b or sq[b6]==b_b)) z+=(black_8-2);
             if ((sq[e4]==b_p or sq[e4]==w_p) and
                 (sq[f5]==b_b or sq[g6]==b_b)) z+=(black_8-2);

             if (sq[b7]==b_b and
                 (sq[c6]==b_p or sq[d5]==b_p or sq[d5]==w_p)) z+=black_8;
             if (sq[g7]==b_b and
                 (sq[f6]==b_p or sq[e5]==b_p or sq[e5]==w_p)) z+=black_8;
             if (sq[b2]==w_b and
                 (sq[c3]==w_p or sq[d4]==w_p or sq[d4]==b_p)) z-=black_8;
             if (sq[g2]==w_b and
                 (sq[f3]==w_p or sq[e4]==w_p or sq[e4]==b_p)) z-=black_8;


// start new rules jn2008
            if (sq[b1]==w_n and sq[c3]==w_p) z-=black_8;
            if (sq[g1]==w_n and sq[f3]==w_p) z-=black_8;


            if (sq[a1]==w_r and sq[b1] != sq_empty and
                 (sq[a2]==w_p or sq[a3]==w_p)) z-=black_8;
            if (sq[h1]==w_r and sq[g1] != sq_empty and
                 (sq[h2]==w_p or sq[h3]==w_p)) z-=black_8;

            if (sq[e1]==w_k and sq[h4]==w_p) z-=black_8;
            if (sq[e1]==w_k and sq[a4]==w_p) z-=black_8;


            if (sq[b8]==b_n and sq[c6]==b_p) z+=black_8;
            if (sq[g8]==b_n and sq[f6]==b_p) z+=black_8;



            if (sq[a8]==b_r and sq[b8] != sq_empty and
                 (sq[a7]==b_p or sq[a6]==b_p)) z+=black_8;
            if (sq[h8]==b_r and sq[g8] != sq_empty and
                 (sq[h7]==b_p or sq[h6]==b_p)) z+=black_8;

            if (sq[e8]==b_k and sq[h5]==b_p) z+=black_8;
            if (sq[e8]==b_k and sq[a5]==b_p) z+=black_8;


// end new rules jn2008




             if (sq[b5]==w_b and sq[b7]==b_p and sq[c7]==b_p and sq[d7]==b_p)
                if (sq[c6]==b_n) z-=black_8/2;
                else             z-=black_8;
             if (sq[b4]==b_b and sq[b2]==w_p and sq[c2]==w_p and sq[d2]==w_p)
                if (sq[c3]==w_n) z+=black_8/2;
                else             z+=black_8;
             if ((sq[c4]==w_b or sq[b3]==w_b or sq[a2]==w_b) and sq[e6]!=b_p
                  and tablin[sqbk]>4 and sq[d5]!=w_p and sq[d5]!=b_p
                  and sq[c4]!=w_p and sq[c4]!=b_p)  // njagtigere...
                 z+=(black_8*2+4);
             if ((sq[c5]==b_b or sq[b6]==b_b or sq[a7]==b_b) and sq[e3]!=w_p
                  and tablin[sqwk]>4 and sq[d4]!=w_p and sq[d4]!=b_p
                  and sq[c5]!=w_p and sq[c5]!=b_p)
                 z-=(black_8*2+4);
             if ((sq[g5]==w_b or sq[h4]==w_b) and sq[f6]==b_n and
                  (sq[e7]<=b_r or (sq[e7]==sq_empty and sq[d8]<=b_r)))
                  z+=black_8*3;
             if ((sq[g4]==b_b or sq[h5]==b_b) and sq[f3]==w_n and
                  (sq[e2]>=w_r or (sq[e2]==sq_empty and sq[d1]>=w_r)))
                  z-=black_8*3;
             if ((sq[b5]==w_b or sq[a4]==w_b) and sq[c6]==b_n and
                  (sq[d7]<=b_r or (sq[d7]==sq_empty and sq[e8]<=b_r)))
                  z+=black_8*3;
             if ((sq[b4]==b_b or sq[a5]==b_b) and sq[c3]==w_n and
                  (sq[d2]>=w_r or (sq[d2]==sq_empty and sq[e1]>=w_r)))
                  z-=black_8*3;
    
             if (p[ply].w_o_o==allowed and sq[f2]!=w_p)
                {if (sq[h2]==w_p)
                   {if ((sq[f3]==w_p and sq[e4]==w_p) or
                        (sq[f4]==w_p and sq[e3]==w_p) or
                        (sq[f4]==w_p and sq[e5]==w_p)) z-=6;
                    else                               z-=16;
                   }
                 else                                  z-=16;
                }
             if (p[ply].b_o_o==allowed and sq[f7]!=b_p)
                {if (sq[h7]==b_p)
                   {if ((sq[f6]==b_p and sq[e5]==b_p) or
                        (sq[f5]==b_p and sq[e6]==b_p) or
                        (sq[f5]==b_p and sq[e4]==b_p)) z+=6;
                    else                               z+=16;
                   }
                 else                                  z+=16;
                }
             if (p[ply].w_o_o==allowed and sq[g2]!=w_p and sq[g3]!=w_p)
                 {z-=12;
                  if (p[ply].w_o_o_o==not_allowed or
                     (sq[b2]!=w_p and sq[b3]!=w_p) or
                     (sq[c2]!=w_p and sq[c3]!=w_p))
                     z-=12;
                 }
             if (p[ply].b_o_o==allowed and sq[g7]!=b_p and sq[g6]!=b_p)
                 {z+=12;
                  if (p[ply].b_o_o_o==not_allowed or
                     (sq[b7]!=b_p and sq[b6]!=b_p) or
                     (sq[c7]!=b_p and sq[c6]!=b_p))
                     z+=12;
                 }
      }


     black_8=store_black_8;  

// old line  return z*wopen/8;
     return z*wopen*black_8/64;   // new line jn2008
}

int king_safety()
{ int k=0, x, sq_king, kinglin;
  
    {sq_king=sqwk; kinglin=tablin[sq_king];
     
//    if (dotest==7 and tv_nodes==18) {
//		printf(" %d %d %d %d %d %d %d ",sqwk ,k , kinglin, p[ply].w_o_o, p[ply].w_o_o_o, p[ply].b_o_o, p[ply].b_o_o_o);
//    }
    
     
     if (chess_variant !=shatranj) 
	{
                                  
     if (sq[sq_king+11]>=w_p) k+=8;
     if (sq[sq_king+10]>=w_p or sq[sq_king+10]==b_p) k+=18;
     if (sq[sq_king+9] >=w_p) k+=8;
     if (sq[sq_king+1] ==w_p) k+=8;
     if (sq[sq_king-1] ==w_p) k+=8;
//     if (kinglin equal 1 or kinglin equal 8) k+=12;
//     if (sq_king!=e1 and sq[sq_king+1]!=sq_empty and sq[sq_king-1]!=sq_empty)
//        k-=12;
     if (kinglin>=5) x=-1; else x=+1;   
     if (sq[sq_king+x] >=w_p) k+=4;
     if (sq_king<a3 and sq[sq_king+x+10] >=w_p) k+=4;
//     if (kinglin>=5 and sq[g2]!=w_p and sq[g3]!=w_p) k-=25;
     if (sq_king equal g1 or sq_king equal b1) k+=8;
     else if (sq_king equal e1) 
			{
             if (p[ply].w_o_o==allowed)
                 {k+=8;
                  if (sq[f1]==sq_empty and sq[g1]==sq_empty) k+=10; 
                 }
			 if (p[ply].w_o_o_o==allowed)
                 {k+=6;
                  if (sq[d1]==sq_empty and sq[c1]==sq_empty and sq[b1]==sq_empty) k+=8; 
                 }
			 else if (p[ply].w_o_o!=allowed) k-=10; 
		    }
          else if (sq_king equal c1) k+=6;

     if (kinglin<4 and sq_king<a3) {
        if (sq[a2]==w_p or sq[a3]==w_p) k+=10;    
        if (sq[b2]==w_p or sq[b3]==w_p) k+=10; 
        if (sq[c2]==w_p or sq[c3]==w_p) k+=10; 
                    }
     if (kinglin>5 and sq_king<a3) {
        if (sq[h2]==w_p or sq[h3]==w_p) k+=10;    
        if (sq[g2]==w_p or sq[g3]==w_p) k+=10; 
        if (sq[f2]==w_p or sq[f3]==w_p) k+=10; 
                    }     
	 if (sq_king>h1) goto w_king_forward;
     if (sq[sq_king-11] equal sq_empty and attack_b_min[sq_king-11]>=b_k) k-=3;
     if (sq[sq_king-10] equal sq_empty and attack_b_min[sq_king-10]>=b_k) k-=3;
     if (sq[sq_king-9]  equal sq_empty and attack_b_min[sq_king-9] >=b_k) k-=3;

w_king_forward:
     if (sq[sq_king-1]  equal sq_empty and attack_b_min[sq_king-1] >=b_k) k-=3; 
     if (sq[sq_king+1]  equal sq_empty and attack_b_min[sq_king+1] >=b_k) k-=3;
     if (sq[sq_king+11] equal sq_empty and attack_b_min[sq_king+11]>=b_k) k-=3;
     if (sq[sq_king+10] equal sq_empty and attack_b_min[sq_king+10]>=b_k) k-=3;
     if (sq[sq_king+9]  equal sq_empty and attack_b_min[sq_king+9] >=b_k) k-=3;

     sq_king=sqbk; kinglin=tablin[sq_king]; wkingsaf=k;
     if (sq[sq_king-11]<=b_p) k-=8;
     if (sq[sq_king-10]<=b_p or sq[sq_king-10]==w_p) k-=18;
     if (sq[sq_king-9] <=b_p) k-=8;
     if (sq[sq_king+1] ==b_p) k-=8;
     if (sq[sq_king-1] ==b_p) k-=8;
//     if (kinglin equal 1 or kinglin equal 8) k-=12;
//     if (sq_king!=e8 and sq[sq_king+1]!=sq_empty and sq[sq_king-1]!=sq_empty)
//        k+=12;
     if (kinglin>=5) x=-1; else x=+1;  
     if (sq[sq_king+x] <=b_p) k-=4;
     if (sq[sq_king+x-10] <=b_p) k-=4;
//     if (kinglin>=5 and sq[g7]!=b_p and sq[g6]!=b_p) k+=25;
     if (sq_king equal g8 or sq_king equal b8) k-=8;
     else if (sq_king equal e8) 
			{
             if (p[ply].b_o_o==allowed)
                 {k-=8;
                  if (sq[f8]==sq_empty and sq[g8]==sq_empty) k-=10; 
                 }
			 if (p[ply].b_o_o_o==allowed)
                 {k-=6;
                  if (sq[d8]==sq_empty and sq[c8]==sq_empty and sq[b8]==sq_empty) k-=8; 
                 }
			 else if (p[ply].b_o_o!=allowed) k+=10; 
		    }
          else if (sq_king equal c8) k-=6;
     if (kinglin<4 and sq_king>h6) {
        if (sq[a7]==b_p or sq[a6]==b_p) k-=10;    
        if (sq[b7]==b_p or sq[b6]==b_p) k-=10; 
        if (sq[c7]==b_p or sq[c6]==b_p) k-=10; 
                    }
     if (kinglin>5 and sq_king>h6) {
        if (sq[h7]==b_p or sq[h6]==b_p) k-=10;    
        if (sq[g7]==b_p or sq[g6]==b_p) k-=10; 
        if (sq[f7]==b_p or sq[f6]==b_p) k-=10; 
                    }
	 if (sq_king<a8) goto b_king_forward;
     if (sq[sq_king+11] equal sq_empty and attack_w_min[sq_king+11]<=w_k) k+=3;
     if (sq[sq_king+10] equal sq_empty and attack_w_min[sq_king+10]<=w_k) k+=3;
     if (sq[sq_king+9]  equal sq_empty and attack_w_min[sq_king+9] <=w_k) k+=3;

b_king_forward:
     if (sq[sq_king-1]  equal sq_empty and attack_w_min[sq_king-1] <=w_k) k+=3; 
     if (sq[sq_king+1]  equal sq_empty and attack_w_min[sq_king+1] <=w_k) k+=3;
     if (sq[sq_king-11] equal sq_empty and attack_w_min[sq_king-11]<=w_k) k+=3;
     if (sq[sq_king-10] equal sq_empty and attack_w_min[sq_king-10]<=w_k) k+=3;
     if (sq[sq_king-9]  equal sq_empty and attack_w_min[sq_king-9] <=w_k) k+=3;

	 bkingsaf=k-wkingsaf;

    }
}

  return k;
}

int repeat3x_draw()
{
    int x=game_pointer-4, y=1;
   if (p[ply].swnullhash==1) return false; 
 r3x:
   if (x<0) return false;
   if (    game_id [game_pointer] equal game_id [x]
       and game_idx[game_pointer] equal game_idx[x]
        and game_idx2[game_pointer] equal game_idx2[x])
       {++y; if (y equal 3) return true;}
   x-=2; goto r3x;
}


int all_pawns_on_kingfile( char *pilipawn,  char kinglin)
{  
    
    if (!variant) {
    int x=0;
p: if (tablin[*(pilipawn+x)] != kinglin)
      return false;
   if (*(pilipawn+(++x)) equal 0) return true;
   else                            goto p;
}
return true;
}

int bishops_on_diff_sq_colour( char *pilibishop)
{  
    if (!variant) {
    int x0=0, x1=1;
b: if (square_colour(pilibishop+x0) != square_colour(pilibishop+x1))
      return true;
   ++x0; ++x1;  
   if (*(pilibishop+x1) equal 0) return false;
   else                          goto b;
}
return true;
}


int dead_draw()
{ 
    if (variant) return false;
    if (!variant) {
    if (b_materiel[ply] <= men_value[w_k] and piliwp[11] equal 0)
    {if (piliwq[11] equal 0 and piliwr[11] equal 0)
        if ((piliwb[11]<=1 and piliwn[11]==0) or
            (piliwb[11]>1 and piliwn[11]==0
             and bishops_on_diff_sq_colour(piliwb) equal false) or
            (piliwn[11]<=1 and piliwb[11]==0)
              // go deeper with 2 knights; not the other cases....
           )
           return true;
    }
  else
  if (w_materiel[ply] <= men_value[w_k] and pilibp[11] equal 0)
     {if (pilibq[11] equal 0 and pilibr[11] equal 0)
        if ((pilibb[11]<=1 and pilibn[11]==0) or
            (pilibb[11]>1 and pilibn[11]==0
             and bishops_on_diff_sq_colour(pilibb) equal false) or
            (pilibn[11]<=1 and pilibb[11]==0)
           )
           return true;
     }
  return false;
}
return true;
}


int b_king_near_corner( char sqk,  char *k_corner)
{ 
    if (!variant) {
    if (sqk==h8 or sqk==h7 or sqk==g7 or sqk==g8)
     {*k_corner=h8; return true;}
  if (sqk==a8 or sqk==a7 or sqk==b7 or sqk==b8)
     {*k_corner=a8; return true;}
  return false;
}
return true;
}

int w_king_near_corner( char sqk,  char *k_corner)
{ 
    if (!variant) {
    if (sqk==h1 or sqk==h2 or sqk==g2 or sqk==g1)
     {*k_corner=h1; return true;}
  if (sqk==a1 or sqk==a2 or sqk==b2 or sqk==b1)
     {*k_corner=a1; return true;}
  return false;
}
return true;
}

int probably_draw()
{ 
    if (variant) return false;
    if (!variant) {
     char k_corner;
  if (b_materiel[ply] <= men_value[w_k] and piliwq[11]==0 and piliwr[11]==0)
    {if (piliwp[11] equal 0)
       {if (piliwn[11]==2 and piliwb[11]==0)
           return true;
       }
     else if ((b_king_near_corner(sqbk, &k_corner) equal true) and
              (piliwb[11]==1 or
               (piliwb[11]>1 and bishops_on_diff_sq_colour(piliwb)==false)
              ) and
              square_colour(&k_corner) != square_colour(piliwb) and
              all_pawns_on_kingfile(piliwp, tablin[k_corner])==true)
              return true;
    }
  if (w_materiel[ply] <= men_value[w_k] and pilibq[11]==0 and pilibr[11]==0)
    {if (pilibp[11] equal 0)
       {if (pilibn[11]==2 and pilibb[11]==0)
           return true;
       }
     else if ((w_king_near_corner(sqwk, &k_corner) equal true) and
              (pilibb[11]==1 or
               (pilibb[11]>1 and bishops_on_diff_sq_colour(pilibb)==false)
              ) and
              square_colour(&k_corner) != square_colour(pilibb) and
              all_pawns_on_kingfile(pilibp, tablin[k_corner])==true)
              return true;
    }
  return false;
}
return true;
}


void check_insufmat()
{
  if (!variant) {
  if (piliwq[11]==0 and piliwr[11]==0 and piliwp[11]==0)
     {if ((piliwb[11]==0 and (piliwn[11]<=1 or
                              (ply>DRAWPLY and piliwn[11]==2))
          ) or
          (piliwn[11]==0 and
            (piliwb[11]<=1 or bishops_on_diff_sq_colour(piliwb)==false)
          )
         )
         w_insufmat=true;
     }
  if (pilibq[11]==0 and pilibr[11]==0 and pilibp[11]==0)
     {if ((pilibb[11]==0 and (pilibn[11]<=1 or
                              (ply>DRAWPLY and pilibn[11]==2))
          ) or
          (pilibn[11]==0 and
            (pilibb[11]<=1 or bishops_on_diff_sq_colour(pilibb)==false)
          )
         )
         b_insufmat=true;
     }
}
}

void b_mobility( char sq,  char my_piece)
{   --mobility;
	if (attack_w_min[sq]>w_k) --mobility_free_sq;
	else if (attack_w_min[sq]>=abs(my_piece) and attack_b_min[sq]>=b_k) --mobility_free_sq;    
}

void w_mobility( char sq,  char my_piece)
{   ++mobility;
	if (attack_b_min[sq]<b_k) ++mobility_free_sq;
	else if (abs(attack_b_min[sq])>=my_piece and attack_w_min[sq]<=w_k) ++mobility_free_sq;    
}

void w_check_knight( char *gangart,  char ch1)
{

     char my_piece, met_piece1, met_big_piece1=0, attack_piece, defend_piece, sq_cd2, x; 
	int danger, wsum; 
    my_piece=w_n; gem_mobility=mobility; sum_centre+=w_n_sq[ch1]*materiel_10_0/8;


	if (w_n_sq[ch1]>7)
  {

        x=ch1;
wn1:
        if (attack_b_min[x]==b_p) goto wn7;    
		if (x<a6) {x+=10; goto wn1;}
// knight cannot be attacked by a pawn
		wsum=w_n_sq[ch1];
        if (attack_w_min[ch1]<=w_k) wsum+=6;        
        if (attack_w_min[ch1]==w_p) wsum+=6; 
        if (attack_b_min[ch1]<b_k)  wsum+=6;        
		if (sq[ch1+10]==b_p)        wsum+=3;
// bonus if opponent does not have N/B to capture it......... hmmmm 
        sum_centre+=wsum*materiel_10_0/8;
wn7:
		;
  }

	
	attack_piece=attack_b_min[ch1];
    if (attack_piece equal b_b) attack_piece=b_n; if (attack_piece equal -8) attack_piece=0;
	defend_piece=attack_w_min[ch1];
    if (defend_piece equal w_b) defend_piece=w_n;  if (defend_piece equal 8) defend_piece=0;

	if (attack_piece<=b_p)  // attacked
	    {if (defend_piece<w_p) danger=0; // not covered
		 else // covered
			{if (abs(attack_piece)>=my_piece) danger=99; else danger=0;}        
	    }
	else danger=99; 


c_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto c_dir_90; /* ikke flere retninger */
	sq_cd2=ch1; met_piece1=0; 

//c_dir_20:                    /* et skridt mere i den givne retning */
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) 
		{w_mobility(sq_cd2, my_piece);
		 if (danger<2)
             {attack_piece=abs(attack_b_min[sq_cd2]);
			  if (attack_piece equal 8) ++danger;
              else 
				 {if (attack_piece equal w_b) attack_piece=w_n;	
			      if (attack_piece>=my_piece and attack_w_min[sq_cd2]<=w_k) ++danger;
				 }
             } 
		 goto c_dir_10;
	    }
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; /* udenfor brættet */

   met_piece1=sq[sq_cd2];
	   
   if (met_piece1 equal b_b) met_piece1=b_n; else if (met_piece1 equal w_b) met_piece1=w_n;

   if (met_piece1<=b_p) // we met an enemy...
	  {w_mobility(sq_cd2, my_piece);
		if (abs(met_piece1)>met_big_piece1) met_big_piece1=abs(met_piece1);
		if (abs(met_piece1)>=my_piece) // meeting a higher value enemy...
          {danger=99; 
            } 
 	  }
   goto c_dir_10;
	
c_dir_90:

   if (danger<2) {if (danger equal 1) wpin-=50;
                  else                wpin-=150; 
                 }
   diff_mobility=mobility-gem_mobility;
   if (diff_mobility<2) mobility-=((2-diff_mobility)*3);
}

void b_check_knight( char *gangart,  char ch1)
{
     char my_piece, met_piece1, met_big_piece1=0, attack_piece, defend_piece, sq_cd2, x; 
	int danger, wsum; 
    my_piece=b_n; gem_mobility=mobility; sum_centre-=b_n_sq[ch1]*materiel_10_0/8;

	if (b_n_sq[ch1]>7)
  {

        x=ch1;
bn1:
        if (attack_w_min[x]==w_p) goto bn7;    
		if (x>h3) {x-=10; goto bn1;}
// knight cannot be attacked by a pawn
		wsum=b_n_sq[ch1];
        if (attack_b_min[ch1]>=b_k) wsum+=6;        
        if (attack_b_min[ch1]==b_p) wsum+=6; 
        if (attack_w_min[ch1]>w_k)  wsum+=6;        
		if (sq[ch1-10]==w_p)        wsum+=3;
// bonus if opponent does not have N/B to capture it......... hmmmm 
        sum_centre-=wsum*materiel_10_0/8;
bn7:
		;
  }

	
	attack_piece=attack_w_min[ch1];
    if (attack_piece equal w_b) attack_piece=w_n;  if (attack_piece equal 8) attack_piece=0;
	defend_piece=attack_b_min[ch1];
    if (defend_piece equal b_b) defend_piece=b_n;  if (defend_piece equal -8) defend_piece=0;

	if (attack_piece>=w_p)  // attacked
	    {if (defend_piece>b_p) danger=0; // not covered
		 else // covered
			{if (attack_piece>=abs(my_piece)) danger=99; else danger=0;}
	    }
	else danger=99; 

c_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto c_dir_90; /* ikke flere retninger */
	sq_cd2=ch1; met_piece1=0; 

//c_dir_20:                    /* et skridt mere i den givne retning */
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) 
		{b_mobility(sq_cd2, my_piece);
		 if (danger<2)
             {attack_piece=attack_w_min[sq_cd2];
			  if (attack_piece equal 8) ++danger;
              else 
				 {if (attack_piece equal b_b) attack_piece=b_n;	
			      if (attack_piece<=my_piece and attack_b_min[sq_cd2]>=b_k) ++danger;
				 }
             } 
		 goto c_dir_10;
	    }
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; /* udenfor brættet */

   met_piece1=sq[sq_cd2];
	   
   if (met_piece1 equal w_b) met_piece1=w_n; else if (met_piece1 equal b_b) met_piece1=b_n;

   if (met_piece1>=w_p) // we met an enemy...
	  {b_mobility(sq_cd2, my_piece);
		if (met_piece1>met_big_piece1) met_big_piece1=met_piece1;
		if (met_piece1>=abs(my_piece)) // meeting a higher value enemy...
          {danger=99; 
            } 
 	  }

   goto c_dir_10;
	
c_dir_90:

	if (danger<2) {if (danger equal 1) wpin+=50;
                   else                wpin+=150; 
	              }
   diff_mobility=gem_mobility-mobility;
   if (diff_mobility<2) mobility+=((2-diff_mobility)*3);
}

void w_check_directions( char *gangart,  char ch1)
{
     char my_piece, met_piece1, met_big_piece1=0, met_piece2, attack_piece, defend_piece, sq_cd2; 
	int pinbonus, danger; 
    my_piece=sq[ch1]; gem_mobility=mobility;
	if (my_piece equal w_b) sum_centre+=(((centrum[ch1]-10)*2)/3); 
	if (my_piece equal w_n) my_piece=w_b; // knight and bishop are considered equal
	attack_piece=attack_b_min[ch1];
    if (attack_piece equal b_n) attack_piece=b_b;  if (attack_piece equal -8) attack_piece=0;
	defend_piece=attack_w_min[ch1];
    if (defend_piece equal w_n) defend_piece=w_b; if (defend_piece equal 8) defend_piece=0;

	if (attack_piece<=b_p)  // attacked
	    {if (defend_piece<w_p) danger=0; // not covered
		 else // covered
			{if (abs(attack_piece)>=my_piece) danger=99; else danger=0;}
	    }
	else danger=99; 


   {  char step_mode = *gangart;
c_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto c_dir_90; /* ikke flere retninger */
	sq_cd2=ch1; met_piece1=0; 

c_dir_20:                    /* et skridt mere i den givne retning */
   if ((int)sq_cd2 + (int)*gangart < a1 || (int)sq_cd2 + (int)*gangart > h8) goto c_dir_10;
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) 
		{if (met_piece1==0) w_mobility(sq_cd2, my_piece);
		 if (danger<2 and met_piece1==0)
             {attack_piece=abs(attack_b_min[sq_cd2]);
			  if (attack_piece equal 8) ++danger;
              else 
				 {if (attack_piece equal w_n) attack_piece=w_b;	
			      if (attack_piece>=my_piece and attack_w_min[sq_cd2]<=w_k) ++danger;
				 }
             } 
		 if (step_mode equal one_step) goto c_dir_10;
		 goto c_dir_20;
	    }
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; /* udenfor brættet */
   if (step_mode equal one_step) {
       if (sq[sq_cd2] <= b_p) w_mobility(sq_cd2, my_piece);
       goto c_dir_10;
   }


   if (met_piece1 equal 0)
      {met_piece1=sq[sq_cd2];
	   goto c_dir_20;};
   met_piece2=sq[sq_cd2];
   if (met_piece2>=b_p) goto c_dir_10; // black pawn and white pieces have no interest 
   if (met_piece2 equal b_n) met_piece2=b_b; // knight and bishop are considered equal            
   if (met_piece1 equal b_n) met_piece1=b_b; else if (met_piece1 equal w_n) met_piece1=w_b;


   if (met_piece1<=b_p) // we met an enemy...
	  {w_mobility(sq_cd2, my_piece);
		if (abs(met_piece1)>met_big_piece1) met_big_piece1=abs(met_piece1);
		if (abs(met_piece1)>=my_piece) // meeting a higher value enemy...
          {danger=99; 
			//wpin+=10*(abs(met_piece1)-my_piece);  // bonus should already given....?
           if (abs(met_piece2)>my_piece)
              {wpin+=10*(abs(met_piece2)-my_piece);
               if (attack_b_min[sq_cd2]<b_k)
				    wpin+=10+abs(met_piece2);		       
	          }                
           else if (attack_b_min[sq_cd2]<b_k)
		        wpin+=10+abs(met_piece2);

          } 
       else {if (met_piece1 equal b_p) 
				 {//if ((my_piece equal w_r or my_piece equal w_q) and 
					 //(*gangart equal 10 or *gangart equal -10)) 
				    //goto c_dir_80;				
				 pinbonus=3;
				 }
		     else pinbonus=10; 
			 if (abs(met_piece2)>my_piece)  // less if we met a (blocked) enemy pawn
		       {wpin+=pinbonus*(abs(met_piece2)-my_piece);
                 if (attack_b_min[sq_cd2]<b_k)
				    wpin+=pinbonus+abs(met_piece2);
               } 
             else if (attack_b_min[sq_cd2]<b_k)
				    wpin+=pinbonus+abs(met_piece2);		       
	    	}
 	  }
	else  // we met a friendly piece
	  {if (met_piece1 equal w_p) 
		  {if ((my_piece equal w_r or my_piece equal w_q) and 
			   (*gangart equal 10 or *gangart equal -10)) 
		      goto c_dir_10;				
	       pinbonus=3;
	      }
	   else 
			{if ((met_piece1 equal w_q) or
                 (my_piece equal w_q and (met_piece1 equal w_r or met_piece1 equal w_b)) or   
                 (my_piece equal w_r and met_piece1 equal w_r)
                ) 
                goto c_dir_10;
             pinbonus=10;
		    }
       if (abs(met_piece2)>my_piece)  // less if we met a (blocked) friendly pawn
            {wpin+=pinbonus*(abs(met_piece2)-my_piece);
              if (attack_b_min[sq_cd2]<b_k)
				    wpin+=pinbonus+abs(met_piece2);		       
	    	}                
       else if (attack_b_min[sq_cd2]<b_k)
		       wpin+=pinbonus+abs(met_piece2);
      };

// go further to see if we meet the enemy k - or q........
c_dir_80:              
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) goto c_dir_80;
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; 
   if (sq[sq_cd2] equal b_k) wpin+=12; else if (sq[sq_cd2] equal b_q) wpin+=6;

   goto c_dir_10;
	
c_dir_90:

	if (danger<2) {if (danger equal 1) wpin-=50;
                   else                wpin-=150; 
	              }
   diff_mobility=mobility-gem_mobility;
   if (diff_mobility<2) mobility-=((2-diff_mobility)*2);
   }
}

void b_check_directions( char *gangart,  char ch1)
{
     char my_piece, met_piece1, met_big_piece1=0, met_piece2, attack_piece, defend_piece, sq_cd2; 
	int pinbonus, danger; 
    my_piece=sq[ch1]; gem_mobility=mobility;
	if (my_piece equal b_b) sum_centre-=(((centrum[ch1]-10)*2)/3);
	if (my_piece equal b_n) my_piece=b_b; // knight and bishop are considered equal
	attack_piece=attack_w_min[ch1];
    if (attack_piece equal w_n) attack_piece=w_b;  if (attack_piece equal 8) attack_piece=0;
	defend_piece=attack_b_min[ch1];
    if (defend_piece equal b_n) defend_piece=b_b;  if (defend_piece equal -8) defend_piece=0;


	if (attack_piece>=w_p)  // attacked
	    {if (defend_piece>b_p) danger=0; // not covered
		 else // covered
			{if (attack_piece>=abs(my_piece)) danger=99; else danger=0;}
	    }
	else danger=99; 

   {  char step_mode = *gangart;
c_dir_10:                    /* ny retning */
   if (*++gangart equal stop) goto c_dir_90; /* ikke flere retninger */
	sq_cd2=ch1; met_piece1=0; 

c_dir_20:                    /* et skridt mere i den givne retning */
   if ((int)sq_cd2 + (int)*gangart < a1 || (int)sq_cd2 + (int)*gangart > h8) goto c_dir_10;
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) 
		{if (met_piece1==0) b_mobility(sq_cd2, my_piece);
		 if (danger<2 and met_piece1==0)
             {attack_piece=attack_w_min[sq_cd2];
			  if (attack_piece equal 8) ++danger;
              else 
				 {if (attack_piece equal w_n) attack_piece=w_b;	
			      if (attack_piece>=abs(my_piece) and attack_b_min[sq_cd2]>=b_k) ++danger;
				 }
             } 
		 if (step_mode equal one_step) goto c_dir_10;
		 goto c_dir_20;
	    }
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; /* udenfor brættet */
   if (step_mode equal one_step) {
       if (sq[sq_cd2] >= w_p) b_mobility(sq_cd2, my_piece);
       goto c_dir_10;
   }


   if (met_piece1 equal 0)
      {met_piece1=sq[sq_cd2];
	   goto c_dir_20;};
   met_piece2=sq[sq_cd2];
   if (met_piece2<=w_p) goto c_dir_10; // white pawn and black pieces have no interest 
   if (met_piece2 equal w_n) met_piece2=w_b; // knight and bishop are considered equal            
   if (met_piece1 equal b_n) met_piece1=b_b; else if (met_piece1 equal w_n) met_piece1=w_b;


   if (met_piece1>=w_p) // we met an enemy...
	  {b_mobility(sq_cd2, my_piece);
		if (met_piece1>met_big_piece1) met_big_piece1=met_piece1;
		if (met_piece1>=abs(my_piece)) // meeting a higher value enemy...
          {danger=99;
			//wpin-=10*(met_piece1-abs(my_piece));  // bonus should already given....?
           if (met_piece2>abs(my_piece))
              {wpin-=10*(met_piece2-abs(my_piece));
               if (attack_w_min[sq_cd2]>w_k)
				    wpin-=10+met_piece2;		       
	          }                
           else if (attack_w_min[sq_cd2]>w_k)
		        wpin-=(10+met_piece2);

          } 
       else {if (met_piece1 equal w_p) 
				 {//if ((my_piece equal b_r or my_piece equal b_q) and 
					 //(*gangart equal 10 or *gangart equal -10)) 
				    //goto c_dir_80;				
				 pinbonus=3;
				 }
		     else pinbonus=10; 
			 if (met_piece2>abs(my_piece))  // less if we met a (blocked) enemy pawn
		       {wpin-=pinbonus*(met_piece2-abs(my_piece));
                 if (attack_w_min[sq_cd2]>w_k)
				    wpin-=(pinbonus+met_piece2);
               } 
             else if (attack_w_min[sq_cd2]>w_k)
				    wpin-=(pinbonus+met_piece2);		       
	    	}
 	  }
	else  // we met a friendly piece
	  {if (met_piece1 equal b_p) 
		  {if ((my_piece equal b_r or my_piece equal b_q) and 
			   (*gangart equal 10 or *gangart equal -10)) 
		      goto c_dir_10;				
	       pinbonus=3;
	      }
	   else 
			{if ((met_piece1 equal b_q) or
                 (my_piece equal b_q and (met_piece1 equal b_r or met_piece1 equal b_b)) or   
                 (my_piece equal b_r and met_piece1 equal b_r)
                ) 
                goto c_dir_10;
             pinbonus=10;
		    }
       if (met_piece2>abs(my_piece))  // less if we met a (blocked) friendly pawn
            {wpin-=pinbonus*(met_piece2-abs(my_piece));
              if (attack_w_min[sq_cd2]>w_k)
				    wpin-=(pinbonus+met_piece2);		       
	    	}                
       else if (attack_w_min[sq_cd2]>w_k)
		       wpin-=(pinbonus+met_piece2);
      };

// go further to see if we meet the enemy k - or q........
c_dir_80:              
   sq_cd2 += *gangart;
   if (sq[sq_cd2] equal sq_empty) goto c_dir_80;
   if (sq[sq_cd2] equal sq_illegal) goto c_dir_10; 
   if (sq[sq_cd2] equal w_k) wpin-=12; else if (sq[sq_cd2] equal w_q) wpin-=6;

   goto c_dir_10;
	
c_dir_90:

   if (danger<2) {

       if (danger equal 1) wpin+=50;
       else                wpin+=150; 
// piece is lost completely
// piece is lost, but the defender recaptures the attacker
// piece commits suicide against met_big_piece1
// piece move to an attacked square, where it can recapture the attacker
	}
   diff_mobility=gem_mobility-mobility;
   if (diff_mobility<2) mobility+=((2-diff_mobility)*2);
   }
}

void w_covered_and_uncovered_pieces( char wsq)
{ int uncovered=9, attacked=6;

    if (attack_w_min[wsq] > w_k) 
		{wcover-=uncovered;
         if (attack_b_min[wsq] >= b_k) 
			{/*if (ply equal last_ply and wh_bl equal black)               hmmmmmmmm
               wcover-=men_value[sq[wsq]]/3;
			 else*/ wcover-=men_value[sq[wsq]]/15;
            }     
	    }
     else 
		{if (attack_b_min[wsq] >= b_k)
			{wcover-=attacked; 
		     if (abs(attack_b_min[wsq])<sq[wsq])
			   {//if (ply equal last_ply and wh_bl equal black)             hmmmmmmmmmmmmmmm
			        wcover-=(men_value[sq[wsq]]-men_value[abs(attack_b_min[wsq])])/15;
                //else wcover-=(men_value[sq[wsq]]-men_value[abs(attack_b_min[wsq])])/3;
		       }
            };
        }
}

void b_covered_and_uncovered_pieces( char wsq)
{ int uncovered=9, attacked=6;

    if (attack_b_min[wsq] < b_k) 
		{wcover+=uncovered;
         if (attack_w_min[wsq] <= w_k) 
			{/*if (ply equal last_ply and wh_bl equal white)                   hmmmmmmmmmmmmmmmmm
               wcover+=men_value[abs(sq[wsq])]/3;
			 else*/ wcover+=men_value[abs(sq[wsq])]/15;
            }     
	    }
     else 
		{if (attack_w_min[wsq] <= w_k)
			{wcover+=attacked; 
		     if (attack_w_min[wsq]<abs(sq[wsq]))
			   {//if (ply equal last_ply and wh_bl equal white)                hmmmmmmmmmmmmmmmmmmmm
			         wcover+=(men_value[abs(sq[wsq])]-men_value[attack_w_min[wsq]])/15;
                //else wcover+=(men_value[abs(sq[wsq])]-men_value[attack_w_min[wsq]])/3;
		       }
            };
        }
}

int pins_and_uncovered_pieces()
{  char wsq; 

	wpin=0; wcover=0; mobility=0; mobility_free_sq=0;   

//	materiel_10_0=10;  // just a test; more errors with this 
    m100=materiel_10_0; 

	wsq=piliwn[0]; if (wsq equal 0) goto pin_w1;
    w_covered_and_uncovered_pieces(wsq); w_check_knight(knight, wsq);

    wsq=piliwn[1]; if (wsq equal 0) goto pin_w1;
    w_covered_and_uncovered_pieces(wsq); w_check_knight(knight, wsq);

pin_w1:
	wsq=piliwb[0]; if (wsq equal 0) goto pin_w2;
    w_covered_and_uncovered_pieces(wsq); w_check_directions(bishop, wsq);   

	wsq=piliwb[1]; if (wsq equal 0) goto pin_w2;
	w_covered_and_uncovered_pieces(wsq); w_check_directions(bishop, wsq);

pin_w2:
	wsq=piliwr[0]; if (wsq equal 0) goto pin_w3;
    w_covered_and_uncovered_pieces(wsq); w_check_directions(rook, wsq);

	wsq=piliwr[1]; if (wsq equal 0) goto pin_w3;
	w_covered_and_uncovered_pieces(wsq); w_check_directions(rook, wsq);

pin_w3:
	wsq=piliwq[0]; if (wsq equal 0) goto pin_b0;
    w_covered_and_uncovered_pieces(wsq); w_check_directions(queen, wsq);
	if (diff_mobility>4) mobility-=(diff_mobility*(20-materiel_10_0)/30); // reduced value for queen mobility 
	wsq=piliwq[1]; if (wsq equal 0) goto pin_b0;
    w_covered_and_uncovered_pieces(wsq); w_check_directions(queen, wsq);
	if (diff_mobility>4) mobility-=(diff_mobility*(20-materiel_10_0)/30); // reduced value for queen mobility 

pin_b0:
    wsq=pilibn[0]; if (wsq equal 0) goto pin_b1;
    b_covered_and_uncovered_pieces(wsq); b_check_knight(knight, wsq);

    wsq=pilibn[1]; if (wsq equal 0) goto pin_b1;
    b_covered_and_uncovered_pieces(wsq); b_check_knight(knight, wsq);

pin_b1:
    wsq=pilibb[0]; if (wsq equal 0) goto pin_b2;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(bishop, wsq);

    wsq=pilibb[1]; if (wsq equal 0) goto pin_b2;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(bishop, wsq);

pin_b2:
    wsq=pilibr[0]; if (wsq equal 0) goto pin_b3;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(rook, wsq);

    wsq=pilibr[1]; if (wsq equal 0) goto pin_b3;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(rook, wsq);

pin_b3:
    wsq=pilibq[0]; if (wsq equal 0) goto pin_b4;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(queen, wsq);
	if (diff_mobility>4) mobility+=(diff_mobility*(20-materiel_10_0)/30); // reduced value for queen mobility 
	wsq=pilibq[1]; if (wsq equal 0) goto pin_b4;
    b_covered_and_uncovered_pieces(wsq); b_check_directions(queen, wsq);
	if (diff_mobility>4) mobility+=(diff_mobility*(20-materiel_10_0)/30); // reduced value for queen mobility 

pin_b4:
  return ((wpin * P_near_enemy_K / 64)+(wcover * P_near_enemy_K / 32));
}


int vurdering()
{ int wmatply, bmatply, sum;
  int pnek, ekrow, eklin, prow, plin, difrow, diflin, wklin, bklin;
   char ply3check, maxpawngap, gap; 

   // dirty fix
  if (piliwq[1]>piliwq[0]) {piliwq[9]=piliwq[0]; piliwq[0]=piliwq[1]; piliwq[1]=piliwq[9]; piliwq[9]=0;}
  if (pilibq[1]>pilibq[0]) {pilibq[9]=pilibq[0]; pilibq[0]=pilibq[1]; pilibq[1]=pilibq[9]; pilibq[9]=0;} 

//       if (sq[c4]==w_q and attack_w_min[c3]==8)
//           {printf(" start-vurdering-WQ-c4 and c3 not covered"); shop();}
//  if (dotest>0) {attacknr=1; tjek_attack(); }
   

  if (tv_nodes equal tv_nodes_old and tv_nodes>0 and dotest==0)  {++count_here1; //if (magic equal 9)  
                                                                  return v_old;} // find1  
  tv_nodes_old=tv_nodes;  


  w_insufmat=false; b_insufmat=false;

  if (!variant) check_insufmat();
  sum_centre=0; vbonus=0; 

  wmatply=w_materiel[ply]; bmatply=b_materiel[ply];
  materiel_10_0=(wmatply+bmatply-two_kings)
                     / (startmateriel / 10);
  if (materiel_10_0>10) materiel_10_0=10; 

//  if (swhash==2 and materiel_10_0<4 and ply==1) swhash=77; // only full hash in the endgame

  v=(wmatply-bmatply); vurd_a=v; 
//  if (ply==last_ply) v+=prevalue_to_for_last_ply[move_pointer[ply_1]];


// what about hash if you only evaluate material?????????????????????????
//  if    (desperado==1 or full_evalu equal 0) 
//		    goto retur;
// 
//  if    (  bishoppair!=23 and 
//		   sel_vurd_done[ply]==1               // ?????????   already done....
//		) 
//		    goto retur; 
  if    (    bishoppair!=24 and 		 
		   ply>(first_sel_ply+ant_sel_ply)     // ?????????   checksearch....	
		) 
		    goto retur; 
//  if    (  bishoppair!=25 and iteration==2) no full_evalu test... 
//		    goto retur; 
 
  if (black_8>=opening_limit)
     {v+=opening(); vurd_a2=v; if (wrand>0) v+=random_move;
     }
  else vurd_a2=v; 
  vurd_b=v; 
  if (materiel_10_0>2) v+=king_safety()*(2*weightkingsaf+piliwq[11]+pilibq[11])*(materiel_10_0 - 2)/240; 
  else {wkingsaf=80; bkingsaf=-80;}
  vurd_c=v;
  
  //if (ply>=iteration)
     //v+=((mobilitet[iteration]-mobilitet[iteration-1]) *
             //sgn_wh_bl * wmobil / 8 * materiel_10_0 / 10 / 4);

  if (*(piliwb+11)>1)
     v+=bishoppair * (13 - abs(10-pilibp[11]-piliwp[11])) / 13;
  if (*(pilibb+11)>1)
     v-=bishoppair * (13 - abs(10-pilibp[11]-piliwp[11])) / 13;
  vurd_f=v;


//************************ start new things jn116 *******************************

// pins and pieces near enemy king


  if (P_near_enemy_K != 0)
    {pnek=0;
     ekrow=tabrow[sqbk];
     eklin=tablin[sqbk];
     if (piliwq[0]!=0)
        {prow=tabrow[piliwq[0]];
         plin=tablin[piliwq[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=3 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0 or difrow equal diflin)
            //pnek+=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek+=6; // almost pointing at the enemy king
        }
     if (piliwb[0]!=0)
        {prow=tabrow[piliwb[0]];
         plin=tablin[piliwb[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=(8 - difrow - diflin);  // get near enemy king
         //if (difrow equal diflin)
            //pnek+=18; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek+=9; // almost pointing at the enemy king
        }

     if (piliwb[1]!=0)
        {prow=tabrow[piliwb[1]];
         plin=tablin[piliwb[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=(8 - difrow - diflin);  // get near enemy king
         //if (difrow equal diflin)
            //pnek+=18; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek+=9; // almost pointing at the enemy king
        }
     if (piliwr[0]!=0)
        {prow=tabrow[piliwr[0]];
         plin=tablin[piliwr[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=2 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0)
            //pnek+=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek+=6; // almost pointing at the enemy king
        }
     if (piliwr[1]!=0)
        {prow=tabrow[piliwr[1]];
         plin=tablin[piliwr[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=2 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0)
            //pnek+=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek+=6; // almost pointing at the enemy king
        }
     if (piliwn[0]!=0 and nightrider_variant equal false)
        {prow=tabrow[piliwn[0]];
         plin=tablin[piliwn[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=4 * (8 - difrow - diflin);  // get near enemy king
        }
     if (piliwn[1]!=0 and nightrider_variant equal false)
        {prow=tabrow[piliwn[1]];
         plin=tablin[piliwn[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek+=4 * (8 - difrow - diflin);  // get near enemy king
        }



     ekrow=tabrow[sqwk];
     eklin=tablin[sqwk];
     if (pilibq[0]!=0)
        {prow=tabrow[pilibq[0]];
         plin=tablin[pilibq[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=3 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0 or difrow equal diflin)
            //pnek-=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek-=6; // almost pointing at the enemy king
        }
     if (pilibb[0]!=0)
        {prow=tabrow[pilibb[0]];
         plin=tablin[pilibb[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=(8 - difrow - diflin);  // get near enemy king
         //if (difrow equal diflin)
            //pnek-=18; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek-=9; // almost pointing at the enemy king
        }

     if (pilibb[1]!=0)
        {prow=tabrow[pilibb[1]];
         plin=tablin[pilibb[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=(8 - difrow - diflin);  // get near enemy king
         //if (difrow equal diflin)
            //pnek-=18; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek-=9; // almost pointing at the enemy king
        }
     if (pilibr[0]!=0)
        {prow=tabrow[pilibr[0]];
         plin=tablin[pilibr[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=2 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0)
            //pnek-=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek-=6; // almost pointing at the enemy king
        }
     if (pilibr[1]!=0)
        {prow=tabrow[pilibr[1]];
         plin=tablin[pilibr[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=2 * (8 - difrow - diflin);  // get near enemy king
         //if (difrow equal 0 or diflin equal 0)
            //pnek-=12; // pointing at the enemy king
         //else
            //if (difrow + diflin equal 1)
               //pnek-=6; // almost pointing at the enemy king
        }
     if (pilibn[0]!=0 and nightrider_variant equal false)
        {prow=tabrow[pilibn[0]];
         plin=tablin[pilibn[0]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=4 * (8 - difrow - diflin);  // get near enemy king
        }
     if (pilibn[1]!=0 and nightrider_variant equal false)
        {prow=tabrow[pilibn[1]];
         plin=tablin[pilibn[1]];
         difrow=abs(ekrow - prow);
         diflin=abs(eklin - plin);
         pnek-=4 * (8 - difrow - diflin);  // get near enemy king
        }

     
      v+= P_near_enemy_K * pnek * (3 + materiel_10_0) / 256; 


    }

	      vurd_d=v;

    pins_unco=pins_and_uncovered_pieces(); // does not give much if anything...
	if (pins_unco>10) pins_unco=10+((pins_unco-10)/2);
    if (pins_unco<-10) pins_unco=-10+((pins_unco+10)/2);
	v+=pins_unco;   // mange fejl 

  vurd_e=v;
    v+=(((mobility + (mobility_free_sq / 2))* wmobil) / 8);   // fejl i mange / pos 19 
 
  vurd_e2=v;

//  v+=centre[ply]*wcentr/8*materiel_10_0/10;  vurd_e=v;

    v+=((sum_centre*wcentr*materiel_10_0)/80);    // fejl i pos 8 m fl


vurd_f2=v;


//************************ end new things jn116 *******************************





////  if (p[ply].pawnchange equal true or materiel_10_0<5) 
      {
		//if ((wpawn equal 0) or
           //(magic equal 4 and
            //((wh_bl equal black and v+limitpawnscore<best_score[ply_1]) or
             //(wh_bl equal white and v-limitpawnscore>best_score[ply_1])
            //)
           //)                
          //)
          //goto keine_bewerte;
       v+=bewerte_stellung();      // fejl i mange 
      }
 keine_bewerte:

  vurd_h=v;




vrp1=0; vrp2=0; vrp3=0; vrp4=0; 
if (rook_placement != 0)   //        and ply>88)                      // disabled - mange fejl 
{ vrook=0;

  if (piliwr[0]!=0) {vrook_value(piliwr[0]); vrp1=vrook;} else vrp1=0;  
  if (piliwr[1]!=0) {vrook_value(piliwr[1]);  vrp2=vrook-vrp1;} else vrp2=0;  
  if (pilibr[0]!=0) {vrookblack_value(pilibr[0]);   vrp3=vrook-(vrp1+vrp2);} else vrp3=0;
  if (pilibr[1]!=0) {vrookblack_value(pilibr[1]);  vrp4=vrook-(vrp1+vrp2+vrp3);} else vrp4=0;
}
vrook=vrook*rook_placement/20; 
v+=vrook;


vurd_g=v;

if (rook_placement==0) goto no3paw;    // dirty; no weight for 3paw  

 // be carefull to give a piece for 3 pawns etc.; your pawns may be hunted...

  sum=((wmatply-(piliwp[11]*men_value[w_p]))-(bmatply-(pilibp[11]*men_value[w_p])));

  if (sum>400) sum=400; else if (sum<-400) sum=-400; 

  if      (sum>+250) v+=(sum*8*pilibp[11])/200;  // 250->200 ver 2.24
  else if (sum<-250) v+=(sum*8*piliwp[11])/200;

no3paw: 
  vurd_g2=v;
  
  if (rook_placement==0) goto noQope;    // dirty; no weight for noQope
  

  if (materiel_10_0>7) //                                      and ply>88)       // disabled
   // keep Q back in the early game - Qbackop
      {if (pilibq[11]==1) v+=((9-tabrow[pilibq[0]])*materiel_10_0)/3; 
	   if (piliwq[11]==1) v-=(tabrow[piliwq[0]]*materiel_10_0)/3;
	  }

noQope:
  vurd_i=v;
  
  if (rook_placement==0) goto noEndgame;    // dirty; no weight for bonus 

 // 
  
 
//  if (chess_variant !=shatranj) {              hmmmm  removed ver 2.24 - missing }
  
  if (king_centre != 0) //                            and ply>88)     // disabled 
   {wklin=tablin[sqwk]; bklin=tablin[sqbk]; 
    if (materiel_10_0<3) 
		{if (tablin[sqwk] != tablin[sqbk])  // keep kings near the pawnlines
         {maxpawngap=0; gap=0; 
		  if (wbauern[1]>0 or sbauern[1]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;		
		  if (wbauern[2]>0 or sbauern[2]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;
		  if (wbauern[3]>0 or sbauern[3]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;
		  if (wbauern[4]>0 or sbauern[4]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;				
		  if (wbauern[5]>0 or sbauern[5]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;				
		  if (wbauern[6]>0 or sbauern[6]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;				
		  if (wbauern[7]>0 or sbauern[7]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} else ++gap;				
		  if (wbauern[8]>0 or sbauern[8]>0) {if (maxpawngap<gap) maxpawngap=gap; gap=0;} 
		  else {++gap; if (maxpawngap<gap) maxpawngap=gap;}				
				
		  if ((wbauern[wklin]+sbauern[wklin])>0) v+=maxpawngap*2; 
		  if (wklin>1 and ((wbauern[wklin-1]+sbauern[wklin-1])>0)) v+=maxpawngap;
          if (wklin<8 and ((wbauern[wklin+1]+sbauern[wklin+1])>0)) v+=maxpawngap;  // halveret 16/4
          if ((wbauern[bklin]+sbauern[bklin])>0) v-=maxpawngap*2; 
		  if (bklin>1 and ((wbauern[bklin-1]+sbauern[bklin-1])>0)) v-=maxpawngap;
          if (bklin<8 and ((wbauern[bklin+1]+sbauern[bklin+1])>0)) v-=maxpawngap;			
		 }			
		}
////else 
//// {
     if (materiel_10_0>4) 
		{get_out=0; 
		 if (sqwk==h1 or sqwk==a1) v-=6;  // no need to use a move to get into the corner
		 if (sqbk==h8 or sqbk==a8) v+=6;  // no need to use a move to get into the corner			
		}          	
	 else get_out=4-materiel_10_0;
// keep kings away from the centre until the early endgame - 
// and bring the king into the centre in the endgame
//     v-=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*wklin)/2)/100;    dette giver fejl i timetest pos 2
//     v-=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*tabrow[sqwk])/2)/100;   endg=369!!
//     v+=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*bklin)/2)/100;
//     v+=king_centre*(7-(materiel_10_0+get_out))*abs((9-2*tabrow[sqbk])/2)/100;
//// }
   }
  
     if (materiel_10_0>6) 
           {v-=5*king_centrum[sqwk]; v+=5*king_centrum[sqbk];  }
     else
        if (materiel_10_0<6 and materiel_10_0>1) 
           {v+=5*king_centrum[sqwk]; v-=5*king_centrum[sqbk];  }
  
  
//  goto retur;
  
  
  
if (king_corner != 0) //                         and ply>88)  // fejl pos 15 / 19    // disabled 
     {
      if (wmatply-bmatply >= men_value[w_r])
       v+=(  (3 * (tablin[sqbk]) * (tablin[sqbk]) )  // get king into
            + (3 * (tabrow[sqbk]) * (tabrow[sqbk]) )  // the corner

            - (4 * abs(tablin[sqwk]-tablin[sqbk]) )   // attack with
            - (4 * abs(tabrow[sqwk]-tabrow[sqbk]) )   // the king
           );


//////////////////////////
     else
     
    
     if (bmatply-wmatply >= men_value[w_r])
        v-=(  (3 * (tablin[sqwk]) * (tablin[sqwk]))  // get king into
            + (3 * (tabrow[sqwk]) * (tabrow[sqwk]))  // the corner
            - (4 * abs(tablin[sqwk]-tablin[sqbk]) )   // attack with
            - (4 * abs(tabrow[sqwk]-tabrow[sqbk]) )   // the king
           );
    }
//findfejl:

// last pawn important if you are much behind....
  if      (wmatply>(bmatply+250) and pilibp[11]==0) v+=125;  
  else if (bmatply>(wmatply+250) and piliwp[11]==0) v-=125; 

// bishops on different colour
  if (piliwb[11]==1 and pilibb[11]==1 and square_colour(pilibb) != square_colour(piliwb))
     {if (piliwn[11]==0 and piliwr[11]==0 and piliwq[11]==0 and pilibr[11]==0 and pilibq[11]==0 and pilibn[11]==0)
          {     if (v>+160) v-=80;
           else if (v<-160) v+=80;        
           else v=v/2;
          }	
      else		
          {     if (v>+80) v-=40;
           else if (v<-80) v+=40;        
           else v=v/2;
          }			
     }

// Hard to win KR<>KRp
  if (piliwb[11]==0 and pilibb[11]==0 and piliwn[11]==0 and piliwr[11]==1 and piliwq[11]==0 
		and pilibr[11]==1 and pilibq[11]==0 and pilibn[11]==0 and ((pilibp[11]+piliwp[11])==1))
          {     if (v>+50) v-=50;
           else if (v<-50) v+=50;        
          }
 
// If you are much ahead trade off queens to avoid 3xrepeat
//  if (v>+230 and pilibq[11]==0) v+=60;  // ok? use kingsafety?
//  if (v<-230 and piliwq[11]==0) v-=60;  // ok?
 
  if (!variant) {
  if (piliwp[11]==0 and piliwq[11]==0)
     {if (piliwr[11]==0) 
         {if (piliwn[11]==1 and piliwb[11]==1 and pilibp[11]<3 and pilibr[11]==0 and pilibq[11]==0 and ((pilibn[11]+pilibb[11])<=1))
             v-=150; // hard to win KNB<>K(+N/B)(+p..)
          if (piliwn[11]==0 and piliwb[11]==2 and pilibp[11]<3 and pilibr[11]==0 and pilibq[11]==0 and ((pilibn[11]+pilibb[11])==1))
             v-=150; // hard to win KBB<>K+N/B)(+p..)
         }
      else   
        {if (piliwr[11]==1) 
         { 
          {if (piliwn[11]==0 and piliwb[11]==0 and pilibp[11]<2 and pilibr[11]==0 and pilibq[11]==0 and (pilibn[11]+pilibb[11])==1)
              v-=120; // hard to win KR<>KN(+p) or KR<>KB(+p)
         }
          {if ((piliwn[11]+piliwb[11])==1 and pilibp[11]<2 and pilibq[11]==0 and ((pilibr[11]+pilibn[11]+pilibb[11])==1))
              v-=250; // hard to win KRB<>K+R/B/N(+p) or KRN<>K+R/B/N(+p)
          }
         }
	    }
     }
  if (piliwp[11]==0 and piliwq[11]==1)
     {if (piliwr[11]==0 and 
          piliwn[11]==0 and piliwb[11]==0 and pilibp[11]<3 and pilibr[11]==1 and pilibq[11]==0 and pilibn[11]==0 and pilibb[11]==0)
             v-=150; // hard to win KQ<>KR(+p..)
      if (piliwr[11]==0 and 
          piliwn[11]==0 and piliwb[11]==0 and pilibp[11]<3 and pilibq[11]==0 and ((pilibr[11]+pilibn[11]+pilibb[11])==2))
             v-=120; // hard to win KQ<>K+2(R/B/N)(+p..)
     }


  if (pilibp[11]==0 and pilibq[11]==0)
     {if (pilibr[11]==0) 
         {if (pilibn[11]==1 and pilibb[11]==1 and piliwp[11]<3 and piliwr[11]==0 and piliwq[11]==0 and ((piliwn[11]+piliwb[11])<=1))
             v+=150; // hard to win KNB<>K(+N/B)(+p..)
          if (pilibn[11]==0 and pilibb[11]==2 and piliwp[11]<3 and piliwr[11]==0 and piliwq[11]==0 and ((piliwn[11]+piliwb[11])==1))
             v+=150; // hard to win KBB<>K+N/B(+p..)
         }
      else   
        {if (pilibr[11]==1) 
          { 
           {if (pilibn[11]==0 and pilibb[11]==0 and piliwp[11]<2 and piliwr[11]==0 and piliwq[11]==0 and (piliwn[11]+piliwb[11])==1)
               v+=120; // hard to win KR<>KN(+p) or KR<>KB(+p)
         }
           {if ((pilibn[11]+pilibb[11])==1 and piliwp[11]<2 and piliwq[11]==0 and ((piliwr[11]+piliwn[11]+piliwb[11])==1))
               v+=250; // hard to win KRB<>K+R/B/N(+p) or KRN<>K+R/B/N(+p)
           }
         }
	}
  }
  if (pilibp[11]==0 and pilibq[11]==1)
     {if (pilibr[11]==0 and 
          pilibn[11]==0 and pilibb[11]==0 and piliwp[11]<3 and piliwr[11]==1 and piliwq[11]==0 and piliwn[11]==0 and piliwb[11]==0)
             v+=150; // hard to win KQ<>KR(+p..)
      if (pilibr[11]==0 and 
          pilibn[11]==0 and pilibb[11]==0 and piliwp[11]<3 and piliwq[11]==0 and ((piliwr[11]+piliwn[11]+piliwb[11])==2))
             v+=120; //  win KQ<>K+2(R/B/N)(+p..)
     }


  if (pilibr[11]==0 and piliwr[11]==0 and pilibq[11]==0 and pilibn[11]==0 and pilibb[11]==0  
		  and piliwq[11]==0 and piliwn[11]==0 and piliwb[11]==0)
          if      (piliwp[11]>pilibp[11]) v+=70; // bonus for being ahead in the pawn-endgame...
          else if (piliwp[11]<pilibp[11]) v-=70; // ... also used to avoid these endgames. 
     
}  // end of !=variant 

noEndgame:
  vurd_j=v;

//  if (vbonus!=0)   {printf(" vbonus!=0 "); shop();}

  if (rook_placement==0) 
     goto noBonus;    // dirty; no weight for bonus 

// some bonus may be added


  if (abs(wmatply-bmatply) > 150)      // trade off when ahead in material
     vbonus+=((wmatply-bmatply)/10)*(10-materiel_10_0)/10;

  if ((vurd_e2-vurd_e)>20 and bkingsaf>-50)  // mobility and kingsafety (15,40-->20,50  16/4)
	{vbonus+=(vurd_e2-vurd_e)-20+(bkingsaf+50);
	 if ((vurd_f2-vurd_e2)>0) vbonus+=(vurd_f2-vurd_e2); // centre 
     if ((vurd_d-vurd_f)>0) vbonus+=(vurd_d-vurd_f); // near king	
	}

  if ((vurd_e2-vurd_e)<-20 and wkingsaf<50)  // mobility and kingsafety
	{vbonus+=(vurd_e2-vurd_e)+20-(50-wkingsaf);
	 if ((vurd_f2-vurd_e2)<0) vbonus+=(vurd_f2-vurd_e2); // centre 
     if ((vurd_d-vurd_f)<0) vbonus+=(vurd_d-vurd_f); // near king	
	}

 
  v+=vbonus; 
noBonus:  

if (rook_placement==0) goto retur;    // dirty; no weight for 3 checks in a row  

 // 
  if (ply>4 and dotest!=7) // 3 checks in a row indicates a draw is near...
	{ply3check=0;
	      if (king_in_check[ply]  ==true) ply3check=ply;
     else if (king_in_check[ply_1]==true) ply3check=ply_1;
	 if (ply3check>0 and king_in_check[ply3check-2]==true  and king_in_check[ply3check-4]==true
			and w_materiel[ply3check]==w_materiel[ply3check-4]
			and b_materiel[ply3check]==b_materiel[ply3check-4]
		)
         v=v/2;
    }  

retur:

  if      (b_insufmat equal true and v<draw_score) v=draw_score;
  else if (w_insufmat equal true and v>draw_score) v=draw_score;




// jn116
//if (magic>99)
//   {if (magic equal 100) v=vurd_e2 - vurd_e;                                // only mobility
//    if (magic equal 101) v=(vurd_a + vurd_b - vurd_a2);                     // material + random
//    if (magic equal 102) v=(vurd_a2);                                       //  + opening
//    if (magic equal 103) v=(vurd_a + vurd_b - vurd_a2) + vurd_c - vurd_b;   //  + king safety
//    if (magic equal 104) v=(vurd_a + vurd_b - vurd_a2) + vurd_e2 - vurd_e;  //  + mobility
//    if (magic equal 105) v=(vurd_a + vurd_b - vurd_a2) + vurd_f2 - vurd_e2; //  + centre
//    if (magic equal 106) v=(vurd_a + vurd_b - vurd_a2) + vurd_f - vurd_c;   //  + bishoppair
//    if (magic equal 107) v=(vurd_a + vurd_b - vurd_a2) + vurd_d - vurd_f;   //  + pieces near enemy king
//    if (magic equal 108) v=(vurd_a + vurd_b - vurd_a2) + vrook;             //  + rook 
//    if (magic equal 109) v=(vurd_a + vurd_b - vurd_a2) + vurd_g2 - vurd_g;  //  + piece for 3 pawns
//    if (magic equal 110) v=(vurd_a + vurd_b - vurd_a2) + vurd_i - vurd_g2;  //  + Q back in the opening
//    if (magic equal 111) v=(vurd_a + vurd_b - vurd_a2) + vurd_h - vurd_f2;  //  + pawnevaluation
//    if (magic equal 112) v=(vurd_a + vurd_b - vurd_a2) + vurd_j - vurd_i;   //  + king to centre / corner / last pawn
//    if (magic equal 113) v=(vurd_a + vurd_b - vurd_a2) + vurd_e - vurd_d;   //  + pins and uncovered pieces
//
//   }






  vu=v;  //???                     gem_vurd=v;


   if (dummy_search != true and tv_nodes<-1)
	{//printf("\n%d %d %d %d ", 40+iteration, best_score[0], 666666, tv_nodes);
       printf(" %d %d",ply+1, v);
		if (v equal -413 or v equal -313) {
        printf(" %d %d %d %d %d %d %d %d %d %d ", king_centre, materiel_10_0, sqwk, sqbk, wmatply, bmatply, piliwp[11], pilibp[11], w_r, men_value[w_r]); 
		printf("(%d %d %d %d %d %d %d %d %d ", vurd_a, vurd_a2, vurd_b, vurd_c, vurd_f, vurd_d, vurd_e, vurd_e2, vurd_f2);
		printf(" %d %d %d %d %d)", vurd_g, vurd_g2, vurd_h, vurd_i, vurd_j);   }
	}
  if (dotest==77 and tv_nodes<22 and tv_nodes>17) 
   //(tv_nodes==859941 or tv_nodes==859664 or tv_nodes==859665))  
      { printf(" 777777VURD:nodes=%.0f v-old=%d  v=%d", tv_nodes, v_old, v);
      printf(" mat=%d opn=%d rnd=%d saf=%d %d bhp=%d nearK=%d pin/cov=%d ", vurd_a, vurd_a2-vurd_a, vurd_b-vurd_a2, wkingsaf, bkingsaf, vurd_f-vurd_c, vurd_d-vurd_f, vurd_e-vurd_d);
	   printf(" mob=%d cen=%d rook=%d 3paw=%d exch=%d pawn=%d king=%d ", vurd_e2-vurd_e, vurd_f2-vurd_e2, vrook, vurd_g2-vurd_g, vurd_i-vurd_g2, vurd_h-vurd_f2, vurd_j-vurd_i);
      printf(" a=%d a2=%d b=%d wsaf=%d bsaf=%d f=%d c=%d d=%d e=%d", vurd_a, vurd_a2, vurd_b, wkingsaf, bkingsaf, vurd_f, vurd_c, vurd_d, vurd_e);
	   printf(" e2=%d f2=%d vrook=%d g2=%d g=%d i=%d h=%d j=%d vbonus=%d v=%d", vurd_e2, vurd_f2, vrook, vurd_g2, vurd_g, vurd_i, vurd_h, vurd_j, vbonus, v);
 
      shop();   

 	}
  v_old=v;
  return v;
}

 
 char msmoves()
{  if (ply equal 0)                return 125;
   if (mate_sch_pos[ply]<       2) return 0;
   if (mate_sch_pos[ply]<mslim[1]) return 1;
   if (mate_sch_pos[ply]<mslim[2]) return 2;
   if (mate_sch_pos[ply]<mslim[3]) return 4;
   if (mate_sch_pos[ply]<mslim[4]) return 8;
   return 125;
}

void is_w_piece_quiet( char piecesquare)        
{    
	if (attack_b_min[piecesquare]>=b_k)
        {if (attack_w_min[piecesquare]>w_k or
               ((men_value[0-attack_b_min[piecesquare]]
                 - men_value[     sq[piecesquare]])<-80)
            )
                quiet=false;
		 else if (find_SEE_value(piecesquare)>80)
                quiet=false;
        }
}

void new_is_w_piece_quiet( char piecesquare)        
{


     if (attack_b_min[piecesquare]>=b_k)  // is piece attacked 
        {if (attack_w_min[piecesquare]<=w_k) // piece covered
		     {
			  if (men_value[0-attack_b_min[piecesquare]] >=
                   (80 + men_value[sq[piecesquare]] + men_value[attack_w_min[piecesquare]]
					)
				 )
				  quiet=true; // piece attacked, but ok covered 
			  else 	if (find_SEE_value(piecesquare)>80) quiet=false; 
             }
		 else {if (attack_b_min[piecesquare]==b_n or attack_b_min[piecesquare]==b_k  // piece not covered from behind 
				or
                         (men_value[0-attack_b_min[piecesquare]] <
                              (men_value[sq[piecesquare]] - 80 //+ men_value[attack_w_min[piecesquare]]
					          )				
				         )				
				)
			   	quiet=false; 
			   else if (find_SEE_value(piecesquare)>80) quiet=false;
			// hurtigere bare at kigge bagud... hmmmmmm
              }
   	    }
     else quiet=true; // piece not attacked

}

void is_b_piece_quiet( char piecesquare)
{    
	if (attack_w_min[piecesquare]<=w_k)
        {if (attack_b_min[piecesquare]<b_k or
               ((men_value[     attack_w_min[piecesquare]]
                 - men_value[0-sq[piecesquare]])<-80)
            )
                quiet=false;
		 else if (find_SEE_value(piecesquare)>80)
                quiet=false;
        }

}

void new_is_b_piece_quiet( char piecesquare)
{

     if (attack_w_min[piecesquare]<=w_k)  // is piece attacked 
        {if (attack_b_min[piecesquare]>=b_k) // piece covered       UKENDT
		     {
			  if (men_value[attack_w_min[piecesquare]] >=
                   (80 + men_value[0-sq[piecesquare]] + men_value[0-attack_b_min[piecesquare]] // UKENDT
					)
				 )
				  quiet=true; // piece attacked, but ok covered 
			  else	if (find_SEE_value(piecesquare)>80) quiet=false; 
             }
		 else {if (attack_w_min[piecesquare]==w_n or attack_w_min[piecesquare]==w_k  // piece not covered from behind 
				or
                         (men_value[attack_w_min[piecesquare]] <
                              (men_value[0-sq[piecesquare]] - 80 //+ men_value[attack_b_min[piecesquare]]
					          )				
				         )				
				)
			   	quiet=false; 
			   else if (find_SEE_value(piecesquare)>80) quiet=false;
              }
   	    }
     else quiet=true; // piece not attacked
}

 void check_pili()
{   char x, xx, gem; 




if (sqwk<a1 or sqwk>h8 or sq[sqwk]!=w_k)
			          {printf("fejl w_k %d %d", sqwk, sq[sqwk]); shop();}
					 else sq[sqwk]=sq[sqwk]+50;			          
if (sqbk<a1 or sqbk>h8 or sq[sqbk]!=b_k)
			          {printf("fejl b_k %d %d", sqbk, sq[sqbk]); shop();}
					 else sq[sqbk]=sq[sqbk]+50;	

          for (x=0; piliwq[x]!=0  ; ++x)
              {xx=piliwq[x];
			   if (xx==0)
			      {if (piliwq[11]!=x)
			          {printf("piliwq[11]!=x %d %d",piliwq[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("piliwq xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=w_q)
			          {printf("sq[xx]!=w_q %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; piliwr[x]!=0  ; ++x) // better order...
              {xx=piliwr[x];
			   if (xx==0)
			      {if (piliwr[11]!=x)
			          {printf("piliwr[11]!=x %d %d",piliwr[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("piliwr xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=w_r)
			          {printf("sq[xx]!=w_r %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; piliwb[x]!=0  ; ++x)
              {xx=piliwb[x];
			   if (xx==0)
			      {if (piliwb[11]!=x)
			          {printf("piliwb[11]!=x %d %d",piliwb[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("piliwb xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=w_b)
			          {printf("sq[xx]!=w_b %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; piliwn[x]!=0  ; ++x)
              {xx=piliwn[x];
			   if (xx==0)
			      {if (piliwn[11]!=x)
			          {printf("piliwn[11]!=x %d %d",piliwn[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("piliwn xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=w_n)
			          {printf("sq[xx]!=w_n %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; piliwp[x]!=0  ; ++x)
              {xx=piliwp[x];
			   if (xx==0)
			      {if (piliwp[11]!=x)
			          {printf("piliwp[11]!=x %d %d",piliwp[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("piliwp xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=w_p)
			          {printf("sq[xx]!=w_p %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }


          for (x=0; pilibq[x]!=0  ; ++x)
              {xx=pilibq[x];
			   if (xx==0)
			      {if (pilibq[11]!=x)
			          {printf("pilibq[11]!=x %d %d",pilibq[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("pilibq xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=b_q)
			          {printf("sq[xx]!=b_q %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; pilibr[x]!=0  ; ++x) // better order...
              {xx=pilibr[x];
			   if (xx==0)
			      {if (pilibr[11]!=x)
			          {printf("pilibr[11]!=x %d %d",pilibr[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("pilibr xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=b_r)
			          {printf("sq[xx]!=b_r %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; pilibb[x]!=0 ; ++x)
              {xx=pilibb[x];
			   if (xx==0)
			      {if (pilibb[11]!=x)
			          {printf("pilibb[11]!=x %d %d",pilibb[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("pilibb xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=b_b)
			          {printf("sq[xx]!=b_b %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; pilibn[x]!=0  ; ++x)
              {xx=pilibn[x];
			   if (xx==0)
			      {if (pilibn[11]!=x)
			          {printf("pilibn[11]!=x %d %d",pilibn[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("pilibn xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=b_n)
			          {printf("sq[xx]!=b_n %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }
          for (x=0; pilibp[x]!=0  ; ++x)
              {xx=pilibp[x];
			   if (xx==0)
			      {if (pilibp[11]!=x)
			          {printf("pilibp[11]!=x %d %d",pilibp[11], x); shop();}
				   
				  }
			   else {if (xx<a1 or xx>h8)
			          {printf("pilibp xx<a1 or xx>h8 %d", xx); shop();}
					 if (sq[xx]!=b_p)
			          {printf("sq[xx]!=b_p %d %d", xx, sq[xx]); shop();}
					 else sq[xx]=sq[xx]+50;					
			        }
			  }              
			  
			  
           for (xx=a1; xx<=h8  ; ++xx)
              { if (sq[xx]!=sq_empty and sq[xx]!=sq_illegal and sq[xx]<20)
			          {printf("sq[xx] ekstra brik (%d) %d %d", pilizzz, xx, sq[xx]); shop();}
			    else if (sq[xx]!=sq_empty and sq[xx]!=sq_illegal)
				         sq[xx]=sq[xx]-50;			  
					  
					  }              
      
} 


 char quiet_position()
{   char x, gem; 
   if (quiet==false) return quiet;             
   quiet=true; 
   if (wh_bl equal white)
         {

if (dotest==1) {
          for (x=0; piliwq[x]!=0 and quiet==true; ++x)
              {is_w_piece_quiet(piliwq[x]);}
          for (x=0; piliwr[x]!=0 and quiet==true; ++x) // better order...
              {is_w_piece_quiet(piliwr[x]);}
          for (x=0; piliwb[x]!=0 and quiet==true; ++x)
              {is_w_piece_quiet(piliwb[x]);}
          for (x=0; piliwn[x]!=0 and quiet==true; ++x)
              {is_w_piece_quiet(piliwn[x]);}

          gem=quiet; quiet=true;
               }


          for (x=0; piliwq[x]!=0 and quiet==true; ++x)
              {new_is_w_piece_quiet(piliwq[x]);}
          for (x=0; piliwr[x]!=0 and quiet==true; ++x) // better order...
              {new_is_w_piece_quiet(piliwr[x]);}
          for (x=0; piliwb[x]!=0 and quiet==true; ++x)
              {new_is_w_piece_quiet(piliwb[x]);}
          for (x=0; piliwn[x]!=0 and quiet==true; ++x)
              {new_is_w_piece_quiet(piliwn[x]);}

//          for (x=0; piliwp[x]!=0 and quiet==true; ++x)   scorer bedre uden dette
//              {is_w_piece_quiet(piliwp[x]);}

if (dotest==2) {
   if (gem!=quiet)
		{
			//quiet=true;
			//new_is_w_piece_quiet(b5);
			//if (quiet==true) printf(" new quiet is true at b5 ");
			//quiet=true;
			//is_w_piece_quiet(b5);
			//if (quiet==true) printf(" old quiet is true at b5 ");
			//printf(" attack_w_min[b5]=%d", attack_w_min[b5]);
			//printf(" attack_b_min[b5]=%d", attack_b_min[b5]);
				printf(" gem(OLD)=%d quiet=%d (1=true)", gem, quiet);
          //for (x=a1; x<=h8; ++x)
              //{if (sq[x]!=sq_illegal)
					//{
					//printf("\n sq="); print_a1_h8(&x);
					//printf(" piece=%d", sq[x]);
					//printf(" attack_w_min=%d", attack_w_min[x]);
					//printf(" attack_b_min=%d", attack_b_min[x]);
					//}
				
				//}
            shop();  
        }
               }




		if (quiet==false) goto qw7;

        if (bishoppair==15) goto qw7;
		   
		x=move_to[ply_1][ move_pointer[ply_1]];

		if (x>h8) {quiet=false; goto qw7;}  // never happens here......
		if (sq[x]!=b_p) goto qw4;
		if (x<=h2) {quiet=false; goto qw7;}

qw2: 
		x-=10;
        if (sq[x]==w_p or sq[x+1]==w_p or sq[x-1]==w_p) goto qw4;
		if (x<=h2) {quiet=false; goto qw7;}
        goto qw2;

qw4:
        if (bishoppair==14) goto qw7;
        if (ply<3) goto qw7;		   
		x=move_to[ply_1 - 2][ move_pointer[ply_1 - 2]];

		if (x>h8) goto qw6;  // never happens here......
		if (sq[x]!=b_p) goto qw6;
		if (x<=h2) {quiet=false; goto qw7;}

qw5: 
		x-=10;
        if (sq[x]==w_p or sq[x+1]==w_p or sq[x-1]==w_p) goto qw6;
		if (x<=h2) {quiet=false; goto qw7;}
        goto qw5;

qw6:
//        if (bishoppair==14) goto qb7;
        if (ply<5) goto qw7;		   
		x=move_to[ply_1 - 4][ move_pointer[ply_1 - 4]];
		if (x>h8) goto qw7;  // never happens here......
		if (x>h2 or sq[x]!=b_p or sq[x-10]!=sq_empty or attack_w_min[x-10]>w_k) goto qw7;
		quiet=false; 

qw7:

          return quiet;


          //x=a2;    // looking for passed pawns        hmmmm faster using pili......
//qw1:
          //if (sq[x]==b_p) return false;
          //if (x<h2) {++x; goto qw1;}

          //x=a3;
//qw2:
          //if (sq[x]==b_p and sq[x-9]!=w_p  and sq[x-10]!=w_p and sq[x-11]!=w_p) return false;
          //if (x<h3) {++x; goto qw2;}
         }
   else
         {
          for (x=0; pilibq[x]!=0 and quiet==true; ++x)
              {new_is_b_piece_quiet(pilibq[x]);}
          for (x=0; pilibr[x]!=0 and quiet==true; ++x) // better order...
              {new_is_b_piece_quiet(pilibr[x]);}
          for (x=0; pilibb[x]!=0 and quiet==true; ++x)
              {new_is_b_piece_quiet(pilibb[x]);}
          for (x=0; pilibn[x]!=0 and quiet==true; ++x)
              {new_is_b_piece_quiet(pilibn[x]);}

//          for (x=0; pilibp[x]!=0 and quiet==true; ++x)
//              {is_b_piece_quiet(pilibp[x]);}

	   	if (quiet==false) goto qb7;

//        if (bishoppair==16)
//		   {if (sq[a5]==w_p or sq[a6]==w_p or sq[a7]==w_p) {quiet=false; goto qb7;}
//		   }
        if (bishoppair==15) goto qb7;
		   
		x=move_to[ply_1][ move_pointer[ply_1]];

		if (x>h8) {quiet=false; goto qb7;}  // never happens here......
		if (sq[x]!=w_p) goto qb4;
		if (x>=a7) {quiet=false; goto qb7;}

qb2: 
		x+=10;
        if (sq[x]==b_p or sq[x+1]==b_p or sq[x-1]==b_p) goto qb4;
		if (x>=a7) {quiet=false; goto qb7;}
        goto qb2;

qb4:
        if (bishoppair==14) goto qb7;
        if (ply<3) goto qb7;		   
		x=move_to[ply_1 - 2][ move_pointer[ply_1 - 2]];

		if (x>h8) goto qb6;  // never happens here......
		if (sq[x]!=w_p) goto qb6;
		if (x>=a7) {quiet=false; goto qb7;}

qb5: 
		x+=10;
        if (sq[x]==b_p or sq[x+1]==b_p or sq[x-1]==b_p) goto qb6;
		if (x>=a7) {quiet=false; goto qb7;}
        goto qb5;

qb6:
//        if (bishoppair==14) goto qb7;
        if (ply<5) goto qb7;		   
		x=move_to[ply_1 - 4][ move_pointer[ply_1 - 4]];
		if (x>h8) goto qb7;  // never happens here......
		if (x<a7 or sq[x]!=w_p or sq[x+10]!=sq_empty or attack_b_min[x+10]<b_k) goto qb7;
		quiet=false; 

qb7:
          return quiet;


          //x=a7;    // looking for passed pawns   hmmmm faster using pili......
//qb1:
          //if (sq[x]==w_p) return false;
          //if (x<h7) {++x; goto qb1;}

          //x=a6;
//qb2:
          //if (sq[x]==w_p and sq[x+9]!=b_p and sq[x+10]!=b_p and sq[x+11]!=b_p) return false;
          //if (x<h6) {++x; goto qb2;}
         }



//   if (quiet equal false and magic != 6)
//      sel_side[ply]*= -1; // does not work as it should........

//   return quiet;
}

long unsigned int find_hash_id( int x)
{   int x2;
   if (x>=0) return p[x].hash_id;
   x2=game_pointer+x;
   if (x2>=0) return game_id[x2]; else return 0;
}

long unsigned int find_hash_idx( int x)
{   int x2;
   if (x>=0) return p[x].hash_idx;
   x2=game_pointer+x;
   if (x2>=0) return game_idx[x2]; else return 0;
}

long unsigned int find_hash_idx2( int x)
{   int x2;
   if (x>=0) return p[x].hash_idx2;
   x2=game_pointer+x;
   if (x2>=0) return game_idx2[x2]; else return 0;
}


int rooksquare_mate()
{       
    if (variant) {
                 
        if (sq[a8]>=w_p or 
            sq[h8]>=w_p or 
            sq[a1]<=b_p or 
            sq[h1]<=b_p)
      return true; 
      else return false;
}
return true;
}



int extinct_mate()
{  
    
    if (variant && var_extinct) {
                
        if (piliwn[11]==0 or pilibn[11]==0 or 
            piliwb[11]==0 or pilibb[11]==0 or
            piliwq[11]==0 or pilibq[11]==0 or 
            piliwr[11]==0 or pilibr[11]==0 or
            piliwp[11]==0 or pilibp[11]==0)
            return true; 
            else 
            return false;
}
return true;
}

int repeat_position()
{   int x=ply-4;
 r_p:
   if (x<ply-p[ply].draw50) return false;
   if (    find_hash_id(x)  equal uli_sletigen
       and find_hash_idx(x) equal uli_sletigenx
              and find_hash_idx2(x) equal uli_sletigenx2
      )
       return true;
   x-=2; goto r_p;
}


void screen_hash_read()
{ 
//if (printhash equal 1) 
	{   printf("\n (H-read: %12d m=", uli_id_index);
        print_a1_h8(&hash.hash_fr); print_a1_h8(&hash.hash_to);   	
		printf(" %d %d %d %d %d)",hash.hash_score, hash.hash_mpc, hash.hash_depth, hash.hash_ply, hash.hash_score_final);
        printf("(%12d %12d)", hash.hash_id, hash.hash_idx);
	}
}


void screen_hash_write()
{ 
//if (printhash equal 1) 
	{   printf("\n (H-write: %12d m=", uli_id_index);
        print_a1_h8(&hash.hash_fr); print_a1_h8(&hash.hash_to);   	
		printf(" %d %d %d %d %d)",hash.hash_score, hash.hash_mpc, hash.hash_depth, hash.hash_ply, hash.hash_score_final);
        printf("(%12d %12d)", hash.hash_id, hash.hash_idx);
	}
}



void print_hash_read()
{ char ch2, ch3;

if (printhash equal 1) 
	{   fprintf(fp," (H-read: %12d m=", uli_id_index); 	
		sq120_to_koordinat(&hash.hash_fr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&hash.hash_to, &ch2, &ch3);
         fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
		fprintf(fp," %d %d %d %d %d)",hash.hash_score, hash.hash_mpc, hash.hash_depth, hash.hash_ply, hash.hash_score_final);
//           fprintf(fp,"(%12d %12d)", hash.hash_id, hash.hash_idx);
	}
}

void print_hash_write()
{ char ch2, ch3;

if (printhash equal 1) 
	{   fprintf(fp," (H-write: %12d m=", uli_id_index); 	
		sq120_to_koordinat(&hash.hash_fr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&hash.hash_to, &ch2, &ch3);
         fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
		fprintf(fp," %d %d %d %d %d)",hash.hash_score, hash.hash_mpc, hash.hash_depth, hash.hash_ply, hash.hash_score_final);
//        fprintf(fp,"(%12d %12d)", hash.hash_id, hash.hash_idx); 
    }
}

int hashmove_is_wrong( char fr,  char to)
{ char dir, absman, absdir, wsq;
 if (sq[fr]>=w_p and sq[to]>=w_p) return true;  
 if (sq[fr]<=b_p and sq[to]<=b_p) return true; 
 dir=tab_dir[fr][to];
 if (dir==0) return true; 
 absman=abs(sq[fr]);
 if (chess_variant == shatranj) {
     if (absman == w_q) {
         int d = (int)to - (int)fr;
         return !(d == 9 || d == -9 || d == 11 || d == -11);
     }
     if (absman == w_b) {
         int d = (int)to - (int)fr;
         return !(d == 18 || d == -18 || d == 22 || d == -22);
     }
 }
 if (dir==21)
    {if (absman==w_n) return false; else return true;}
 if (absman==w_k)
    {if (fr+dir==to) return false; else return true;}
 absdir=abs(dir); 
 if (absman==w_r and (absdir==9 or absdir==11)) return true;
 if (absman==w_b and (absdir==10 or absdir==1)) return true;
 if (sq[fr]==w_p)
		{if (dir<9 or dir>11) return true;
		 if (fr<a2 or fr>h7) return true;
		 if (dir==10)
             {if (sq[fr+10]!=sq_empty) return true;
			  if (to-fr==10) return false;
              if (to-fr!=20 or sq[to]!=sq_empty or fr>h2) return true;
			  return false;
			 }
		 if (fr+dir==to) return false; else return true; 
		}
 if (sq[fr]==b_p)
		{if (dir<-11 or dir>-9) return true;
		 if (fr<a2 or fr>h7) return true;
		 if (dir==-10)
             {if (sq[fr-10]!=sq_empty) return true;
			  if (to-fr==-10) return false;
              if (to-fr!=-20 or sq[to]!=sq_empty or fr<a7) return true;
			  return false;
			 }
		 if (fr+dir==to) return false; else return true; 
		}
wsq=fr;
here:
wsq+=dir;
if (wsq==to) return false;
if (sq[wsq]!=sq_empty) return true;
goto here;
}

void make_move( char *zfr,  char *zto, int hop_ud)
  {
    char fr, to, fr_before, to_before, to_9_10_11, promote_piece, rr, ch2, ch3; //, xx, xxxy;
    char promotion, work_ep, fr_li, to_li, errorsw; // gem_sel_side,
   int man, vurd,  huskselply  , gem,  r, wvalue;   // , mobili jub,
//   int x; //,	int wsd;    
//	unsigned long int   zuli_id, zuli_idx;  
//    char x1, x2, x3, x4, 
		char chx, chy;             
//  zuli_id=0; zuli_idx=0;


   if (analyze_on==true and iteration>2)                 discztrace = 0;    // winboard analyze
  

   fr=*zfr; to=*zto; plus3=0;

   if (dummy_search != true and tv_nodes<-1)
	{//printf("\n%d %d %d %d ", 40+iteration, best_score[0], 666666, tv_nodes);
       printf(" %d",ply+1);
       print_a1_h8(&fr); print_a1_h8(&to); 

	}

   if (dotest==2 and tv_nodes>38744)
	{  printf("   lastply=%d,ply=%d,move=", last_ply, ply+1);
       print_a1_h8(&fr); print_a1_h8(&to); shop(); 
	}
   if (dotest==1)
 	 {pilizzz=1; check_pili();
	  if (ply>30)
     	{  printf("   ply>30 ");
           shop(); 
	    }
	 } 

   if (dotest==2 and move_fr[ply][move_pointer[ply]]!=stop)           // this happens 
	{  printf("   move_fr[ply][move_pointer[ply]]!=stop");  shop(); 
	}

   if (dotest==1 and (
       	(intern==white and ply % 2 == 0 and sq[fr]<=b_p) or
		(intern==black and ply % 2 == 0 and sq[fr]>=w_p) or
        (intern==white and ply % 2 == 1 and sq[fr]>=w_p) or
		(intern==black and ply % 2 == 1 and sq[fr]<=b_p)
			         )
	  )
	{  printf("   wrong colour piece at this ply - move=");  
	   print_a1_h8(&fr); print_a1_h8(&to); 	shop(); 



//if (fr==f8 and to==g8 and ply<6) {
   //printf("\n F8 to G8 is wrong "); 
   //shooooop(); 
//	                }
if (sq[h8+1]!=sq_illegal) {
   printf("\n sq[h8+1]!=sq_illegal "); 
   shop(); 
	                }
if (sq[g8+10]!=sq_illegal) {
   printf("\n sq[g8+10]!=sq_illegal :%d", sq[g8+10]); 
   shop(); 
	                }
	}
if (fr<a1 or fr>h8) {
   printf("\n fr-is-wrong:%d nodes=%.0f ", fr, tv_nodes); 
   shop(); 
		  happens[0]='F';
	                }

//if (iteration==6 and best_move_fr[0]==f1 and best_move_to[0]==e1) 
		//{printf("pl##01##"); print_line();
		 //printf("\n nodes=%.0f ", tv_nodes); 
		 //press_any_key_to_continue();
        //}

   ++ply; ++ply_1;
   
   score78[ply]=31000;

   if (ply>last_ply and dotest>0)
           {printf(" ////ply>last_ply "); shop();} 
   
   
   if (ply<25) ++tv_depth[ply]; else ++tv_depth[24];
   best_move_fr[ply]=1; best_move_to[ply]=1; scoretohash=31111; 

   sel_delay[ply]=sel_delay[ply_1];  // seldelay part 4
   LMR[ply]=LMR[ply_1];

   materiel_10_0=(w_materiel[ply_1]+b_materiel[ply_1]-two_kings)
                     / (startmateriel / 10);
//  if (materiel_10_0>10) materiel_10_0=10;

   if (ply>1)
      {
       if  (best_score[ply-2] equal start_best_score[ply-2])
            best_score[ply]=start_best_score[ply];
       else best_score[ply]=best_score[ply-2];
      }
   else     {best_score[1]=start_best_score[1];
  // ud 8/10 if (iteration equal last_iteration) // not the optimal way...
		     if (hop_ud==false) //(mainline_out_ply_zero==false) 
			    searched_to_move=move_pointer[0]+1;
             if (wrand==0)  random_move=0;
             else  {if (black_8 equal 8) r=4; else r=8;
                    random_move=( (black_8 *   ((my_random() % 13) - 6)   )    / r)
                                   * wrand / 8;
                    if (black_8 < 6) random_move=0;
		           }
             if    (materiel_10_0>3 and iteration>3 and 
            			((intern==white and best_score[0]<-250 and best_score[0]>intmin100) or
                         (intern==black and best_score[0]>+250 and best_score[0]<intmax100)
	                    )
                   ) 
                 {desperado=1;}
             if (move_pointer[0]==0) sel_delay[1]+=50; // 'singular extension' - seldelay part 5  
		     else                    sel_delay[1]+=25;

            }


//if (magic==45)
   {if (iteration==66 and (// can be disabled by 66     find1 
   
//            (tv_nodes>56000 and tv_nodes<56700) //or   (tv_nodes>96700 and tv_nodes<96900)   
     
				                    (move_fr[0][move_pointer[0]]==b8 and 
				                     move_to[0][move_pointer[0]]==c7
//                                    ) or
//			                    (move_fr[0][move_pointer[0]]==h2 and 
//			                     move_to[0][move_pointer[0]]==h3 				                     
////				                     
////				                     
//                                     and 
//                                     move_fr[1][move_pointer[1]]==d7 and 
//				                     move_to[1][move_pointer[1]]==d6 
 				                    )
	                     )
       )
      {discztrace=22; dtnodes=1;}       
//	else discztrace=0;       // else skal med når koden er aktiv - ellers væk!     50000  
   }
 
//if (dtnodes>0) ++dtnodes;   
//if (dtnodes>5000) discztrace=22; 
//if (tv_nodes>6300) discztrace=22;

//if (tv_nodes>2100000 and tv_nodes<7699000) discztrace=22; else discztrace=0;    

    if (discztrace>0 and ply<=discztrace)
       
       

       {if (ply equal 1) fprintf(fp,"\nNODES=%8.0f    ", tv_nodes);
		if (ply equal 2) fprintf(fp," // "); // makes moves at ply 2 easier to find 
		fprintf(fp,"\n");
		if (is_this_a_sel_ply[ply_1]==0) 
			{if (first_sel_ply==ply_1) fprintf(fp,"s");
				else fprintf(fp," ");
		    }
        else 
			{if (first_sel_ply==ply_1) fprintf(fp,"$");
				else fprintf(fp,"S");
		    }  
//		if (mms[4]==20) fprintf(fp,"tyve"); else fprintf(fp,"    ");
        fprintf(fp," %d %d ", sel_delay[ply], qdynamic);              
		if (ply>1) fprintf(fp,"  ");  
		if (ply>2) fprintf(fp," :");		
		if (ply>3) fprintf(fp,"  ");
		if (ply>4) fprintf(fp," :");
		if (ply>5) fprintf(fp,"  ");
		if (ply>6) fprintf(fp," :");
		if (ply>7) fprintf(fp,"  ");
		if (ply>8) fprintf(fp," :");
		if (ply>9) fprintf(fp,"  ");		
				

         sq120_to_koordinat(&fr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&to, &ch2, &ch3);
         fprintf(fp,"%1c%1c[%d]",'a' - 1 + ch2, '0' + ch3, ply);
		 if (abs(move_value[ply_1] [move_pointer[ply_1]])>19999) fprintf(fp,",H!");
         fprintf(fp,",%d",best_score[ply_1]);
//		 fprintf(fp,",%d",sel_delay[ply]);
         fprintf(fp,"(mms=%d)",mms[ply_1]);
  
//				fprintf(fp,",moveptr=%d,mobilitet=%d", move_pointer[ply_1], mobilitet[ply_1]);	
        if (move_fr[ply_1][move_pointer[ply_1]]==stop) 
				fprintf(fp,",stop");



		 if (printpreval equal 1) fprintf(fp," preval:%d", move_value[ply_1] [move_pointer[ply_1]]);
		
//	    if (move_value[0] [move_pointer[0]]>int_max or move_value[0] [move_pointer[0]]<int_min)    
			// hvor opstår dette?  hmmmmm  SKAL LØSES!!
//            fprintf(fp," /////////mv(0,x)=%d /////", move_value[0] [move_pointer[0]]);
		// vist OK...
	    }
		
	 
   //if (move_value[ply_1] [move_pointer[ply_1]]<-31033 or
	   //move_value[ply_1] [move_pointer[ply_1]]>+31033	
		//)
		//{printf(" preval:%d", move_value[ply_1] [move_pointer[ply_1]]);
		  //printf("pl##01##"); print_line();    show_board();
 //printf(" premove=");
 //print_a1_h8(&fr); print_a1_h8(&to); 
 //printf(" ");   press_any_key_to_continue();
	    //}



   if (wh_bl equal white) mms[ply]=int_max+ply+77;  // flyttes længere ned...   // 06/01 - sign changed...
   else                   mms[ply]=int_min-ply-77;                              // 06/01 - sign changed...  02/06 2 x 77 ændret tilbage til ply(1.50)
//   if (wh_bl equal white) mms[ply]=int_max+77;  // flyttes længere ned...   // 06/01 - sign changed...
//   else                   mms[ply]=int_min-77;                              // 06/01 - sign changed...
// try 77 someday...
   gem_sel_vurd[ply]=30111;

   p[0].pawnchange=false; // skal slettes igen

                       mobilitet[ply]=0; // hjaelper det? nej......... hmmmmmmmm
//   sel_side[ply]=sel_side[ply_1];

// seldelay part 6A - use prevalue for sel delay
	wvalue=move_value[ply_1] [move_pointer[ply_1]];
	     if (wvalue>+28000) wvalue-=int_max;
	else if (wvalue<-28000) wvalue+=int_max;
    else if (wvalue>+12000) wvalue-=15000;
    else if (wvalue<-12000) wvalue+=15000;

    //if (wvalue>70)
	//{        if (wvalue<150) wvalue=3;
		//else if (wvalue<400) wvalue=6; 
        //else if (wvalue<800) wvalue=9;
		//else                 wvalue=12;
	//}
	//else
	//{	     if (wvalue>-70)  goto end_sd4;
        //else if (wvalue>-150) wvalue=-3;
		//else if (wvalue>-400) wvalue=-6; 
        //else if (wvalue>-800) wvalue=-9;
		//else                  wvalue=-12;
    //}

    if (wvalue>70)
	{        if (wvalue<150) wvalue=30;
//		else if (wvalue<400) wvalue=25; 
//        else if (wvalue<800) wvalue=25;
		else                 wvalue=30;
	}
	else
	{	     if (wvalue>-70)  goto end_sd4;
        else if (wvalue>-150) wvalue=-30;
//		else if (wvalue>-400) wvalue=-40; 
//        else if (wvalue>-800) wvalue=-40;
		else                  wvalue=-30;
    }
//           wvalue=wvalue*2/3;    // hmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm



wvalue=0;   




	if (wh_bl equal white)   {sel_delay[ply]+=wvalue;  // dabbaba går død med denne...
///	if (wh_bl equal black)   {sel_delay[ply]+=wvalue;
	                          //if (mobilitet[ply_1]<(materiel_10_0+2))
		                         //{sel_delay[ply]+=60/mobilitet[ply_1];
                                  //if (mobilitet[ply_1]==1) sel_delay[ply]-=20;
                                 //}
                             }   
    else                     {sel_delay[ply]-=wvalue;
	                          //if (mobilitet[ply_1]<(materiel_10_0+2))
		                         //{sel_delay[ply]-=60/mobilitet[ply_1];
                                  //if (mobilitet[ply_1]==1) sel_delay[ply]+=20;
                                 //}
                             } 

// seldelay part 6B - use few moves (forced lines) for sel delay

if (ply>0 and mobilitet[ply_1]>0 and               // kan fjernes....
      is_this_a_sel_ply[ply_1]==0)
{ 
    if (mobilitet[ply_1]<(materiel_10_0+2))
	   {sel_delay[ply]+=(60/mobilitet[ply_1]);
        if (mobilitet[ply_1]==1) sel_delay[ply]-=20;
       }
}

//	if (discztrace>0 and ply<=discztrace)
//	    fprintf(fp," sd-pre=%d ",sel_delay[ply]);
 
end_sd4:
   
   realmoves[ply]=111; // default is that the opponent have some moves...
   p[ply]=p[ply_1];
   nullmove[ply]=99; count_sel_checks[ply]=0;
       uli_sletigen=p[ply_1].hash_id; uli_sletigenx=p[ply_1].hash_idx; uli_sletigenx2=p[ply_1].hash_idx2;

   uli_sletigenx=uli_sletigenx exor randi_idx[7][0];    uli_sletigenx2=uli_sletigenx2 exor randi_idx2[7][0];
   uli_sletigen =uli_sletigen  exor randi_id [0][0]; // change black and white

   sel_vurd_done[ply]=sel_vurd_done[ply_1];
   is_this_a_sel_ply[ply]=0;  

   if      (wh_bl==black and best_score[ply]>intmax100) last_ply=30001-best_score[ply];
   else if (wh_bl==white and best_score[ply]<intmin100) last_ply=30001+best_score[ply];   // korrekt???? 
   if (last_ply<ply) last_ply=ply;
   
//   gem_first_sel_ply[ply]=gem_first_sel_ply[ply_1];
   gem_first_sel_ply[ply]=first_sel_ply; gem_last_ply[ply]=last_ply;

   w_materiel[ply]=w_materiel[ply_1]; b_materiel[ply]=b_materiel[ply_1];

   promotion=false; p[ply].e_p=not_allowed;
   if (fr equal to)                          /*random_move=0;*/
        {realmoves[ply_1]=123;  // this should prevent stalemate - don't know why it does not work... 
		 nullmoveinthisline[ply]=true; 
         to_before=sq_empty; 
		 centre[ply]=centre[ply_1]+30*wh_bl; goto nm;} // nullmove
   nullmoveinthisline[ply]=nullmoveinthisline[ply_1];
   if (nullmoveinthisline[ply]==true) ++tv_moveinnullline;
   fr_before=sq[fr]; move_fr_before[ply_1]=fr_before;
//   if (fr_before==sq_empty) goto nocap;  // a little bit slower with this goto
   uli_sletigenx=uli_sletigenx exor randi_idx[fr][bw_index(fr_before)];  // remove the moved piece
      uli_sletigenx2=uli_sletigenx2 exor randi_idx2[fr][bw_index(fr_before)]; 
   uli_sletigen =uli_sletigen  exor randi_id [fr][bw_index(fr_before)];
//nocap:
   if (fr_before equal w_p * wh_bl)  /* et bondetraek? */
     {p[ply].pawnchange=true; p[ply].draw50=0;
      if (to<=h8)                    /* forvandling? nej */
       {if (abs(to - fr) equal 20)    // bondes dobbeltskridt
          //{p[ply].e_p= fr + 10 * wh_bl; gl. version - hurtigere?!
           p[ply].e_p=((fr+to)/2); //  }
        else
          {if (abs(to - fr) != 10 and sq[to] equal sq_empty) /* e.p. */
                // tablin is probably slower...
             {work_ep=to - 10 * wh_bl;
              delete_pili(&work_ep, &sq[work_ep]);

   uli_sletigenx=uli_sletigenx exor randi_idx[work_ep][bw_index(sq[work_ep])]; // remove captured pawn
      uli_sletigenx2=uli_sletigenx2 exor randi_idx2[work_ep][bw_index(sq[work_ep])];
   uli_sletigen =uli_sletigen  exor randi_id [work_ep][bw_index(sq[work_ep])];
              sq[work_ep] = sq_empty; /* bonden skal fjernes */
              if (wh_bl equal white) b_materiel[ply] -= men_value[w_p];
              else                   w_materiel[ply] -= men_value[w_p];
             }
          }
       }
      else                          /* forvandling? ja  */
       {promotion=true;
        unpack_promotion(&to, &to_9_10_11, &promote_piece);
        to=fr + wh_bl * to_9_10_11;

        if ((ply>3) and (promote_piece==w_q /*or promote_piece==b_q*/))  // seldelay part 7 
				{                     sel_delay[ply] +=2;            // qdynamic/2;   
				 if (ply+1>=last_ply) sel_delay[ply] += qdynamic/4; 
                 if (ply==last_ply)   sel_delay[ply] += qdynamic/4;         
        else                          sel_delay[ply] +=1;}           //   3;}   
        if (wh_bl equal white)
              w_materiel[ply] += men_value[promote_piece] - men_value[w_p];
        else  b_materiel[ply] += men_value[promote_piece] - men_value[w_p];
       }
     }
   else {if (fr_before equal w_r * wh_bl) p[ply].pawnchange=true;
         if (sq[to] equal sq_empty) ++p[ply].draw50; else p[ply].draw50=0;
        }
 
     if (p[ply_1].e_p!=not_allowed)
              {uli_sletigenx=uli_sletigenx exor (randi_idx[0][1]+p[ply_1].e_p);
              uli_sletigenx2=uli_sletigenx2 exor (randi_idx2[0][1]+p[ply_1].e_p);   
//                   printf(" fjern gl EP %d ", randi_idx[0][1]+p[ply_1].e_p); shop();
               uli_sletigen =uli_sletigen  exor (randi_id [0][1]+p[ply_1].e_p);
              }
     if (p[ply].e_p!=not_allowed)
              {uli_sletigenx=uli_sletigenx exor (randi_idx[0][1]+p[ply].e_p);
               uli_sletigenx2=uli_sletigenx2 exor (randi_idx2[0][1]+p[ply].e_p);
//                   printf(" indlæg ny EP %d ", randi_idx[0][1]+p[ply].e_p); shop();              
               uli_sletigen =uli_sletigen  exor (randi_id [0][1]+p[ply].e_p);              
		      }
//   GL  if ((p[ply].e_p==not_allowed and p[ply_1].e_p!=not_allowed) or
//         (p[ply].e_p!=not_allowed and p[ply_1].e_p==not_allowed))
//              {uli_sletigenx=uli_sletigenx exor randi_idx[0][1];
//               uli_sletigen =uli_sletigen  exor randi_id [0][1];
//              }
   if (ply equal 1 and info_out > 0 and hop_ud==false)   //mainline_out_ply_zero==false) 
	{
      if (move_pointer[0]>0) printf(" (mv=%d) ",move_value[0][move_pointer[0]-1]); 
      printf(" best-move=");  print_a1_h8(&best_move_fr[0]); print_a1_h8(&best_move_to[0]);   
	  printf("\n  ");
      printf(" %d/%d n=%d ",1+move_pointer[0], mobilitet[0], (int)tv_nodes);
      print_kqrbnp(sq[fr]); print_a1_h8(&fr); print_a1_h8(&to);
	  printf(" mv=%d ",move_value[0][move_pointer[0]]);
      printf(" : ");
    }

   if (ply equal 2 and info_out > 0)
     {if (move_pointer[1] < 123)                   // used to be 3
        {
                          print_kqrbnp(sq[fr]); print_a1_h8(&fr); print_a1_h8(&to);
         printf("  ");
        }
      else 
     printf("*");
     }

   to_before=sq[to]; move_to_before[ply_1]=to_before;

  
// hjælper ikke.....?!?   
    p[ply].w_o_o=p[ply_1].w_o_o;    p[ply].w_o_o_o=p[ply_1].w_o_o_o;
    p[ply].b_o_o=p[ply_1].b_o_o;    p[ply].b_o_o_o=p[ply_1].b_o_o_o;
//frc-jn - change this to test the k+rook-squares in the starting position.....
   if (fr equal e1 or fr equal h1 or to equal h1) p[ply].w_o_o=not_allowed;
   if (fr equal e8 or fr equal h8 or to equal h8) p[ply].b_o_o=not_allowed;
   if (fr equal e1 or fr equal a1 or to equal a1) p[ply].w_o_o_o=not_allowed;
   if (fr equal e8 or fr equal a8 or to equal a8) p[ply].b_o_o_o=not_allowed;
 
   if (p[ply].w_o_o!=p[ply_1].w_o_o)
       {uli_sletigenx=uli_sletigenx exor randi_idx[2][2];   
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[2][2]; 
//         printf("w 0-0 %d ", randi_idx[0][2]); shop();
        uli_sletigen=uli_sletigen  exor randi_id [0][2];}
  if (p[ply].w_o_o_o!=p[ply_1].w_o_o_o)
       {uli_sletigenx=uli_sletigenx exor randi_idx[3][3];   
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[3][3];   
        uli_sletigen=uli_sletigen  exor randi_id [0][3];}
  if (p[ply].b_o_o!=p[ply_1].b_o_o)
       {uli_sletigenx=uli_sletigenx exor randi_idx[4][4];   
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[4][4];   
        uli_sletigen=uli_sletigen  exor randi_id [0][4];}
  if (p[ply].b_o_o_o!=p[ply_1].b_o_o_o)
       {uli_sletigenx=uli_sletigenx exor randi_idx[5][5];   
        uli_sletigenx2=uli_sletigenx2 exor randi_idx2[5][5];   
        uli_sletigen=uli_sletigen  exor randi_id [0][5];}
      
   
   if (chess_variant == wildcastle) {
   if (fr equal d1 && to == g1) p[ply].w_o_o=not_allowed;
   if (fr equal d8 && to == g8) p[ply].b_o_o=not_allowed;
   if (fr equal d1 && to == c1) p[ply].w_o_o_o=not_allowed;
   if (fr equal d8 && to == c8) p[ply].b_o_o_o=not_allowed;                 
   }
   
   

   if (to_before != sq_empty)
     {uli_sletigenx=uli_sletigenx exor randi_idx[to][bw_index(to_before)];  // captured piece
      uli_sletigenx2=uli_sletigenx2 exor randi_idx2[to][bw_index(to_before)]; 
      uli_sletigen =uli_sletigen  exor randi_id [to][bw_index(to_before)];
      delete_pili(&to, &to_before);
      if (wh_bl equal white)
            {man=men_value[to_before * -1]; b_materiel[ply] -= man;}
      else  {man=men_value[to_before     ]; w_materiel[ply] -= man;}
           //if (man equal men_value[w_q]) 	sel_delay[ply]  += 3;     // seldelay part 8
      //else if (man equal men_value[w_r]) {sel_delay[ply]  += 2;
                                          //p[ply].pawnchange=true;
                                         //}
      //else if (man equal men_value[w_b])  sel_delay[ply]  += 1;
      //else if (man equal men_value[w_n])  sel_delay[ply]  += 1;
      //else                               {sel_delay[ply]  += 0;
                                          //p[ply].pawnchange=true;
                                         //}
     }
/*     ingen positiv effekt
	else if (is_this_a_sel_ply[ply_1]==1 and bishoppair!=13) // moves with passed pawns 
	     {     if (sq[fr]==w_p and (fr+10)==to) 
			      {sel_delay[ply]  += bishoppair; if (ply<14) sel_delay[ply]  += (14-ply);}  
          else if (sq[fr]==b_p and (fr-10)==to)
                  {sel_delay[ply]  += bishoppair; if (ply<14) sel_delay[ply]  += (14-ply);} 
	     }
*/


   if (promotion equal true) {sq[to]=promote_piece * wh_bl;
                              delete_pili(&fr, &fr_before);  // hmmmmmmm
                              add_pili(&to, &sq[to]);        // hmmmmmmm
                             }
   else                      {sq[to]=fr_before;
                              change_pili(&fr, &to, &fr_before);
                             }
   uli_sletigenx=uli_sletigenx exor randi_idx[to][bw_index(sq[to])];   // new piece on to-square
      uli_sletigenx2=uli_sletigenx2 exor randi_idx2[to][bw_index(sq[to])];
   uli_sletigen =uli_sletigen  exor randi_id [to][bw_index(sq[to])];
   

   
   
   

   sq[fr]=sq_empty;         /* selve traekket udfoeres */



   if (fr_before>w_p or fr_before<b_p)
      centre[ply]=centre[ply_1]+wh_bl*((centrum[to]-centrum[fr])/4);
   else {if (to_before != sq_empty) // don't care about e.p.....
             {fr_li=tablin[fr]; if (fr_li>4) fr_li=9-fr_li;
              to_li=tablin[to]; if (to_li>4) to_li=9-to_li;
              if (fr_li != to_li) // both may be 4....
                {if ((to_li>fr_li and fr_before equal w_p) or
                    (to_li<fr_li and fr_before equal b_p))
                      centre[ply]=centre[ply_1]+20;
                 else centre[ply]=centre[ply_1]-20;
                }
              else centre[ply]=centre[ply_1];
             }
         else centre[ply]=centre[ply_1];
        }

  
  
   if (fr equal e1 and to equal g1 and fr_before equal w_k)
      {sq[h1]=sq_empty; sq[f1]=w_r;
       change_castle_pili(h1, f1, w_r); p[ply].pawnchange=true;};
   if (fr equal e1 and to equal c1 and fr_before equal w_k)
      {sq[a1]=sq_empty; sq[d1]=w_r;
       change_castle_pili(a1, d1, w_r); p[ply].pawnchange=true;};
   if (fr equal e8 and to equal g8 and fr_before equal b_k)
      {sq[h8]=sq_empty; sq[f8]=b_r;
       change_castle_pili(h8, f8, b_r); p[ply].pawnchange=true;};
   if (fr equal e8 and to equal c8 and fr_before equal b_k)
      {sq[a8]=sq_empty; sq[d8]=b_r;
       change_castle_pili(a8, d8, b_r); p[ply].pawnchange=true;};


if (chess_variant == wildcastle) {
                  
  if (fr equal d1 and to equal g1 and fr_before equal w_k)
      {sq[h1]=sq_empty; sq[f1]=w_r;
       change_castle_pili(h1, f1, w_r); p[ply].pawnchange=true;};
 
 
  // if (fr equal d1 and to equal c1 and fr_before equal w_k)
   //   {fr = e1; sq[a1]=sq_empty; sq[d1]=w_r;
   //    change_castle_pili(a1, d1, w_r); p[ply].pawnchange=true;};
  
  
   if (fr equal d8 and to equal g8 and fr_before equal b_k)
      {sq[h8]=sq_empty; sq[f8]=b_r;
       change_castle_pili(h8, f8, b_r); p[ply].pawnchange=true;};
  
  
 //  if (fr equal d8 and to equal c8 and fr_before equal b_k)
  //    {sq[a8]=sq_empty; sq[d8]=b_r;
  //     change_castle_pili(a8, d8, b_r); p[ply].pawnchange=true;};          
                  
} 
                  
              
                   

readsw=0; any_sel_moves=true; //hash_try_fr[ply]=0;
   p[ply].hash_id=uli_sletigen; p[ply].hash_idx=uli_sletigenx;  p[ply].hash_idx2=uli_sletigenx2;
 
   if (dotest==1) { 
//		                   printf(" dotest calc hashkey "); shop();   
         calculate_hashkey();   
         if (p[ply].hash_id!=uli_id or p[ply].hash_idx!=uli_idx)   
             {printf(" error in hash "); shop(); }
				}
   
   
   if (swhash>0
//		and ((ply<=iteration) or (move_pointer[0]<3)) //+ant_sel_ply) and */    
//		and (nullmoveinthisline[ply] equal false or swhash equal 79) 
	  ) //   and p[ply].swnullhash==0)      // plydyb
     {

         happens[1]='1';    
         uli_id_index=uli_sletigenx & hash_maxindex;
         read_hash(uli_id_index); /*if (ply<iteration)*/ ++tv_hash_read;
		 if (discztrace>0 and ply<=discztrace) 
			{print_hash_read();
//			 if (printhash equal 1) fprintf(fp,"(sletigen %12d %12d)", uli_sletigen, uli_sletigenx);
		    }
		 errorsw=0;
              {if (hash.hash_fr<a1 and hash.hash_ply>0
				       and uli_sletigen==hash.hash_id and uli_sletigenx==hash.hash_idx and uli_sletigenx2==hash.hash_idx2
					                   and hash.hash_score_final==11  
					
                          and hash.hash_mpc==mpc
                          and hash.hash_depth==fnhashdepth() 
                        and hash.hash_ply==ply 
						
						and ply<(last_ply-2)  // more correct with this?!   			
					
					
					)
				// and not old written at last-ply............. hmmm
                    {any_sel_moves=false;  
				any_sel_moves=true;     // turn it off until it works
			}
			  }



         if (uli_sletigen!=hash.hash_id or uli_sletigenx!=hash.hash_idx //or hash.hash_fr==0 dab422
               or uli_sletigenx2!=hash.hash_idx2
		     or ((hash.hash_fr>=a1 and wh_bl==black and sq[hash.hash_fr]<w_p) or  
				// lappe-løsning - sker dette?    hmmmmm
                 (hash.hash_fr>=a1 and wh_bl==white and sq[hash.hash_fr]>b_p)
				)
             or hashmove_is_wrong(hash.hash_fr, hash.hash_to)==true // fr kan være < zero... hmmmm
			) errorsw=1;
		 if (errorsw==1 or hash.hash_score_final<=0) // ikke bruge mms-scores lige nu... 
             {if (errorsw==1) 
			      hash.hash_fr=3;  // 19/4 2012      hmmmmmmmmmmmmmmmmmmmmmmmmm dab422 
			//else

			  //=0; 
			  hash.hash_score_final=0;
			  if (ply<(iteration-1) and ply>1)
                 {++tv_nohashhit;
                  if (discztrace>0 and ply<=discztrace) 
					                   fprintf(fp," NoHashHit %12d ", uli_id_index);
			                //      print_hash_read();
			     }
		     } 
         else 
			  { /*if (ply<iteration)*/ ++tv_hash_read_ok; //readsw=1;
			    if (ply<5 and iteration<5) ++hashHit4ply;
               // hash_try_fr[ply]=hash.hash_fr;   hash_try_to[ply]=hash.hash_to;
 
//			   xx=-1; xxxy=-1; 
		/*		if (swhash==120) {xx=-4; xxxy=-1;};
				if (swhash==121) {xx=-3; xxxy=-1;};
				if (swhash==122) {xx=-2; xxxy=-1;};
				if (swhash==123) {xx=-1; xxxy=-1;};   // correct!?!
				if (swhash==124) {xx=-0; xxxy=-1;};
				if (swhash==125) {xx=+1; xxxy=-1;};
				if (swhash==126) {xx=+2; xxxy=-1;};
				if (swhash==127) {xx=+3; xxxy=-1;};
				if (swhash==128) {xx=+4; xxxy=-1;};
				if (swhash==130) {xx=-4; xxxy=+1;};
				if (swhash==131) {xx=-3; xxxy=+1;};
				if (swhash==132) {xx=-2; xxxy=+1;};
				if (swhash==133) {xx=-1; xxxy=+1;};
				if (swhash==134) {xx=-0; xxxy=+1;};
				if (swhash==135) {xx=+1; xxxy=+1;};
				if (swhash==136) {xx=+2; xxxy=+1;};
				if (swhash==137) {xx=+3; xxxy=+1;};
				if (swhash==138) {xx=+4; xxxy=+1;}; 
        */



//29.11.2011               if (hash.hash_score>(intmax100)) hash.hash_score=hash.hash_score-(xxxy*(hash.hash_ply-ply_1))+xx;  // hmmm
//29.11.2011               if (hash.hash_score<(intmin100)) hash.hash_score=hash.hash_score+(xxxy*(hash.hash_ply-ply_1))-xx;
//               if (discztrace>0 and ply<=discztrace) print_hash_read();
               if (ply>=1      //   changed from 2 to 1....   feb 2012
// går 1 galt pga 2-ply search?






       
         and (swhash>=78 or dotest==3)



//     and ply<=iteration




                   and  (
// ud dab402        		(hash.hash_score_finnal equal 78) or

				         (    hash.hash_score_final>0  // disabled by 111,222 - should be 1,2
                          and hash.hash_score_final<=9
                          
                          //and hash.hash_mpc==mpc     // ud fra dab650 
                          and (   hash.hash_score>intmax100
						       or hash.hash_score<intmin100 
							   or hash.hash_depth>=fnhashdepth()
							  )
          //              and hash.hash_ply>=ply   // feb 2012    ud 
					     )
                        )
				  )

                     {++tv_hash_nofinnal; 
                      if (ply<5 and iteration<5) ++hashHit4plyScore;					 
					 
					 
					 
					  if (dotest==3)
                         {readsw=1; score78[ply]=hash.hash_score;}						 
					  else
					     {
    					  readsw=2;  make_move_status=score_is_found;  best_score[ply]=hash.hash_score;
    					  
    					  scoretohash=hash.hash_score; // dab648 11 aug 
    					  // burde ikke give nogen forskel, men ser lidt bedre ud i trace
    					  // i STS giver det lidt afvigende resultater op og ned...
    					  
                    		 if (ply==2) move_value[0] [move_pointer[0]]=mms[2];  // mv0x
						 }
	           		 
           		 
	           		 
	           		 
	           		 
	           		 
	           		 
	           		 
	           		 
                     if (bishoppair==26 and ply==2)
                                    printf(" mms[2]&hash=%d ",mms[2]);
 //                     if (discztrace>0 and ply<=discztrace) fprintf(fp," Hfnd");
     //                 goto nm;   //
	                  //  scoretohash=hash.hash_score; goto make_move_slut;   // indlagt  27/6 2012 gøres lidt nede... 
                     }
               else readsw=1;

/*
                 {
                 if (wh_bl equal white)
                   {if (hash.hash_score<=best_score[ply_1]) // and make2_move..
                     {make_move_status=make_cut_off; ++tv_hash_nofinnal;
                      if (discztrace>0 and ply<=discztrace) fprintf(fp," H-cut");
             best_score[ply]=hash.hash_score;
			 mms[ply]=hash.hash_score;
			 if (ply==2) move_value[0] [move_pointer[0]]=mms[2];  // mv0x
             if (bishoppair==26 and ply==2)
                                    printf(" mms[2]&hash=%d ",mms[2]);
                      goto make_move_slut;
                     }
                   }
                 else
                   {if (hash.hash_score>=best_score[ply_1]) // and make2_move..
                     {make_move_status=make_cut_off; ++tv_hash_nofinnal;
				      if (discztrace>0 and ply<=discztrace) fprintf(fp," H-cut");
              best_score[ply]=hash.hash_score;
			  mms[ply]=hash.hash_score;
			  if (ply==2) move_value[0] [move_pointer[0]]=mms[2];  // mv0x
              if (bishoppair==26 and ply==2)
                                     printf(" mms[2]&hash=%d ",mms[2]);
                      goto make_move_slut;
                     }
                   }
                 }
*/



              }  // end hash read ok 
     } // end try to read hash

   else {hash.hash_fr=0; //readsw=0; 
		 hash.hash_score_final=0;}


   if (hop_ud equal true) goto make_move_slut;

 
   if (variant && chess_variant equal                       rooksquare) 
  {               
               if (sq[a8]>=w_p or sq[h8]>=w_p) {
                               
               make_move_status=score_is_found;
               best_score[ply]=int_max-ply; //scoretohash= 
               goto make_move_slut;
         }
       if (sq[a1]<=b_p or sq[h1]<=b_p)
         {make_move_status=score_is_found;
          best_score[ply]=int_min+ply; //scoretohash=   
			goto make_move_slut;
         }
  }


     if (variant && var_extinct && chess_variant equal                     extinct) 
{            
            if (fr_before!=sq_empty and extinct_mate() equal true) {
            
            make_move_status=score_is_found;
            if (wh_bl equal white) //(fr_before>=w_p)
                            best_score[ply]=int_max-ply+2;     // hmmmmmm
        else                best_score[ply]=int_min+ply-2;
        //scoretohash=
        goto make_move_slut;
       
     }
}



  if (!variant) 
	 {

   if (to_before!=sq_empty or ply equal 1) {
   
          if (dead_draw() equal true){
            make_move_status=score_is_found;
            best_score[ply]=draw_score;               // mv0x - dead draw
			//scoretohash=
            goto make_move_slut;
          }
      }


  if (piliwp[11]==1 and pilibp[11]==0 and piliwr[11]==0 and piliwn[11]==0 and piliwb[11]==0
      and piliwq[11]==0 and pilibr[11]==0 and pilibq[11]==0 and pilibn[11]==0 and pilibb[11]==0)
	  {if (sq[sqbk-10]==w_p and sqbk<=h7 and magic!=26)
          {make_move_status=score_is_found;
           best_score[ply]=draw_score;             // mv0x - kpk draw
			//scoretohash=
           goto make_move_slut; // draw position in kpk
          }

      }

  if (piliwp[11]==0 and pilibp[11]==1 and piliwr[11]==0 and piliwn[11]==0 and piliwb[11]==0
      and piliwq[11]==0 and pilibr[11]==0 and pilibq[11]==0 and pilibn[11]==0 and pilibb[11]==0
	  and sq[sqwk+10]==b_p and sqwk>=a2 and magic!=26)
          {make_move_status=score_is_found;
           best_score[ply]=draw_score; //scoretohash=
           goto make_move_slut; // draw position in kpk
          }

   if (ply>DRAWPLY and probably_draw() equal true)
       {make_move_status=score_is_found;
        best_score[ply]=draw_score; //scoretohash=
        goto make_move_slut;
       }
     }
       
       
   if ( (p[ply].draw50 >= ((chess_variant == shatranj) ? 140 : 100)) or
        (/*everplay_and_black() equal false and*/repeat_position() equal true)

      )
       {make_move_status=score_is_found;
                  if (p[ply].draw50 < ((chess_variant == shatranj) ? 140 : 100)) ++tv_repeat;    // dum if
        best_score[ply]=draw_score;   // scoretohash=draw_score;  ingen forskel med denne 
        goto make_move_slut;
       }


   if (readsw==2   // 
//       and swhash>=78  // med igen dab402     //; hash.hash_fr!=0              
         
		 and make2_move_status!=pseudo_move
            and bishoppair!=19                 // dirty 		
		) 
          { 
		++tv_hash_read_ok_finnal;
//		   if (discztrace>0 and ply<=discztrace) fprintf(fp," Hfnd2");

			// ?????????????????????????????????????????????????????????????????
// ???			 mms[ply]=hash.hash_score;
//			 if (ply==2) move_value[0] [move_pointer[0]]=mms[2];  // mv0x
            make_move_status=score_is_found;
           best_score[ply]=hash.hash_score; //scoretohash=
           goto make_move_slut;
          }



// her kan lægges billigt tjek på pseudomove og brug af score-is-found
  
//oprindelig her
   if (ply equal last_ply)
     {++tv_last_ply;
//      if (is_move_a_check(&fr, &to) equal false)
//        {realmoves[ply]=123;
//         king_in_check[ply]=false;
//		 if (discztrace>0 and ply<=discztrace) fprintf(fp," LPNoCheck?");
//         goto make_move_slut;
//        }
     }


nm:  // jump to here for a nullmove

  if (dotest==2 and wh_bl equal white and sq[b5]==w_b and attack_w_min[b5]==w_b) 
		{printf(" before moa "); shop();}

	sel_ply_now=false;

if (ply>98)
{
if ((wh_bl equal white and attack_b_min[sqwk]>=b_k) or
    (wh_bl equal black and attack_w_min[sqbk]<=w_k)
   )
	{make2_move_status=pseudo_move;           // giver loooop index e2e4.......
//       printf(" pre-pseudomove fanget:"); 
//		 print_a1_h8(&fr); print_a1_h8(&to); shop();		
		 goto mm_pseudo;
	}
}


//if (hash_try_fr[ply]>0)
//   {move_fr[ply][0]=hash_try_fr[ply]; move_to[ply][0]=hash_try_to[ply]; 
//    move_pointer[ply]=0; realmoves[ply]=77; mobilitet[ply]=77; 		
//		}



 change_black_white(); 
// make_only_attack();  turn_sqavoid(true); 
//	if (move_pointer[ply]>         90)

//if (king_in_check[ply_1]==true) 
 is_move_a_check_full(&move_fr[ply_1][move_pointer[ply_1]],&move_to[ply_1][move_pointer[ply_1]]); 
//full 		is_move_a_check_full(&move_fr[ply_1][move_pointer[ply_1]], 
//full 		                                            &move_to[ply_1][move_pointer[ply_1]]);
//else	 
	//{checking_direction1=0; checking_direction2=0;  
     //sq_checked_king=0;     sq_checking_man=0;	
	//};
//x1=checking_direction1; 
//x2=	checking_direction2;  
//x3=     sq_checked_king;     
//x4=	sq_checking_man;


//if (ply<-99) 
	//{
//checking_direction1= m_checking_direction1  [ply];  // skal beregnes - ikke ud fra king-in-check... 
//checking_direction2= m_checking_direction2  [ply];  // is-king-in-check...
//sq_checked_king= m_sq_checked_king      [ply]; 
//sq_checking_man= m_sq_checking_man      [ply];
   //turn_sqavoid(true); 
    //}
	//else // dette tager for lang tid... 
//		{  //checking_direction1=0;  giver fejl med kun denne linie Ke2,exf3+ Nh3...
//		   change_black_white();  make_only_attack(); change_black_white();
//	    } 
//if (x1!=checking_direction1 or 
//x2!=	checking_direction2 or  
//x3!=     sq_checked_king or     
//x4!=	sq_checking_man)
//{
   //printf("\n alm dir1=%d   full dir1=%d", checking_direction1, x1);
   //printf("\n alm dir2=%d   full dir2=%d", checking_direction2, x2);
   //printf("\n alm sq_checked_king=%d   full sq_checked_king=%d", sq_checked_king, x3);
   //printf("\n alm sq_checking_man=%d   full sq_checking_man=%d", sq_checking_man, x4); 
   //shooooop(); 
	                //}
turn_sqavoid(true); 
   //if (discztrace>0 and ply<=discztrace) 
		//fprintf(fp," cdir1=%d", checking_direction1); 
   make_move_array_basis(); change_black_white(); 
   //if (discztrace>0 and ply<=discztrace) 
		//fprintf(fp," mobili=%d", mobilitet[ply]);

   if (discztrace>0 and ply<=discztrace and make2_move_status==pseudo_move) 
		fprintf(fp," Pseudo-jump-out-here now---");  
	if (make2_move_status == pseudo_move)   
         {	   turn_sqavoid(false); goto mm_pseudo;}    // turn this on later... hmmmmmm
   quiet=true;
   if (make2_move_status != pseudo_move) 
      {make_only_attack();  // opponent attacks   udføres ikke ved pseudo-move 
       turn_sqavoid(true); // måske unødvendig... 
       if (dotest>0) {       
	      memcpy(attack_w_gem+a1, attack_w_min+a1, h8-a1+2);
          memcpy(attack_b_gem+a1, attack_b_min+a1, h8-a1+2);} 
 //      if (sq[c4]==w_q and attack_w_min[c3]==8)
 //          {printf(" makeMove-WQ-c4 and c3 not covered"); shop();} 	  
      }

  if (info_out==2 and ply==1) show_delvurderinger();

  if (dotest==2 and hashmove_is_wrong(fr, to)==true)
		{printf(" move is wrong:"); 
		 print_a1_h8(&fr); print_a1_h8(&to); shop();}
  
  if (dotest==2 and wh_bl equal white and sq[b5]==w_b and attack_w_min[b5]==w_b) 
		{printf(" after moa "); shop();} 

  if (dotest==1 and abs(move_value[ply_1] [move_pointer[ply_1]])==b_discard_move) 
		{printf(" move value eq discard "); 
		 print_a1_h8(&fr); print_a1_h8(&to); shop();} 


   if (dotest==1 and iteration>1 and make2_move_status!=pseudo_move)
	{     for (chx=0; pilibp[chx]!=0 ; ++chx)
             {chy=pilibp[chx]; if (attack_b_min[chy-9]!=b_p or attack_b_min[chy-11]!=b_p)
	           {  printf("  attack_b_min ikke b_p for b_p(%d)=", chy);
                  print_a1_h8(&chy); 
				  printf("  -11=%d og -9=%d", attack_b_min[chy-11], attack_b_min[chy-9]);				
				  shop(); 
	           } 
		     }
    }
   if (dotest==1 and sq[d2]==b_p and (attack_b_min[e1]!=b_p or attack_b_min[c1]!=b_p))
	{  printf("  sq[d2]==b_p and (attack_b_min[e1/c1] ");
       shop(); 
	}

   if ( (wh_bl equal black and attack_b_min[sqwk]>=b_k) or
        (wh_bl equal white and attack_w_min[sqbk]<=w_k)
      )
        {king_in_check[ply]=true;
        // sel_delay[ply] += 3;
		if (discztrace>0 and ply<=discztrace) fprintf(fp," Check!");
        }
   else king_in_check[ply]=false;


/*    ikke her...........
   if (ply equal last_ply)
     {++tv_last_ply;
      if ((fr!=a1 or to!=a1) and is_move_a_check(&fr, &to) equal false)
        {realmoves[ply]=123;
         king_in_check[ply]=false;
		 if (discztrace>0 and ply<=discztrace) fprintf(fp," LastPlyNoCheck...???");
         goto make_move_slut;
        }
     }
*/

   change_black_white();

// seldelay part 9 A - LMR = late move reductions 
   if (ply<(first_sel_ply-1)
		                    //and iteration>66     // disabled 
//		and ply>1                    
		and to_before==sq_empty    
		and king_in_check[ply_1]==false
        and (fr<a6 or sq[to]!=w_p)
        and (fr>h3 or sq[to]!=b_p) 
//		and magic==7777
      )
      {     if (move_pointer[ply_1]>12)   LMR[ply]+=2; 
       else if (move_pointer[ply_1]>4)  ++LMR[ply];
	  }
//		++LMR[ply];
      //{     if (move_pointer[ply_1]>15) sel_delay[ply]-=18; 
       //else if (move_pointer[ply_1]>4)  sel_delay[ply]-=12;
	  //}

        //if (iteration<=4) wsd=-8;
   //else if (iteration==5) wsd=-5;
   //else if (iteration==6) wsd=-2;
   //else if (iteration==7) wsd=+0;
   //else if (iteration==8) wsd=+2;
   //else if (iteration==9) wsd=+5;
   //else                   wsd=+8;
// this scores 42 / 100

////   if (iteration<7) wsd=0;  // with this line the score is 43 / 100 (started with 2.5 / 17)

// wsd=0;  // with this line the score is 44 / 100


sd9: 
// seldelay part 9 B
   if (ply<first_sel_ply and sel_delay[ply]>=(qdynamic+8) // +8   // search 1 full ply deeper
// 3.06    if (ply<first_sel_ply and sel_delay[ply]>=(qdynamic+wsd+(2*iteration)) // +8   // search 1 full ply deeper

	   and abs(w_materiel[ply]-b_materiel[ply])<1300  // make this better...... 1300....700   hmmmm nat...
	  )
	{sel_delay[ply]-=(qdynamic); 
// 3.06  	{sel_delay[ply]-=(qdynamic+15+(2*iteration)); 
	 if (last_ply<max_ply) {++first_sel_ply; ++last_ply;  ++tv_delay1;
		                    gem_first_sel_ply[ply]=first_sel_ply; gem_last_ply[ply]=last_ply;
		                    if (discztrace>0 and ply<=discztrace) fprintf(fp," fsp+1=%d", first_sel_ply);
		                   }
     goto sd9;   
	}

// seldelay part 9 C - Now LMR - search 1 full ply less
   //if (ply<first_sel_ply and (sel_delay[ply]+(qdynamic/2))<0)   
	//{sel_delay[ply]+=(qdynamic/2); 
//   if (ply==(first_sel_ply-1) and LMR[ply]>0) 

   if (ply<first_sel_ply and LMR[ply]>1 and bishoppair!=17)    
	 {LMR[ply]-=3; --first_sel_ply; --last_ply;    // not LMR[ply]-=1 - hmmmmmmmmmmmmmmmmmmmmm
	  gem_first_sel_ply[ply]=first_sel_ply; gem_last_ply[ply]=last_ply;  ++tv_LMR; 
      if (discztrace>0 and ply<=discztrace) fprintf(fp," LMR=%d", first_sel_ply);  
	 }

   if (ply<=first_sel_ply-2
                      and ply>88    // disables nullmove

       //and ply>88  // nulldisabled by ply>88     med ved Qd4-position 


       and king_in_check[ply] equal false
       and nullmove[ply_1] equal 99
//       and iteration>0 // ordinary search; not the matesearch
       //and move_pointer[ply_1]>0  // a little slower (330->340) with this.
       and w_materiel[ply]>men_value[w_k]+800
       and b_materiel[ply]>men_value[w_k]+800
       and magic!=7  //swnullmove equal 1
	   and bishoppair!=22
       and everplay_and_black() equal false)
       {rr=-1; //if (ply equal first_sel_ply-2) rr=-1; else rr=-2;
        p[ply].swnullhash=1;
        nullmove[ply]=rr; first_sel_ply+=rr; last_ply+=rr; ++tv_nullmove;
       }


//   if (ply>=first_sel_ply
//       and first_dynamic_sel_ply[ply] equal 99
//       and ply < last_ply
//      )  // dynamic change from brute force to selective search
//      {first_dynamic_sel_ply[ply]=ply;
//       sel_side[ply]=wh_bl;
//      }

   huskselply=false; quiet=true;

/*
// "Positionelle Selektivitet"
   if (ply equal iteration-1 and iteration>=3
       and king_in_check[ply] equal false
       and quiet_position() equal true
       and mateinx equal 0
	   and                                        (magic equal 24)
      )
     {jub=vurdering();  happens[12]='B';
		if (discztrace>0 and ply<=discztrace) fprintf(fp," v-po-sel=%d", best_score[ply]);
      if (wh_bl equal black)
           {jub-=10;
            if (jub<=best_score[ply_1] and make2_move_status!=pseudo_move)
                goto jubii;

           }
      else
           {jub+=10;
            if (jub>=best_score[ply_1] and make2_move_status!=pseudo_move)
             {
jubii:
              make_move_status=make_cut_off; best_score[ply]=jub;
              change_black_white(); turn_sqavoid(false); 
              goto make_move_slut;
             }
           }
     }
*/

   if (quiet_depth>0) happens[15]='E';

sd10:
// seldelay part 10
   if (ply>=first_sel_ply and sel_delay[ply]>=(qdynamic)
// 3.06    if (ply>=first_sel_ply and sel_delay[ply]>=(qdynamic+30+(2*iteration))
		and king_in_check[ply] equal false                        // remove this line------------- beep
		and nullmoveinthisline[ply] equal false   // search 1 sel ply deeper
		and abs(w_materiel[ply]-b_materiel[ply])<1300)  // make this better...... 1300....700
		// this should not be done in a recapture situation 
	{sel_delay[ply]-=(qdynamic);  
// 3.06  	{sel_delay[ply]-=(qdynamic+30+(2*iteration)); 
	 if (last_ply<max_ply) {++last_ply; gem_last_ply[ply]=last_ply; ++tv_delay2;
		                    if (discztrace>0 and ply<=discztrace) fprintf(fp," LastPly=%d", last_ply);}
//	 sel_ply_now=false; goto l1;
     goto sd10;   
	}


//   gem_sel_side=sel_side[ply];
   if (make2_move_status!=pseudo_move and ply >= first_sel_ply
//       and wh_bl equal gem_sel_side        // sel_side[ply]
       and (  //(iteration equal 0
              //and king_in_check[ply] equal false            // 01 jan. 98
              //)
              //or
              (king_in_check[ply] equal false
//             and (ply >= (quiet_depth + first_sel_ply)   // "=" added 13 juli 2009
               and quiet==true // quiet false may have been detected in make-only-attack 
			   and 	(
					//ply >= (first_sel_ply + ant_sel_ply)   // "=" added 13 juli 2009  line removed in 2.59
                    //or 
					  quiet_position() equal true    // or-->and   13 juli 2009   'or' again 6 oct 2009
				   )
              )
           )
      )
      {sel_ply_now=true;                  // selektivt move
      
         if (dotest>0) {attacknr=2; tjek_attack(); }
                           huskselply=true;      
      
      
          if (ply>=1  and readsw==1                 and iteration>88   // disabled    
                   and (swhash>=78 or dotest==3)

                   and  (

				         (    hash.hash_score_final>9
                          and hash.hash_mpc==mpc
                          and (   hash.hash_score>intmax100
						       or hash.hash_score<intmin100 
							   or hash.hash_depth>=fnhashdepth()
							  )
          //              and hash.hash_ply>=ply   // feb 2012    ud 
					     )
                        )
				  )

                     {++tv_hash_nofinnal; 
                      if (ply<5 and iteration<5) ++hashHit4plyScore;
					 
					  if (dotest==3)
                         {readsw=1; score78[ply]=hash.hash_score;}						 
					  else
					     {
    					  readsw=2;  make_move_status=score_is_found;  best_score[ply]=hash.hash_score;
                    		 if (ply==2) move_value[0] [move_pointer[0]]=mms[2];  // mv0x
						 }
	           		 
	           		 
                     if (bishoppair==26 and ply==2)
                                    printf(" mms[2]&hashSel=%d ",mms[2]);
 //                     if (discztrace>0 and ply<=discztrace) fprintf(fp," Hfnd");
     //                 goto nm;   //
	                    scoretohash=hash.hash_score; goto make_move_slut;    
                     }      
      

      
      
      
      

//       if (iteration equal 0 and ply<7) // don't trust score...
//          goto l1;                      // (Nero / Benjamin Good)
          // passer dybde med dybde i is-move-a-sel-move (2x)?

        {if (readsw==111 and swhash>=78 and hash.hash_score_final==78) 
				                                        // disabled med readsw=111 - skal være 1
				{vurd=hash.hash_score; 
			     if (discztrace>0 and ply<=discztrace) 
					fprintf(fp," HashSelfinal%d", hash.hash_score_final );
		    	}
		 else   {if (swhash>9 and readsw==1 and (hash.hash_score_final==14 
		                                         or hash.hash_score_final==wfinal_nr4
		                           )
					)   // find1
		             vurd=hash.hash_score;
		         else     
			      if (swhash>9 and readsw==1      //  swhash>9 
				      and hash.hash_score_final>0    // ok med <100 ved selektiv ply?   // vendt >0 01-07-2012 - ikke godt endnu... alle med senere...?
              and hash.hash_score_final!=11
//   and hash.hash_depth>=fnhashdepth()
			        )			 
		            {vurd=hash.hash_score;  if (ply<5 and iteration<5) ++hashHitSw10;}
				  else vurd=vurdering();    // find11     
		        }
		   
			//if (hash.hash_score_finnal==2 and vurd!=hash.hash_score and ply<last_ply) happens[13]='C'; 
		 if (discztrace>0 and ply<=discztrace) fprintf(fp," v-sel=%d", vurd);
//	 	 if (dummy_search != true and vurd==1192) {printf(" **1192** "); 
//                        printf("mat-w-b=%d,%d ", w_materiel[ply], b_materiel[ply]);		  
//		                  printf("mat0-w-b=%d,%d ", w_materiel[0], b_materiel[0]);	
//		                show_delvurderinger(); shop();}
		 
		 gemvurd=vurd;        
        if (dotest>0) {attacknr=4; tjek_attack(); }
         if (dotest==7 and readsw==1 
//		             and ply<first_sel_ply 
		//             and hash.hash_depth==fnhashdepth()
					 and (hash.hash_score_final==14 or 
		        hash.hash_score_final==wfinal_nr4) and abs(vurd-vurdering())>diff7)
		    { printf(" final%d and vurd(hash) %d and vurd() %d idx=%12d",hash.hash_score_final, vurd, vurdering(), uli_id_index); 
			   show_delvurderinger(); shop();} 
		 if (discztrace>0 and ply<=discztrace and readsw==1 
//		             and ply<first_sel_ply 
//		             and hash.hash_depth==fnhashdepth()
			   and (hash.hash_score_final==14 or hash.hash_score_final==wfinal_nr4) and abs(vurd-vurdering())>diff7)  
		    fprintf(fp," final%d and vurd %d %d ",hash.hash_score_final, vurd, vurdering());

         //if (abs(vurd-best_score[ply_1])<-6)   // 6...  disabled by -6
		    //{best_score[ply]=(vurd+best_score[ply_1]) / 2;
			 //make_move_status=score_is_found; change_black_white();
             //if (discztrace>0 and ply<=discztrace) 
				//fprintf(fp," ScAgreeSel=%d", best_score[ply]);
			 //goto make_move_slut;
		    //}

		 if (magic==2) sel_vurd_done[ply]=1; 
		 is_this_a_sel_ply[ply]=1;
         if (ply equal first_sel_ply) sel_search_score[ply] = 23456;
         if (magic equal 23) gem_sel_vurd[ply]=vurd; 
		  
         scoretohash=vurd; plus3=3; 
                                   
				{ if (magic!=34) mms[ply]=vurd;  // skiftet igen 18 maj 2012   
			             if (ply==1) move_value[0] [move_pointer[0]]=vurd;  // ply is never 1 at last ply  JO!!    mv0x
                         //if (info_out > 0 and ply==1)
                         //   printf(" movevalue[0]=%d ",vurd);
                         if (info_out > 0 and ply==1)
                            printf(" v-sel=%d ",vurd);   //   (v-sel)mms[1]=%d
                }


         if ((wh_bl equal white and vurd>best_score[ply]) or   // vender rigtigt!
             (wh_bl equal black and vurd<best_score[ply])      // vender rigtigt!
            )
           {best_score[ply]=vurd;}  // opdat-_hash(fr, to, vurd, 2); }
//                                if (ply>1) {      ++ply; ++ply_1; opdat-_hash(fr, to, vurd, 2); --ply; --ply_1;}     }     // 07/01
         if (ply<=qtrace)
            {gem=best_score[ply]; best_score[ply]=vurd;
             printf("pl##06##"); print_line(); best_score[ply]=gem;
             printf(" (sel) "); 
            }

//       goto no_jubiii;    

         if (discztrace>0 and ply<=discztrace) 
				fprintf(fp," %d %d", best_score[ply], best_score[ply_1]);

         if (wh_bl equal black)   // vend...
           {if (best_score[ply]<=best_score[ply_1])  // and make2_move_status!=pseudo_move) // skal '=' med.... hmmmm
                {if (mms[ply_1]<vurd) 
					{mms[ply_1]=vurd;      new_best_move_only_mms();
                     if (ply<3) {move_value[0] [move_pointer[0]]=vurd; // mv0x
                                 if (bishoppair==26 and ply<3)
                                    printf(" mms[%d]&makeCO=%d ", ply_1, vurd);
						        }
                    }  	
				 goto jubiii;
			    }
            else goto no_jubiii;
           }
         else
           {if (best_score[ply]>=best_score[ply_1])  // and make2_move_status!=pseudo_move) // skal '=' med.... hmmmm
                {if (mms[ply_1]>vurd) 
					{mms[ply_1]=vurd;     new_best_move_only_mms();    //opdater best-move-fr/to???
                      if (ply<3) {move_value[0] [move_pointer[0]]=vurd; // mv0x
                                 if (bishoppair==26 and ply<3)
                                    printf(" mms[%d]&makeCO=%d ", ply_1, vurd);
						        }   
                    } 
                 goto jubiii;
				}
            else goto no_jubiii;
           }

jubiii:


//goto no_jubiii;

         make_move_status=make_cut_off;  // bedre med score-is-found?!
         change_black_white();                              
		 turn_sqavoid(false);  
         goto make_move_slut;

no_jubiii:


         if (ply equal (last_ply-1))
//		 if (ply equal (first_sel_ply+ant_sel_ply-1))	
	        {
			//{--first_sel_ply; 
			--last_ply;    
	         //gem_first_sel_ply[ply]=first_sel_ply; 
			gem_last_ply[ply]=last_ply;  ++tv_fsp_1; 
            if (discztrace>0 and ply<=discztrace) fprintf(fp," fsp-1=%d", first_sel_ply);


			}
        }




      }
   else {sel_ply_now=false;

        }

l1:
   only_recapture=false;     // bruges til at udvlge selektive trk



   tv_non_sel_move=0;





//	if ((int)tv_nodes % 5000 = 0)  press_any_key_to_continue(); 

if (dotest==1) {
if (move_pointer[ply]!=0) {printf(" move-pointer ikke nul... "); shop();}
               }






   turn_sqavoid(false);  
   make_move_array_extra();

if (dotest==2) {
   if (sq[b5]==w_b and attack_w_min[b5]==w_b)
		{
            printf("pl##07##"); print_line();    show_board();
            printf(" *** error b5 *** ");   press_any_key_to_continue(); 
        }
               }

   if (mobilitet[ply]==0 and is_this_a_sel_ply[ply]==1) 
		{mms[ply]=vurd;  // hmmmmmmmmmmmmmmm
         if (discztrace>0 and ply<=discztrace) fprintf(fp," ///No-sel-moves///");
	    }
 // bliver ikke gjort hvis der er pseudo-legal moves...

   change_black_white();
   //if (iteration equal 0 and make2_move_status!=pseudo_move)    // 2.11
     //{if (mobilitet[ply]>0)
        //{if (wh_bl equal intern)
           //{mobili=msmoves();
            //if (mobili equal 0) mobili=1;
            //else if (mobili>mobilitet[ply]) mobili=mobilitet[ply];
            //mate_sch_pos[ply] = mate_sch_pos[ply_1] / (double)mobili;
           //}
         //else mate_sch_pos[ply] = mate_sch_pos[ply_1]/(double)mobilitet[ply];
        //}
      //else mate_sch_pos[ply] = mate_sch_pos[ply_1];
     //}

   if (huskselply==true and tv_non_sel_move>0) realmoves[ply]=123;  // probably no stalemate
mm_pseudo: 
   if (make2_move_status equal pseudo_move) {++tv_pseudo_moves;
		if (discztrace>0 and ply<=discztrace) fprintf(fp," pseudomove");
		                                    }

make_move_slut:

 if (discztrace>0 and ply<=discztrace and make_move_status==score_is_found) 
		fprintf(fp," scFnd %d %d", best_score[ply], best_score[ply_1]);
 if (discztrace>0 and ply<=discztrace and make_move_status==make_cut_off) fprintf(fp," makeCO");

	if (make_move_status==score_is_found    //  or make_move_status==make_cut_off
		and make2_move_status!=pseudo_move
	   )       
/*
	   {mms[ply]=best_score[ply]; scoretohash=best_score[ply];
        if (ply==1) {move_value[0] [move_pointer[0]]=mms[1];   // mv0x                 
                     if (bishoppair==26)
                          printf(" mv[0]&scoreFound=%d ",mms[1]);  
		            }
	   }
*/


       {mms[ply]=best_score[ply];

         if (wh_bl equal white)  // vendes om???? hmmmmmm
           {if (best_score[ply]<=best_score[ply_1])  // and make2_move_status!=pseudo_move) // skal '=' med.... hmmmm
                {
				 //if (mms[ply_1]<vurd) 
					//{mms[ply_1]=vurd;  //opdater best-move-fr/to???
                     //if (ply<3) {move_value[0] [move_pointer[0]]=vurd; // mv0x
                                 //if (bishoppair==26 and ply<3)
                                    //printf(" zumms[%d]&makeCO=%d ", ply_1, vurd);
						        //}
                    //}  	
				 goto zubiii;
			    }
            else goto no_zubiii;
           }
         else
           {if (best_score[ply]>=best_score[ply_1])  // and make2_move_status!=pseudo_move) // skal '=' med.... hmmmm
                {
				 //if (mms[ply_1]>vurd) 
					//{mms[ply_1]=vurd;
                      //if (ply<3) {move_value[0] [move_pointer[0]]=vurd; // mv0x
                                 //if (bishoppair==26 and ply<3)
                                    //printf(" zumms[%d]&makeCO=%d ", ply_1, vurd);
						        //}   
                    //} 
                 goto zubiii;
				}
            else goto no_zubiii;
           }

zubiii: 

goto end_zubiii;   // indlagt i 3.99 - gør timetest dobbelt så langsom


//		if (discztrace>0 and ply<=discztrace) fprintf(fp," zubiiiMakeCO%d", hash.hash_score_final);
//        scoretohash=best_score[ply];  // indlagt i 3.99 - samme tid i timetest
//         make_move_status=make_cut_off;  

////	    new_best_move_only_mms();   // indlagt i 3.99 - ply sættes op først? 

////         change_black_white(); turn_sqavoid(false);
//		goto end_zubiii;

no_zubiii:

goto end_zubiii;    // indlagt i 3.99 - gør timetest dobbelt så langsom 


//        mms[ply]=best_score[ply];  
 
////		new_best_move_only_mms();   // indlagt i 3.99 - ply sættes op først? - samme tid i timetest 
//// winmerge viser at dette ikke ændrer noget...
		
//		scoretohash=best_score[ply];
//        if (ply==1) {move_value[0] [move_pointer[0]]=mms[1];   // mv0x                 
//                     if (bishoppair==26)
//                          printf(" mv[0]&scoreFound=%d ",mms[1]);  
//		            }
end_zubiii:
		;
       }




// not here    gem_first_sel_ply[ply]=first_sel_ply; gem_last_ply[ply]=last_ply;
                
   ++tv_nodes; change_black_white();

  }

void undo_move()
  { char fr, to, to_9_10_11, promote_piece, work_ep, wfinal; // char move_skipped;   
    char wfr, wto, ch2, ch3, narrow;  
   int wscore;

//   vurd_node=-1;


   tv_nodes_old=0; readsw=66;       // find1 
//		fprintf(fp,"\n");
   if (discztrace>0 and ply<=discztrace) fprintf(fp,"\nUP(%d)", ply);
   
     
   if (make2_move_status==pseudo_move) goto after_opdat_hash;
   
      

   if (scoretohash!=31111) 
     {
			
//       if (   (sq[best_move_fr[ply]]>=w_p and wscore<best_score[ply]) or 
//	           (sq[best_move_fr[ply]]<=b_p and wscore>best_score[ply])   ) 
//                {wscore=best_score[ply]; wfinal=2;
//                 if (discztrace>0 and ply<=discztrace) fprintf(fp,"Hbs(sth):%d", wscore);			  
//		       }   // happens[0]='b';}
//       else


		 {wscore=scoretohash; wfinal=1;  // wfinnal var 78 i denne linie 
//        wfinal+=plus3;// extra 3 if no selektive moves were tried    // new here 30-06-2012
//        plus3=0;   // new here 30-06-2012
   if (discztrace>0 and ply<=discztrace) fprintf(fp,"<sth>:%d", wscore);
         }
///	else {wscore=best_score[ply]; wfinnal=1;}
///	else {wscore=mms[ply]; wfinnal=1;}  

	} 

 
    else {if (mms[ply]<=int_max and mms[ply]>=int_min             //   and ply>88  // very bad with this 
                                     ) {wscore=mms[ply]; wfinal=-99;
   if (discztrace>0 and ply<=discztrace) fprintf(fp,"-mms:%d", wscore);		
		                                               }  
          else {wscore=best_score[ply]; wfinal=2;
   if (discztrace>0 and ply<=discztrace) fprintf(fp,"Hbs:%d", wscore);			  
		       }   // happens[0]='b';}
		 }



        wfinal+=plus3;// extra 3 if no selektive moves were tried   // split here 30-06-2012
	if (is_this_a_sel_ply[ply]==1) wfinal+=10; // extra 10 at a selektive ply   // split here 30-06-2012  
	 plus3=0;   
	 
//	  if (make2_move_status!=pseudo_move and sq[c4]==w_q and attack_w_min[c3]==8)
//                                      {printf(" undo30-move-WQ-c4 and c3 not covered"); shop();}
	 



        if (wfinal==5) happens[0]='5'; if (wfinal==17) happens[0]='7';
       
        if (wfinal!=4 and wfinal!=14 and wfinal!=-99)  // these are ok 
         {
          if ( undonr==-21
            or 
			undonr==-22
            //or undonr==-23
            or undonr==-24
            or undonr==-25
            or undonr==-26
            or undonr==-27
            or undonr==-28
            or undonr==-29
            or undonr==-30
            or undonr==-40  // never hashwrite from mainline... fix that
           )
    if (ply>88) // disabled
              wfinal=undonr; // score will not be used when swhash==78
          }







	 
	if (discztrace>0 and ply<=discztrace
//		             and ply<first_sel_ply 
		             and hash.hash_depth==fnhashdepth()
		 and gemvurd!=intmax100 and wscore!=0 and (wfinal==14 or wfinal==wfinal_nr4) and abs(gemvurd-wscore)>10)   
	   {fprintf(fp," diff final%d gemvurd %d og wscore %d før opdat-hash", wfinal, gemvurd, wscore);}
	if (dotest==7 
//		             and ply<first_sel_ply 
		             and hash.hash_depth==fnhashdepth()
		   and gemvurd!=intmax100 and wscore!=0 and (wfinal==14 or wfinal==wfinal_nr4) and abs(gemvurd-wscore)>10)   
	   {printf("diff final%d gemvurd %d og wscore %d før opdat-hash", wfinal, gemvurd, wscore); shop();}
//     ++ply; ++ply_1; 
//     opdat-_hash(best_move_fr[ply_1], best_move_to[ply_1], best_score[ply_1], 1); // finnal was 11

   if (//make2_move_status!=pseudo_move and
//       and ((ply<=iteration) or (move_pointer[0]<3)) //+ant_sel_ply)    
		swhash>0		
	  ) 
          opdat_hash(best_move_fr[ply], best_move_to[ply], wscore, wfinal); // finnal was 11 
//     --ply; --ply_1;
  //   finnal score 
after_opdat_hash:
   scoretohash=31111;
   
   
   if (dotest==3 and score78[ply]!=31000 and ply<iteration and abs(score78[ply]-best_score[ply])>300)
      {printf(" score78=%d and best-score=%d ", score78[ply], best_score[ply]); 
	   //screen_hash_write();
	   shop();
	  }
   
   
   
   

if (ply==0) {  happens[0]='U';
   printf("\n UNDO-MOVE nodes=%.0f ", tv_nodes); 
	printf("pl##08##"); print_line();
	press_any_key_to_continue();
	                }


   --ply; --ply_1; change_black_white();
   make_move_status=normal_move; make2_move_status=normal_move;

//	   if (discztrace>0 and ply<=discztrace) fprintf(fp," (realm: %d %d %d %d %d %d %d %d)"
//			,realmoves[0] ,realmoves[1] ,realmoves[2] ,realmoves[3] ,realmoves[4]
//			,realmoves[5] ,realmoves[6] ,realmoves[7] 	
//			); 

/* take the move back on the board */
   fr=move_fr[ply][ move_pointer[ply]];
   to=move_to[ply][ move_pointer[ply]];
//frc-jn - by castle change h8 to g1, a8 to c1, a1 to c8 and h1 to g8


   first_sel_ply=gem_first_sel_ply[ply]; last_ply=gem_last_ply[ply];

   if (nullmove[ply]<99)
      {//first_sel_ply-=nullmove[ply];
       //last_ply-=nullmove[ply];
       nullmove[ply]=99;
       goto nm;
      }

   sq[fr]=move_fr_before[ply];
   if (to>h8) /* ved forvandling skal to-feltet beregnes */
     {unpack_promotion(&to, &to_9_10_11, &promote_piece);
      to=fr + wh_bl * to_9_10_11;
      
	  if ((to<a8 and to>h1) or 
           (sq[fr]!=w_p and sq[fr]!=b_p) or
            (sq[fr]==w_p and to<a8) or
           (sq[fr]==b_p and to>h1) or
            (fr>h7 or fr<a2) or
             (fr>h2 and fr<a7)
          )
           {printf(" unpack-promotion....... "); shop();}  


      add_pili(&fr, &sq[fr]);                                     //hmmmmmm
      delete_pili(&to, &sq[to]/*&move_to_before[ply] &promote_piece*/);//hmmmmmm
     }
   else change_pili(&to, &fr, &sq[fr]);
   sq[to]=move_to_before[ply];



   if (sq[to] != sq_empty) add_pili(&to, &sq[to]);

 
//frc-jn - make something like.... 
//   if (to equal h8(see earlier note) and sq[frc-kingstartsquare] equal w_k)
//      {sq[loop those between k and r]=sq_empty; sq[frc_kingsiderookstartsquare]=w_r; change_castle_pili(f1...., h1...., w_r);};  
   if (fr equal e1 and to equal g1 and sq[e1] equal w_k)
      {sq[f1]=sq_empty; sq[h1]=w_r; change_castle_pili(f1, h1, w_r);};
   if (fr equal e1 and to equal c1 and sq[e1] equal w_k)
      {sq[d1]=sq_empty; sq[a1]=w_r; change_castle_pili(d1, a1, w_r);
      };
   if (fr equal e8 and to equal g8 and sq[e8] equal b_k)
      {sq[f8]=sq_empty; sq[h8]=b_r; change_castle_pili(f8, h8, b_r); };
   if (fr equal e8 and to equal c8 and sq[e8] equal b_k)
      {sq[d8]=sq_empty; sq[a8]=b_r; change_castle_pili(d8, a8, b_r);};




   if (chess_variant == wildcastle) {
                     
  if (fr equal d1 and to equal g1 and sq[d1] equal w_k)
      {sq[f1]=sq_empty; sq[h1]=w_r; change_castle_pili(f1, h1, w_r);};
  
 //  if (fr equal d1 and to equal c1 and sq[d1] equal w_k)
 //     {sq[d1]=sq_empty; sq[a1]=w_r; change_castle_pili(d1, a1, w_r);
  //    };
 
   if (fr equal d8 and to equal g8 and sq[d8] equal b_k)
      {sq[f8]=sq_empty; sq[h8]=b_r; change_castle_pili(f8, h8, b_r); };
  
  // if (fr equal d8 and to equal c8 and sq[d8] equal b_k)
  //    {sq[d8]=sq_empty; sq[a8]=b_r; change_castle_pili(d8, a8, b_r);};
      
}
   
   if ((sq[fr] equal w_p * wh_bl) and (abs(to - fr) != 20))
     {if (//tablin[to] != tablin[fr] a little slower than...
              abs(to - fr) != 10       and sq[to] equal sq_empty) // e.p.
         {work_ep=to - 10 * wh_bl;
          sq[work_ep] = b_p * wh_bl;      // set in the pawn
          add_pili(&work_ep, &sq[work_ep]);
         }
     }

   if (best_score[ply] equal start_best_score[ply+1])     // hmmmmmmmmmmmmmm
            if (discztrace>0 and ply<=discztrace) fprintf(fp,"Once-mpt=125 ");
//          move_pointer[ply]=125;
//   else 
        {//move_skipped=false;     // can move_skipped be removed...
		 next_move:		                               // find1
		 ++move_pointer[ply]; // point at the next move

		 //if (move_fr [ply][move_pointer[ply]] equal 3) {move_skipped=true; goto next_move;} // 3 is from prevalue
         // virker ikke - ?????

         if (move_fr [ply][move_pointer[ply]] equal stop) {}
  
 /*
		    {if ((move_skipped==false) and (swhash==79 or swhash==78)) 
// ud 23-11-2011{++ply; ++ply_1; opdat-_hash(1, 1, mms[ply_1], 11); --ply; --ply_1;}  // finnal score 
                {++ply; ++ply_1; 
				 opdat-_hash(best_move_fr[ply_1], best_move_to[ply_1], best_score[ply_1], 1); // finnal was 11 
				 --ply; --ply_1;
			    }  // finnal score 
                    
		    } 
*/

         else    // this is not really seldelay, but.....
		  {//if (sq[move_fr [ply][move_pointer[ply]]] >0 and wh_bl==black) happens[2]='F';
          //if (sq[move_fr [ply][move_pointer[ply]]] >0 and wh_bl==white) happens[3]='O';   'O' kommer ud.....
	        if      ((ply-first_sel_ply)<4) narrow=0;
	        else if ((ply-first_sel_ply)<8) narrow=1;
            else                            narrow=2;	
//         narrow=-5;  	 

            if 
        ( (mms[ply]>int_min and mms[ply]<int_max)   


            and 	
			
			 ((is_this_a_sel_ply[ply]==1 and magic!=46 and 				
				(((ply>(first_sel_ply+ant_sel_ply+1)) and  move_pointer[ply]>3) // checksearch 
			 or  ((ply>(first_sel_ply+ant_sel_ply+5)) and move_pointer[ply]>2)
//			 or  ((ply>=first_sel_ply)                and move_pointer[ply]>5)
			    )
			  )


		
	 
///*
             or
               (//ply<(first_sel_ply+4) and 
					ply>=first_sel_ply and is_this_a_sel_ply[ply]==0 and
					move_pointer[ply]>0 and //move_to [ply][move_pointer[ply]]<=h8 
				    //and sq[move_to [ply][move_pointer[ply]]]==sq_empty and 
                    king_in_check[ply] equal false and 
                 (
				  (wh_bl==white and    
//				  (wh_bl==black and   // REVERSED  
                     best_score[ply]>(intmin100) 
                   and 
(
      (move_pointer[ply]>(4-narrow) and move_value[ply][move_pointer[ply]]<-50)
   or (move_pointer[ply]>(3-narrow) and move_value[ply][move_pointer[ply]]<-200)
   or (move_pointer[ply]>(2-narrow) and move_value[ply][move_pointer[ply]]<-400)

    // we jump out even though the move move is a capture...... hmmmmmm
						
)



//move_pointer[ply]>3 and
//mms[ply]<=int_max and mms[ply]>=int_min  


	
						
	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
//(men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75)<best_score[ply]				  
				  )			
				  
				 
                    or    

                 (
				  wh_bl==white and 
move_to [ply][move_pointer[ply]]<=h8 
				    and sq[move_to [ply][move_pointer[ply]]]==sq_empty and  
w_materiel[ply]-b_materiel[ply]+75<best_score[ply]
	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
				  )			
				  
				 
                    or    

                 (
				  wh_bl==white and 
move_to [ply][move_pointer[ply]]<=h8 
				    and sq[move_to [ply][move_pointer[ply]]]!=sq_empty and  
men_value[sq[move_to [ply][move_pointer[ply]]] * -1]+w_materiel[ply]-b_materiel[ply]+75<best_score[ply]
	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
				  )			
				  				 
                    or
    
                  (wh_bl==black and      
//	              (wh_bl==white and     // REVERSED
                     best_score[ply]<(intmax100) 
                   and 
(
      (move_pointer[ply]>(4-narrow) and move_value[ply][move_pointer[ply]]>+50)
   or (move_pointer[ply]>(3-narrow) and move_value[ply][move_pointer[ply]]>+200)
   or (move_pointer[ply]>(2-narrow) and move_value[ply][move_pointer[ply]]>+400)
 
    // we jump out even though the move move is a capture...... hmmmmmm
					
)	
						 



//move_pointer[ply]>3 and
//mms[ply]<=int_max and mms[ply]>=int_min  




//(men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75)<best_score[ply]

	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
				  )	

				 
                    or    

                 (
				  wh_bl==black and 
move_to [ply][move_pointer[ply]]<=h8 
				    and sq[move_to [ply][move_pointer[ply]]]==sq_empty and  
w_materiel[ply]-b_materiel[ply]-75>best_score[ply]
	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
				  )			
				  
				 
                    or    

                 (
				  wh_bl==black and 
move_to [ply][move_pointer[ply]]<=h8 
				    and sq[move_to [ply][move_pointer[ply]]]!=sq_empty and  
w_materiel[ply]-b_materiel[ply]-men_value[sq[move_to [ply][move_pointer[ply]]] ]-75>best_score[ply]
	and is_move_a_check(&move_fr [ply][move_pointer[ply]], &move_to [ply][move_pointer[ply]]) equal false
				  )			
	







				 )				
			   )
//*/
/*

	 {if 
		((men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75)>best_score[ply])
			 return 20;
      else if (discztrace>0 and ply<=discztrace)
        {wfr=*fr; wto=*to;
         sq120_to_koordinat(&wfr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&wto, &ch2, &ch3);
         fprintf(fp,"%1c%1c skippes",'a' - 1 + ch2, '0' + ch3);
         fprintf(fp,"(men=%d score=%d ", men_value[sq[*to] * -1], best_score[ply]);
	     fprintf(fp,"w=%d b=%d ", w_materiel[ply], b_materiel[ply]); 
         fprintf(fp,"mat=%d)", men_value[sq[*to] * -1]+w_materiel[ply]-b_materiel[ply]+75);
        }  
     }
				*/

             )
         )
			     {//move_skipped=true; 
			     
//			     				if (discztrace>0 and ply<=discztrace)
//        {wfr=move_fr [ply][move_pointer[ply]]; wto=move_to [ply][move_pointer[ply]];
//         sq120_to_koordinat(&wfr, &ch2, &ch3);
//         fprintf(fp," Q%1c%1c",'a' - 1 + ch2, '0' + ch3);
//         sq120_to_koordinat(&wto, &ch2, &ch3);
//         fprintf(fp,"%1c%1c,",'a' - 1 + ch2, '0' + ch3);   // %1c%1c=prevalSkip,
//         fprintf(fp,"%d ", move_value[ply][move_pointer[ply]]);
//        }  		
				  goto next_move;
                     
			     }  // set move_pointer to......
		  else
         	if (ply<first_sel_ply or            is_this_a_sel_ply[ply]==0 or magic==11 or
                 (((wh_bl==white) and ((ply<=(first_sel_ply+1) and move_value[ply][move_pointer[ply]]>-50)
                                         or (move_value[ply][move_pointer[ply]]>-50)  // +50 - all checks...
				                      )
				  )
                    or        
                  ((wh_bl==black) and ((ply<=(first_sel_ply+1) and move_value[ply][move_pointer[ply]]<50)
						// (50% mod dab2.32JA med white(forkert) her    
                                          or (move_value[ply][move_pointer[ply]]<50)   // -50
				 		              )		
		          )
				 )				
			   );  // ok move
		    else {				if (discztrace>0 and ply<=discztrace)
        {wfr=move_fr [ply][move_pointer[ply]]; wto=move_to [ply][move_pointer[ply]];
         sq120_to_koordinat(&wfr, &ch2, &ch3);
         fprintf(fp," %1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&wto, &ch2, &ch3);
         fprintf(fp,"-%1c%1c,",'a' - 1 + ch2, '0' + ch3);   // %1c%1c=prevalSkip,
         fprintf(fp,"%d ", move_value[ply][move_pointer[ply]]);
        }  		
				  goto next_move;
                 }    
          }
	}

nm: // jump to here for a nullmove
;
  }



void print_best_move_ply_zero(int I_play)
{   char wto7, wto_9_10_11, wpromote_piece, prom;
   char tegn[16] = "";
   prom=' '; wto7=best_move_to[0];
     
   
   
   if (wto7>h8)
         {unpack_promotion(&wto7, &wto_9_10_11, &wpromote_piece);

		  if (best_move_fr[0]>h6)  wto7=best_move_fr[0] + wto_9_10_11; 
		  else                     wto7=best_move_fr[0] - wto_9_10_11;
 //         wto=best_move_fr[0] + wto_9_10_11 * wh_bl;   // does not work in the faulty DevCpp ???

          prom=tolower((unsigned char)men_letter[wpromote_piece]);
         }
   if (I_play equal true and status!=self_play)
      {
              
             
               ////////////////////////// - JA
              my_best_score = best_score[0];
              if(intern == black) my_best_score *=-1;
              
              
              ///////////// offer draw //////////////
              
             
             if (!variant && resign_on) {
                           
              if (mpc == 200 || mpc == 220 || mpc == 240 || mpc == 260 ||
                  mpc == 280 || mpc == 300 || mpc == 320 || mpc > 340 ) {
                        
                  draw_offer = true;
                 
                  if (draw_offer && my_best_score <= 0) {
                        printf("offer draw\n");
                        draw_offer = false;
                        }
                        } 
             
              
            
           
           
           if  (my_best_score > -RESIGNTHRESHOLD) {
                resigncounter = 0;
                }else{                                      
                if (resigncounter > 1) printf("Dabbaba thinking about resigning\n");
                resigncounter++;                
                }
                if (resigncounter == 3) {
                printf("Dabbaba resigns\n");
                printf("computer resigns\n"); 
                return;        				
			}
                   
                   }
                   
               if(intern == white && wh_bl equal white || 
                  intern == black && wh_bl equal black) { 
                 
             
               if (!analyze_on) {
                // delivers the move to Arena
           //  strcpy(tegn,"\nmove ");  // delivers the move to Arena  // unsafe. causes buffer overflow in GCC
               strlcpy(tegn,"\nmove ",sizeof(tegn));         // safe version using custom 'strlcpy' command
               }else{
               printf("\n");
              }
                                
                                        }
                           
     //  printf("%d%s",(1+((mpc/*-1*/)/2)),tegn);
     printf("%s",tegn);
   if (icc) printf("tellics whisper kibitz %d%s",(1+((mpc/*-1*/)/2)),tegn); 
       
    move_count ++;  
       
       }
               
               
         if (sq[best_move_fr[0]] equal sq_empty)  print_kqrbnp(sq[wto7]);
   else                                     print_kqrbnp(sq[best_move_fr[0]]);
   print_a1_h8(&best_move_fr[0]);

   
   
   if (save_games equal true and I_play equal true)
      pgn_a1_h8(&best_move_fr[0]);
   
  // dette med - og x gr vist kun til sidst(I-play).....
   if (sq[best_move_fr[0]] != sq_empty)
     {
     if (!xboard) {
     if (sq[wto7] equal sq_empty)                       
     printf("-");
     else                                               printf("x");
     }
     }




   print_a1_h8(&wto7);    // gives garbage with DecCpp.......?

//     if (best_move_to[0]<=h8)    print_a1_h8(&best_move_to[0]); // normal move
//     else print_a1_h8(&wto7); // we have to use this with promotion-moves....... but it fails...

 

   if (save_games equal true and I_play equal true)
      {pgn_a1_h8(&wto7);
       fprintf(pgn,"%c ",prom);
       if ((mpc+1) % 10 equal 0 and evermoves_160!=16) fprintf(pgn,"\n");
      }
  
   printf("%c",prom);

   
   I_play = false;
   
   
   
   
}

int mate_found()
{      if ((intern==white and best_score[0]>(intmax100)) or
           (intern==black and best_score[0]<(intmin100))) return true;
       else                                                 return false;
}





void opdat_hash( char ifr,  char ito,  int score,  char ifinal)
{   char fr, to, final; //, surprise; //, zz; // int wscore;

   fr=ifr; to=ito;


   if (swhash>0 and (score>(int_max) or score<(int_min)) )
	{if (discztrace>0 and ply<=discztrace) fprintf(fp," (HwriteFejlScore=%d", score);
	 if (dotest==6) {printf(" (HwriteFejlScore=%d", score); shop();}
//NHH	 happens[12]='B'; //goto efter_skriv;
	} 
//		 


   if (/* 22/12ply_1<=plydyb  and */ swhash>0   //   and p[ply].swnullhash==0
		            //and (//(ifinnal==0) or
////		                 (score<=(intmax100) and score>=(intmin100))     // to avoid uninitialised mms-value
		                 //(score<=(int_max) and score>=(int_min))     // to avoid uninitialised mms-values......
			            //)
                    and (nullmoveinthisline[ply] equal false or swhash==79)  
      )
 {     happens[1]='1';


	   //if (ifinnal!=11) {
          //if (move_fr [ply_1][move_pointer[ply_1]+1] equal stop) finnal=1;
          //else                                                   finnal=0;}

//       if (ply>iteration) goto ej;


	   final=ifinal;

//	   if (swhash==88) finnal=1;
//	   if (ifinnal equal 2) finnal=2; // not used now 

   if (hash.hash_idx!=p[ply].hash_idx or hash.hash_idx!=p[ply].hash_idx or hash.hash_idx2!=p[ply].hash_idx2)
    {
       uli_id_index=p[ply].hash_idx & hash_maxindex;
       read_hash(uli_id_index);   // destroys adjusting of mate-scores. no......
     if (discztrace>0 and ply<=discztrace) 
        {print_hash_read();
//		 if (printhash equal 1) fprintf(fp,"(ply.hash %12d %12d)", p[ply].hash_id, p[ply].hash_idx);
		}
     }


//	   wscore=hash.hash_score;

//   if (finnal==7) {finnal=1; goto opdat;}


//       if (hash.hash_fr equal hash.hash_to /*and ifinnal!=11*/) 
    	if (hash.hash_fr equal 0) {++tv_hash_used_elem; goto opdat;} 

//	   if (hash.hash_id!=p[ply_1].hash_id or hash.hash_idx!=p[ply_1].hash_idx)
//			goto a_different_position;

// same position
//       if (ifinnal==11 and hash.hash_depth==(iteration-ply_1)) {finnal=1; goto opdat2;} // always same depth... hmmm
//       if (ifinnal==11) {goto ej;} // never executed....? hmmmmm

       if (mpc>(hash.hash_mpc)) goto opdat;  // earlier in the game - feb 2012 

//       if (mpc>(hash.hash_mpc+hash.hash_ply)) goto opdat;  // earlier in the game 
// hvorfor giver dette mærkelige scorer...?




// sikkert OK...
       if 
//			(
			(fnhashdepth()<hash.hash_depth)     
//            or  (   ((iteration-ply)==hash.hash_depth) // same depth
//				and (hash.hash_mpc<mpc or hash.hash_fr!=fr or hash.hash_to!=to)
//				) //  update mpc and/or move!
//          )     
//           goto opdat;  
         goto ej;  

 
   

//      if (hash.hash_fr!=fr or hash.hash_to!=to or hash.hash_score!=score)
            goto opdat; 


//  a_different_position:
//	   if (ifinnal==11) goto ej;



//       if (mpc>(hash.hash_mpc/*+hash.hash_ply*/)) goto opdat;  // earlier in the game 
// tag også hensyn til depth.....

// sikkert OK....
//       if ((iteration-ply_1+1/*+3*/)<hash.hash_depth) goto ej;  // not overwrite the result of a deep search.....
 // a problem if (iteration-ply_1+2) becomes negative?!    
  
//	   goto opdat; 


////       if (swhash==14 and ply>(iteration+1)) goto ej;
////	   if ((swhash==13 or swhash==113) and ply<=iteration) goto opdat;
////       if (swhash==13) goto ej;
////	   if (ifinnal equal 2) goto ej;
		// 21/12       if (ply_1==plydyb and hash.hash_mpc>mpc-2) goto ej;
// 21/12       if (hash.hash_ply<3 and hash.hash_ply<ply_1 and mpc==hash.hash_mpc)
// 21/12          goto ej; // gerne gemme de verste aht perm.brain
// 25/12      if (mpc-1>hash.hash_mpc /*or iteration-1>hash.hash_iteration*/)
////       if (mpc>(hash.hash_mpc+hash.hash_ply)   // earlier in the game 
////			or  (iteration-ply_1)>=hash.hash_depth)   // same depth or deeper      
////           goto opdat;
// 25/12       surprise=move_pointer[ply_1] / 8;
// 25/12       if (hash.hash_score_finnal equal 0 and finnal equal true) zz=2;
// 25/12       else                                                    zz=0;
// 21/12       if ((iteration-ply_1+surprise+zz)>=hash.hash_depth) goto opdat;
   ej:  if (discztrace>0 and ply<=discztrace) fprintf(fp," NoWrite"); 
		++tv_hash_ejskriv; goto efter_skriv;
   opdat:

//       if (hash.hash_fr==hash.hash_to or (fr>=a1 and fr!=to))
	   if (fr==0) fr=1; if (to==0) to=1; 
//		if (fr==0) fr=a4; if (to==0) to=h5;


  if (fr!=1 and (fr<a1 or fr>h8)) goto ej; 
//  if (fr<a1 or fr>h8) goto ej; 

//       if (ply>=first_sel_ply) 




 			//if (fr<a1 and hash.hash_fr<a1) hash.hash_fr=1;  // dette giver fr-is-wrong...???
 			//else if (fr>=a1) hash.hash_fr=fr; 
 			//if (to<a1 and hash.hash_to<a1) hash.hash_to=1;
 			//else if (to>=a1) hash.hash_to=to;

 			if (fr<a1 and hash.hash_fr<a1) fr=1;  // dette giver fr-is-wrong...???
 			else if (fr<a1) fr=hash.hash_fr; 
 			if (to<a1 and hash.hash_to<a1) to=1;
 			else if (to<a1) to=hash.hash_to;

 
	   if (hash.hash_score==score
		   and hash.hash_fr==fr 	
		   and hash.hash_depth==fnhashdepth()
           and hash.hash_mpc==mpc
		   and hash.hash_score_final==final
		   and hash.hash_ply==ply 	 
           and hash.hash_to==to 
          )
            goto ej; 


       hash.hash_fr=fr; hash.hash_to=to;                    // dette er ok  find1
       if (fr==0 or fr==stop or to==0) ++tv_hash_error; 
       
	   if (swhash<         -78      // much slower with +78 hmmmmmmm  gprof!!
	       //hash.hash_depth==fnhashdepth()
           //and hash.hash_mpc==mpc
		   and (hash.hash_score_final==wfinal_nr4 or hash.hash_score_final==14) 
		   and final!=wfinal_nr4 and final!=14
		   //and hash.hash_ply==ply 	 
          )
            goto keep_vurd_score;       

	   hash.hash_score=score;
//	   if (ifinnal==11) hash.hash_score=wscore; 
       hash.hash_score_final=final;       

keep_vurd_score:
       
       hash.hash_depth=fnhashdepth();   //   ++tv_hash_opdat;

//	   if (score>(intmax100)) hash.hash_score=score+ply_1;
//	   if (score<(intmin100)) hash.hash_score=score-ply_1;


 //  skriv:
       hash.hash_mpc=mpc; hash.hash_ply=ply;  // int to char gives a warning
                       hash.hash_id=p[ply].hash_id;      // equal....  nope
                       hash.hash_idx=p[ply].hash_idx;    // equal....  nope
                     hash.hash_idx2=p[ply].hash_idx2; 
//   opdat2:

       uli_id_index=hash.hash_idx & hash_maxindex;       // equal.....  nope

       if (discztrace>0 and ply<=discztrace) print_hash_write();    
       write_hash(uli_id_index);           ++tv_hash_skriv;
   efter_skriv:
	   ;
 }
}






void new_fail_opdat_hash( char ifr,  char ito,  int score,  char ifinal)
{   char fr, to, final; //, surprise, zz; // int wscore;

   fr=ifr; to=ito;

   if (discztrace>0 and ply<=discztrace and swhash>0 and
		(score>(int_max) or score<(int_min))
		) fprintf(fp," (HwriteFejlScore=%d", score);


   if (swhash>0  
		            and (
		                 (score<=(int_max) and score>=(int_min))     // to avoid uninitialised mms-values......
			            )
      )
 {     happens[1]='1';

	   final=ifinal;

       uli_id_index=p[ply].hash_idx & hash_maxindex;
       read_hash(uli_id_index);   // destroys adjusting of mate-scores. no......
       if (discztrace>0 and ply<=discztrace) 
        {print_hash_read();
//		 if (printhash equal 1) fprintf(fp,"(ply.hash* %12d %12d)", p[ply].hash_id, p[ply].hash_idx);
		}
       if (hash.hash_fr equal 0) {++tv_hash_used_elem; goto opdat;} 


       if (mpc>(hash.hash_mpc)) goto opdat;  // earlier in the game 

       if 
			(fnhashdepth()<hash.hash_depth)     
         goto ej;  
   

       goto opdat; 


   ej: 
//		if (fr>=a1 and hash.hash_fr<a1)
//		   {hash.hash_fr=fr; hash.hash_to=to; goto opdat3;}  // set finnal=0 ?!
		
		if (discztrace>0 and ply<=discztrace) fprintf(fp," NoWrite"); 
		++tv_hash_ejskriv; goto efter_skriv;

   opdat:

	   if (fr==0) fr=1; if (to==0) to=1; 

       if (fr!=1 and (fr<a1 or fr>h8)) {happens[0]='F'; goto ej;} 

       hash.hash_depth=fnhashdepth();   


 			if (fr<a1 and hash.hash_fr<a1) hash.hash_fr=1;
 			else if (fr>=a1) hash.hash_fr=fr; 
 			if (to<a1 and hash.hash_to<a1) hash.hash_to=1;
 			else if (to>=a1) hash.hash_to=to;

       hash.hash_mpc=mpc; hash.hash_ply=ply;  // int to char gives a warning
       hash.hash_id=p[ply].hash_id;  // equal....
       hash.hash_idx=p[ply].hash_idx;   // equal....
              hash.hash_idx2=p[ply].hash_idx2;   // equal....
       if (fr==0 or fr==stop or to==0) ++tv_hash_error; 

	   hash.hash_score=score;
       hash.hash_score_final=final;

//opdat3:
       uli_id_index=hash.hash_idx & hash_maxindex; // equal.....

       if (discztrace>0 and ply<=discztrace) print_hash_write();    
       write_hash(uli_id_index);           ++tv_hash_skriv;
   efter_skriv:
	   ;
 }
}


void new_best_move_only_mms()
  { //char ch2, ch3; //, finnal, surprise, zz;
   //int dum; 
//   gem_sel_vurd[ply_1]=30111; // hmmmmmm     // aktiveret ved dabxxx
// er gjort   mms[ply_1]=mms[ply];


   if     (ply==2 /*and qwer!=move_pointer[0]*/)     {move_value[0] [move_pointer[0]]=mms[2];   // mv0x       fjernet 8/11 2011  nej....
               
              if (bishoppair==26)
                 printf(" mv[0]&NBM***=%d ",mms[2]);
		       }

   if (discztrace>0 and ply<=discztrace) fprintf(fp," (NBM-mms(%d))", mms[ply]);

//   sel_search_score  [ply_1]=sel_search_score[ply];    // aktiveret ved dabxxx

   if (ply>1) {
       best_move_fr[ply_1]=move_fr   [ply_1][move_pointer[ply_1]];
       best_move_to[ply_1]=move_to   [ply_1][move_pointer[ply_1]];
              }

//   if (swhash != 0 and swhash != 111 and swhash != 11) opdat-_hash(best_move_fr[ply_1], best_move_to[ply_1], mms[ply], 0);
//     if (swhash != 0 and swhash != 111 and swhash != 11) 
//		opdat_hash(best_move_fr[ply_1], best_move_to[ply_1], best_score[ply], 0);
// best_score bruges fra dab368

   //if (ply equal 111)        // skal være 1 når new_best_move_only_mms() er tilrettet 


		//// kommer vi her når ply er 1????????????????

    //{		


    //if                       ((wh_bl==black and best_score[0]>(score_previous_move - 20)) or 
						      //(wh_bl==white and best_score[0]<(score_previous_move + 20)) 
                             //)
						       //extended_search_this_iteration=0;
						  //else extended_search_this_iteration=1+move_pointer[0];


		
	 //most_recent_best_score=best_score[0];
     //if (/*iteration>0 and*/ mate_ply equal -1 and mate_found() equal true
         //and mateinx equal 0)
         //mate_ply=iteration+1;
     //if (/*iteration>0 and*/ magic==23) matesearch_score=no_good_found;
 //// for at undg Bc4xf7+ (se badmoves) fundet i matesearch med score -200....
     //if (gameplay equal true and dummy_search equal false
         //and status!=everplay)
        //{writesecsofar_gi();
         //fprintf(gi,"best move so far: ");
         //sq120_to_koordinat(&best_move_fr[0], &ch2, &ch3);
         //fprintf(gi,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         //sq120_to_koordinat(&best_move_to[0], &ch2, &ch3);
         //fprintf(gi,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         //fprintf(gi,"   score: %d",best_score[0]);
        //}
     //if (discztrace>0)
        //{writesecsofar();
         //fprintf(fp,"best move so far: ");
         //sq120_to_koordinat(&best_move_fr[0], &ch2, &ch3);
         //fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         //sq120_to_koordinat(&best_move_to[0], &ch2, &ch3);
         //fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         //fprintf(fp,"   score: %d",best_score[0]);
        //}

      //nbm_iteration=iteration; 
     
     ////if ((info_out > 0) or (filztrace equal true) or (run_test==true) or
         ////(gameplay==true and gameplay_info==true and dummy_search==false
          ////and pb_on equal false))
        //if (dummy_search==false)
         //{dum=best_score[0];
	      //if (intern == black) dum *=-1;
          //dumdouble=henttid();

////      if (analyze_on) printf("\n%d %d %d %8.0f ", 40+iteration, my_best_score, secprmove, tv_nodes/40);
 ///*if (analyze_on)*/ if (info_out == 0) printf("\n%d %d %d %d ", (int)iteration, dum, (int)(timeusedthismove), (int)tv_nodes);
////        printf("\nbest move so far: ");
        //print_best_move_ply_zero(false);
        //printf(" %d/%d Ext=%d! ", move_pointer[0]+1, mobilitet[0], extended_search_this_iteration); 
			////    whbl %d prescore=%d     , wh_bl, score_previous_move);			
        //print_vurdering(best_score[0]);
        //if (info_out > 0) printf(" NBM "); 

////    if (magic equal 1 and swhash>0 and iteration >2)  { 
////	  mainline(true,  char undoply);    }    does not work - movepointers are reset...


        //if (magic equal 1)  // and info_out == 0)
        //{dum=vurdering();             
         //printf(" v=%d", dum);
		//if (iteration==3 and happens[0] != '.') printf(" OBS OBS OBS OBS: ");
    //if (iteration==3) printf(" TTT TTT TTT: ");

		//if (iteration==3) printf("( happens= %s)", happens);
							//printf(" %d/10", materiel_10_0);
							//printf(" sel=%d", ant_sel_ply);
         //if (vurd_h-vurd_f2!= 0) printf(" pawn=%d", vurd_h-vurd_f2);

////         if (vurd_g-vurd_f2 != 0) printf(" rook=%d", vurd_g-vurd_f2);
		 //if (vrook != 0) printf(" rook=%d", vrook);
		 //printf(" %d", vrp1+vrookstart); printf(" %d", vrp2+vrookstart); 
		 //printf(" %d", vrp3-vrookstart); printf(" %d", vrp4-vrookstart); 
         //if (vurd_e2-vurd_e != 0) printf(" mob=%d", vurd_e2-vurd_e);
 ////        if (vurd_c-vurd_b != 0) 
		 //if (wkingsaf!=80 or bkingsaf!=-80)
					//printf(" saf=%d (%d,%d)", vurd_c-vurd_b, wkingsaf, bkingsaf);
         //if (vbonus != 0) printf(" bonus=%d", vbonus);
         //if (vurd_d-vurd_f != 0) printf(" nearK=%d", vurd_d-vurd_f);
         //if (vurd_f2-vurd_e2 != 0) printf(" cen=%d", vurd_f2-vurd_e2);
         //if (vurd_e-vurd_d != 0) printf(" pin/cov=%d ", vurd_e-vurd_d);
         //if (vurd_j-vurd_i != 0) printf(" endg=%d ", vurd_j-vurd_i);
         //if (vurd_g2-vurd_g != 0) printf(" 3paw=%d", vurd_g2-vurd_g);
         //if (vurd_i-vurd_g2 != 0) printf(" QbackOp=%d ", vurd_i-vurd_g2);
         //if (vurd_a2-vurd_a != 0) printf(" opn=%d", vurd_a2-vurd_a);
         //if (vurd_b-vurd_a2 != 0) printf(" rnd=%d", vurd_b-vurd_a2);
         //if (vurd_f-vurd_c != 0) printf(" bhp=%d", vurd_f-vurd_c);
         //if (vurd_a != 0) printf(" mat=%d", vurd_a);
        //}

////		if (info_out == 0)
        //printf(" n=%.0f", tv_nodes);  
 ////       printf(" count=%d ", count_here1);      
        //printf(" time=%.2f", (timeusedthismove)/100);
        //if (timeusedthismove>0) printf(" N/S=%.0f", 100*tv_nodes/timeusedthismove);

////		printf(" timeused=%f  timemovestarttime=%f", timeused, timemovestart);
////        printf(" time=%d time-opponent=%d", max_time, time_left_opp); 
         //}
     //if (mateinx>0 and mate_found() equal true)
       //{
        //matelvl_score=best_score[0];
        //if (best_score[0]>0) best_score[0]-=1; else best_score[0]+=1;
        //matelvl_fr=best_move_fr[0]; matelvl_to=best_move_to[0];
       //}
    //}
 
  
  }

void show_delvurderinger()
{int dum;

        {dum=vurdering();             
		  if (dotest>0 and tv_nodes>0) {attacknr=5; tjek_attack(); }            
         printf(" v=%d", dum);
		if (iteration==3) printf("( happens= %s)", happens);
							printf(" %d/10", materiel_10_0);
							printf(" sel=%d", ant_sel_ply);
         if (vurd_h-vurd_f2!= 0) printf(" pawn=%d", vurd_h-vurd_f2);

//         if (vurd_g-vurd_f2 != 0) printf(" rook=%d", vurd_g-vurd_f2);
//		 if (vrook != 0) 
		     printf(" rook=%d", vrook);
		 printf(" %d", vrp1+vrookstart); printf(" %d", vrp2+vrookstart); 
		 printf(" %d", vrp3-vrookstart); printf(" %d", vrp4-vrookstart); 
         if (vurd_e2-vurd_e != 0) printf(" mob=%d mo=%d freesq=%d m100=%d", vurd_e2-vurd_e, mobility, mobility_free_sq, m100);
 //        if (vurd_c-vurd_b != 0) 
		 if (wkingsaf!=80 or bkingsaf!=-80)
					printf(" saf=%d (%d,%d)", vurd_c-vurd_b, wkingsaf, bkingsaf);
         if (vbonus != 0) printf(" bonus=%d", vbonus);
         if (vurd_d-vurd_f != 0) printf(" nearK=%d", vurd_d-vurd_f);
         if (vurd_f2-vurd_e2 != 0) printf(" cen=%d", vurd_f2-vurd_e2);
         if (vurd_e-vurd_d != 0) printf(" pin/cov=%d ", vurd_e-vurd_d);
         if (vurd_j-vurd_i != 0) printf(" endg=%d ", vurd_j-vurd_i);
         if (vurd_g2-vurd_g != 0) printf(" 3paw=%d", vurd_g2-vurd_g);
         if (vurd_i-vurd_g2 != 0) printf(" QbackOp=%d ", vurd_i-vurd_g2);
         if (vurd_a2-vurd_a != 0) printf(" opn=%d", vurd_a2-vurd_a);
         if (vurd_b-vurd_a2 != 0) printf(" rnd=%d", vurd_b-vurd_a2);
         if (vurd_f-vurd_c != 0) printf(" bhp=%d", vurd_f-vurd_c);
         if (vurd_a != 0) printf(" mat=%d", vurd_a);
        }

}



void new_best_move()
  { char ch2, ch3, x2, x; //, finnal, surprise, zz;
   int dum, improved; 
   gem_sel_vurd[ply_1]=30111; // hmmmmmmm
   best_score  [ply_1]=best_score[ply];

   if     (ply==2 /*and qwer!=move_pointer[0]*/) {move_value[0] [move_pointer[0]]=mms[2];   // mv0x       fjernet 8/11 2011  nej....
               
               if (bishoppair==26)
                 printf(" mv[0]&NBM=%d ",mms[2]); // mms ved cut-off; ellers best-score?!
		       }

   if (discztrace>0 and ply<=discztrace) fprintf(fp," NBM(%d)", best_score[ply]);

   sel_search_score  [ply_1]=sel_search_score[ply];


   best_move_fr[ply_1]=move_fr   [ply_1][move_pointer[ply_1]];
   best_move_to[ply_1]=move_to   [ply_1][move_pointer[ply_1]];

   //if (swhash != 0 and swhash != 111 and swhash != 11) 
		//opdat_hash(best_move_fr[ply_1], best_move_to[ply_1], best_score[ply], 0);
   

   if (ply equal 1) 
    {	

      dum=find_move_index(&best_move_fr[0], &best_move_to[0]);
      if (dum==-1) {printf("pl##09##"); print_line();
			printf("\n dum-eq-minus-one nodes=%.0f ", tv_nodes);
            press_any_key_to_continue(); 
			happens[0]='=';}    // beep 


      move_value[0] [move_pointer[0]]=best_score[1];      // mv0x   	
	  dum=move_pointer[0];	
	  improved=(best_score[1]-most_recent_best_score)/2;
      if (info_out > 0 and dum>1) printf(" adjust previous moves:%d ", improved); // they get harder competition 	  
//	  improved=0; 
	  
	  if (dum>1)
		for (x=0; x<dum; ++x)
	   {(move_value[0] [x])=(move_value[0] [x])+improved; //printf(" %d,%d,%d ", x, improved, move_value[0] [x]);
	   }	      
///*
      if (svc01!=77 or svc02!=77 or svc03!=77  or svc04!=77  or svc05!=77 or 
          svc06!=77 or svc07!=77 or svc08!=77  or svc09!=77  or svc10!=77 or  
          svc11!=77 or svc12!=77 or svc13!=77  or svc14!=77  or svc15!=77 or 
          svc16!=77 or svc17!=77 or svc18a!=77 or svc18b!=77 or svc19!=77 or svc20!=77 or 
     	  svc21!=77 or svc22!=77 or svc23!=77  or svc24!=77  or svc25!=77 or 
          svc26!=77 or svc27!=77 or svc28!=77  or svc29!=77  or svc30!=77 or 
          svc31!=77 or svc32!=77 or svc33!=77  or svc34!=77  or svc35!=77 or 
          svc36!=77 or svc37!=77 or svc38!=77  or svc39!=77  or svc40!=77 or 
     	  svc41!=77 or svc42!=77 or svc43!=77  or svc44!=77  or svc45!=77 or 
          svc46!=77 or svc47!=77 or svc48!=77  or svc49!=77)
			{printf("pl##10##"); print_line();
             printf("\n storage-violation svc77 nodes=%.0f ", tv_nodes); 
			 press_any_key_to_continue();
                happens[0]='#';}               
//*/

    if                       ((wh_bl==black and best_score[0]>(score_previous_move - 20)) or 
						      (wh_bl==white and best_score[0]<(score_previous_move + 20)) 
                             )
						       extended_search_this_iteration=0;  // skal være nul 
						  else extended_search_this_iteration=1+move_pointer[0];


		
	 most_recent_best_score=best_score[0];
     if (/*iteration>0 and*/ mate_ply equal -1 and mate_found() equal true
         and mateinx equal 0)
         mate_ply=iteration+1;
     if (/*iteration>0 and*/ magic==23) matesearch_score=no_good_found;
 // for at undg Bc4xf7+ (se badmoves) fundet i matesearch med score -200....
     if (gameplay equal true and dummy_search equal false
         and status!=everplay)
        {writesecsofar_gi();
         fprintf(gi,"best move so far: ");
         sq120_to_koordinat(&best_move_fr[0], &ch2, &ch3);
         fprintf(gi,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&best_move_to[0], &ch2, &ch3);
         fprintf(gi,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         fprintf(gi,"   score: %d",best_score[0]);
        }
     if (discztrace>0)
        {writesecsofar();
         fprintf(fp,"best move so far: ");
         sq120_to_koordinat(&best_move_fr[0], &ch2, &ch3);
         fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         sq120_to_koordinat(&best_move_to[0], &ch2, &ch3);
         fprintf(fp,"%1c%1c",'a' - 1 + ch2, '0' + ch3);
         fprintf(fp,"   score: %d",best_score[0]);
        }

      nbm_iteration=iteration; 
     
     //if ((info_out > 0) or (filztrace equal true) or (run_test==true) or
         //(gameplay==true and gameplay_info==true and dummy_search==false
          //and pb_on equal false))
        if (dummy_search==false)
         {dum=best_score[0];
	      if (intern == black) dum *=-1;
          dumdouble=henttid();

//      if (analyze_on) printf("\n%d %d %d %8.0f ", 40+iteration, my_best_score, secprmove, tv_nodes/40);
 /*if (analyze_on)*/ 
		if (info_out == 0) printf("\n%d %d %d %d ", (int)iteration, dum, (int)(timeusedthismove), (int)tv_nodes);
 
        print_best_move_ply_zero(false);  // best move so far 
// THIS is the best-move-so-far that is is tranferred to Arena!!!

//		mainline(true, 1);    // mline0
		mainline_out_ply_zero=true;

		printf(" %d", dum); 

//		if (show_pv == true) printf(" show_pv "); 
//		if (pv_on == true) printf(" pv_on ");
        printf(" %d/%d", searched_to_move, mobilitet[0]); 
        if (extended_search_this_iteration>0)
				printf(" Extended search at move %d! ", extended_search_this_iteration); 
			//    whbl %d prescore=%d     , wh_bl, score_previous_move);

//  if (dotest>0) {attacknr=6; tjek_attack(); }
        dum=vurdering();             
//      printf(" v=%d", dum);
//		if (iteration==3) 
		   printf(" happens= %s", happens);
		   printf(" mat=%d/10", materiel_10_0);
		   printf(" sel=%d,%d", ant_sel_ply, gem_last_ply[0]-gem_first_sel_ply[0]);
		   printf(" hash=%d", swhash);
//		   printf(" castle=%d%d%d%d", p[ply].w_o_o, p[ply].w_o_o_o, p[ply].b_o_o, p[ply].b_o_o_o);
		   printf(" hashHit4ply=%.0f/%.0f(score)/%.0f(sw10)", hashHit4ply, hashHit4plyScore, hashHitSw10);			
        print_vurdering(best_score[0]);
        if (info_out > 0) printf(" NBM "); 

//    if (magic equal 1 and swhash>0 and iteration >2)  { 
//	  mainline(true,  char undoply);    }    does not work - movepointers are reset...


        if ((magic equal 1 and info_out == 0     and ply>88)  // info-out på igen... 
				or (info_out==2)) 
// ply>-88 og screen-info=2 giver output i dos-mode - dog kun ved 2 analyse
				show_delvurderinger();


//		if (info_out == 0)
        printf(" n=%.0f", tv_nodes);  
 //       printf(" count=%d ", count_here1);      
        printf(" time=%.2f", (timeusedthismove)/100);
        if (timeusedthismove>0) printf(" N/S=%.0f", 100*tv_nodes/timeusedthismove);

//		printf(" timeused=%f  timemovestarttime=%f", timeused, timemovestart);
//        printf(" time=%d time-opponent=%d", max_time, time_left_opp); 
         }
     if (mateinx>0 and mate_found() equal true)
       {
        matelvl_score=best_score[0];
        if (best_score[0]>0) best_score[0]-=1; else best_score[0]+=1;
        matelvl_fr=best_move_fr[0]; matelvl_to=best_move_to[0];
       }
    }
 
  
  }

void minimax()
{ if (ply<=qtrace) {printf("pl##11##"); print_line(); }
  if (discztrace>0 and ply<=discztrace) fprintf(fp," mmax");
  if (ply equal 1)
    {if (score_locked[move_pointer[0]] equal true)
        {if (wh_bl equal white and best_score[ply] < score_locked[move_pointer[0]])
            best_score[1] = locked_score[move_pointer[0]]; 
         if (wh_bl equal black and best_score[ply] < score_locked[move_pointer[0]])
            best_score[1] = locked_score[move_pointer[0]];
         score_locked[move_pointer[0]] = false;
        }
     else  
        if (sel_search_score[1] != 23456 and magic equal 21) score_locked[move_pointer[0]] = true;
//      remember the score comes from the selective search and must not be improved by the opponent in the next iteration
            
// ikke med!!  	move_value[0] [move_pointer[0]]=best_score[1];       // mv0x


     if (bishoppair==26) {print_vurdering(best_score[1]); printf(" Minimax ");} 
    }


////     if (bishoppair==26 and ply==2 and (mms[2]>int_max or mms[2]<int_min))
////         printf(" *** mms2 int min/max *** ");

////    if (mms[ply]>int_max or mms[ply]<int_min)    // hvor opstår dette?  hmmmmm  SKAL LØSES!!
////        {   //mms[ply]=best_score[ply]*9/10;
////		  happens[10]='0'; 
//         if (discztrace>0 and ply<=discztrace) fprintf(fp," mms-minmax=%d", mms[ply]);
// OK med disse værdier nu...
////         if (ply<4 and bishoppair==27) 
////			{printf("pl##01##"); print_line(); press_any_key_to_continue();}
////     	    }

         if (discztrace>0 and ply<=discztrace) 
				fprintf(fp," %d %d", best_score[ply], best_score[ply_1]);

  if (wh_bl equal white)
    {if (mms[ply] < mms[ply_1])     
			{// if (is this a sel ply [ply] == 1)
             // {if (mms[ply]>int_max) mms[ply]=best_score[ply];     // fra selektiv vurdering... 
			 //else if (mms[ply]<int_min) mms[ply]=best_score[ply];} // fra selektiv vurdering... 
//			 if (ply<=first_sel_ply)       // if med i dab427 - bananas... 
     			 mms[ply_1]=mms[ply];    
			 if (ply==2) move_value[0] [move_pointer[0]]=mms[2]; // gøres senere.......   // mv0x
//			 if (ply==2)             qwer=move_pointer[0];
             if (bishoppair==26 and ply==2)
                 printf(" mms[2]&move-value[0]=%d ",mms[2]);
             //if (info_out > 0 and ply==2)
             //    printf(" mms[1]=%d ",mms[1]);
			 if (best_score[ply] > best_score[ply_1]) new_best_move_only_mms();
			 //if (mms[ply] < best_score[ply])   // new in dab368
			    //{mms[ply_1] = best_score[ply];
                 //if (bishoppair==26 and ply<3)
                    //printf(" mms[%d] sat til %d ",(int)ply_1, best_score[ply]);
			    //}
            } 
     if (best_score[ply] < best_score[ply_1]) new_best_move();
	}
  else
    {if (mms[ply] > mms[ply_1]) 
			{// if (is this a sel ply [ply] == 1) {
			 //     if (mms[ply]>int_max) mms[ply]=best_score[ply];  // fra selektiv vurdering... 
			 //else if (mms[ply]<int_min) mms[ply]=best_score[ply];} // fra selektiv vurdering... 	
//			 if (ply<=first_sel_ply)     // if med i dab427 - bananas...
     			 mms[ply_1]=mms[ply];    
             if (ply==2) move_value[0] [move_pointer[0]]=mms[2]; // gøres senere....  // mv0x
//			if (ply==2)             qwer=move_pointer[0];
             if (bishoppair==26 and ply==2)
                 printf(" mms[2]&move-value[0]=%d ",mms[2]);
             //if (bishoppair==26 and ply==2)
             //    printf(" mms[2]=%d ",mms[2]);
			 if (best_score[ply] < best_score[ply_1]) new_best_move_only_mms();
			 //if (mms[ply] > best_score[ply])
			    //{mms[ply_1] = best_score[ply];
                 //if (bishoppair==26 and ply<3)
                    //printf(" mms[%d] sat til %d ",(int)ply_1, best_score[ply]);
			    //}
            }
     if (best_score[ply] > best_score[ply_1]) new_best_move();
	} 
}

void gem_simple_kill( char *m_fr,  char *m_to)    // find1
{  int y; char c; //	char w_score;  


if (move_to[ply-2] [move_pointer[ply-2]] equal *m_to) return;  // hmmmmmmmm - good for performance!

//if (gem_sel_vurd[ply] equal 30111) w_score=best_score[ply];
//else                               w_score=gem_sel_vurd[ply];


if (simple_kill1_fr[ply_1] == *m_fr and simple_kill1_to[ply_1] == *m_to)
   {++tv_s_kill1[ply_1]; //--tv_s_kill2[ply_1]; timetest hurtigere uden --
//    simple_kill1_vu[ply_1]=w_score; //best_score[ply+g]; //   +1];
    return;}
if (simple_kill2_fr[ply_1] == *m_fr and simple_kill2_to[ply_1] == *m_to)
   {++tv_s_kill2[ply_1]; --tv_s_kill1[ply_1];
///    simple_kill2_vu[ply_1]=w_score; //best_score[ply+g]; //   +1];
    goto check_tv;}
    
// new killer:    
if (tv_s_kill1[ply_1]>tv_s_kill2[ply_1])
     {simple_kill2_fr[ply_1]=*m_fr;
      simple_kill2_to[ply_1]=*m_to;
///      simple_kill2_vu[ply_1]=w_score; //best_score[ply+g]; //   +1];  //vu
///      s_kill2_oldpre[ply_1]=oldpre_value[ply_1][move_pointer[ply_1]];
      tv_s_kill2[ply_1]=0; tv_s_kill1[ply_1]=1;
     }
else {simple_kill1_fr[ply_1]=*m_fr;
      simple_kill1_to[ply_1]=*m_to;
///      simple_kill1_vu[ply_1]=w_score; //best_score[ply+g]; //   +1];  //vu
///      s_kill1_oldpre[ply_1]=oldpre_value[ply_1][move_pointer[ply_1]];
      tv_s_kill1[ply_1]=0; tv_s_kill2[ply_1]=1; return; 
     };
     
check_tv:     
if (s_kill<=2 and tv_s_kill1[ply_1]<tv_s_kill2[ply_1])
     {y=tv_s_kill1[ply_1]; tv_s_kill1[ply_1]=tv_s_kill2[ply_1];
           tv_s_kill2[ply_1]=y;
      c=simple_kill1_fr[ply_1]; simple_kill1_fr[ply_1]=simple_kill2_fr[ply_1];
           simple_kill2_fr[ply_1]=c;
      c=simple_kill1_to[ply_1]; simple_kill1_to[ply_1]=simple_kill2_to[ply_1];
           simple_kill2_to[ply_1]=c;
//      y=simple_kill1_vu[ply_1]; simple_kill1_vu[ply_1]=simple_kill2_vu[ply_1];
//           simple_kill2_vu[ply_1]=y;
//      y=s_kill1_oldpre[ply_1]; s_kill1_oldpre[ply_1]=s_kill2_oldpre[ply_1];
//           s_kill2_oldpre[ply_1]=y;
     }
}

void cut_off()
{   char m_fr, m_to;//, finnal, surprise, zz;
   m_fr=move_fr[ply_1] [move_pointer[ply_1]];
   m_to=move_to[ply_1] [move_pointer[ply_1]];

   //m_fr=move_fr[ply] [move_pointer[ply]];
   //m_to=move_to[ply] [move_pointer[ply]];

   //m_fr=best_move_fr[ply_1];
   //m_to=best_move_to[ply_1]; 


//  if (swhash != 222 and swhash != 22 and swhash != 0) opdat-_hash(m_fr, m_to, mms[ply], 0);   byttet 11.11.2011  
 
//--ply; --ply_1;
//++ply; ++ply_1;
///// if (swhash != 222 and swhash != 22 and swhash != 0) opdat-_hash(m_fr, m_to, best_score[ply], 1); // finnal 0 to 1 27/11-2011   
//--ply; --ply_1;
//++ply; ++ply_1;	
	//	     best_score[ply] = mms[ply]; // // k o n f l i k t . . . . . . .  //15/01  med igen...  hmmmmm
 //  if (swhash != 222 and swhash != 22 and swhash != 0) opdat-_hash(m_fr, m_to, mms[ply], 0);  removed 30/6
	  




   if (ply equal 2)
     {
     //if (gem_sel_vurd[2] != 30111) // k o n f l i k t . . .  nogen
           //move_value[0] [move_pointer[0]]=gem_sel_vurd[2]; //effekt??? lidt!   // mv0x
      //else move_value[0] [move_pointer[0]]=best_score[2]; // mv0x
      //if (info_out > 0) print_vurdering(best_score[2]);

//			move_value[0] [move_pointer[0]]=best_score[2]; // mv0x
      if (info_out > 0) {print_vurdering(best_score[2]); printf(" (%d CUT!) ",mms[2]);}
//      if (info_out > 0) {print_vurdering(mms[2]); printf(" CUT! ");}   byttet 11.11.2011
     }



//   if (ply<=ztrace)
        if (gem_sel_vurd[ply] != 30111)       // nogen
           best_score[ply]=gem_sel_vurd[ply]; // effekt?
    // k o n f l i k t . . . . . . .
   if (ply<=qtrace)  // flyttet 3 linier ned okt 2008...
         printf(" Cut %d %d",best_score[ply], best_score[ply-2]);
        
   ++tv_cutoff;
   // 06/01  ON AGAIN 07/01 did not help    //15/01 on again... 
   //if (wh_bl equal white)     TURNED OFF - WRONG!!!!!!!!!!
         //if (best_score[ply]<mms[ply-2]) mms[ply-2]=best_score[ply];
   //else  //  fortegn vender ganske givet korrekt...
         //if (best_score[ply]>mms[ply-2]) mms[ply-2]=best_score[ply];

   gem_simple_kill(&m_fr, &m_to);

///*
   if (ply equal 2 and iteration != last_iteration
         and ((iteration equal 1 and magic equal 3)
              or
              (always !=1 and iteration equal 2)
             )
//       or (iteration > 2 or iteration < 1)) // ny og gl. pr. 9 j u l i 97
      )
       {if (info_out > 0) printf(" no-cut ");}
   else
       {if (make2_move_status!=pseudo_move)
           {undonr=-21; undo_move();    //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#1");
            minimax();    // går galt, men burde være ok....
           }
       }

}

void evt_cut_off()
{ char gemply; 
   if (discztrace>0 and ply<=discztrace) fprintf(fp," Ecut");
  cut:
  
  if (wh_bl equal white)
    {if (best_score[ply]<=best_score[ply-2]
         )
         {gemply=ply;
		  if (discztrace>0 and ply<=discztrace) 
                fprintf(fp,"! %d %d", best_score[ply], best_score[ply-2]); 
          cut_off();
		  if (ply>=2 and gemply!=ply) goto cut;
         }
    }
  else
    {if (best_score[ply]>=best_score[ply-2]
         )
         {gemply=ply;
		  if (discztrace>0 and ply<=discztrace) 
				fprintf(fp,"! %d %d", best_score[ply], best_score[ply-2]);
          cut_off();
		  if (ply>=2 and gemply!=ply) goto cut;
         }
    }
}

void everplay_setup()
{   

  if (!experiment_quiet) 
     {w_antselply=4; quiet_depth=0;} 

}

 char pb_move_guessed()
{   char zmove[5];
     pb_move_received[4]=0;
   p99_a1_h8(&pb_move_fr); strlcpy(zmove,p99,sizeof(zmove));
   p99_a1_h8(&pb_move_to); strlcpy(zmove+2,p99,sizeof(zmove)-2);
   zmove[4]=0;
   if (strcmp(".",pb_move_received) equal 0)
      strlcpy(pb_move_received,zmove,sizeof(pb_move_received));
   if (strcmp(zmove,pb_move_received) equal 0) return true;
   else                                        return false;
}

void add_movetime(double movetime,  char no_nodes, double oppotid,
                  double opponodes)
{  // double estimated_time;
   

    //if (no_nodes equal true)
      {if (movetime<-1 or movetime>360000) // is sometimes -0.00000038575746
         {if (save_games equal true) fprintf(pgn," {midnight-30!?} ");
          happens[3]='3'; movetime=3000;
    // midnightproblem... silly human movetime is set to 30 seconds
         }
      }


    if (intern equal white) wtid+=movetime/100;
    else                    btid+=movetime/100;
   
}
void pb_undo_move_until_root( char undoply)
{ char gsw;
 gsw=swhash; swhash=0;
 for (; ply>undoply; ) {undonr=-40; undo_move();} 
 swhash=gsw;
}

void computer()
{
  int finished=false, tpctmsf, tita, dum, gemscoretohash;
   char gem_mobil_zero=0, bioschar; //, x=0; // plybeforewhile;
  double tv_nodes_it_zero;
  pv_on = true;
  
  
  /*
   if (abort_search) {
  abort_search = false;
  time_stop=true;
}
*/

  

  gem_check_search=check_search; full_line=1;

  if (iteration equal 1) {tpct_it_zero=timepctmovesofar();
		                  time_spent_in_it_zero=tpct_it_zero*(secprmove+1)/100; // hmm opponents_time....   
                          tv_nodes_it_zero=tv_nodes;}


  if (experiment_quiet) {
  if (secprmove>0 and everplay_and_black() equal false and
      ( (iteration==2 and tv_nodes - tv_nodes_it_zero<   500) or
        (iteration==3 and tv_nodes - tv_nodes_it_zero<  2500) or
        (iteration==4 and tv_nodes - tv_nodes_it_zero< 12500) or
        (iteration==5 and tv_nodes - tv_nodes_it_zero< 60000)
      )
     ) w_antselply+=2;

}




  if (iteration % 2 equal 0) sgn_wh_bl=wh_bl; else sgn_wh_bl=wh_bl * -1;

  
//  qdynamic=it4_qdyn*iteration/4; if (qdynamic equal 0) qdynamic=1000;
  qdynamic=it4_qdyn; if (iteration==1) qdynamic+=8;  if (iteration<=2) qdynamic+=8;
  first_sel_ply=iteration;

  if (//iteration>1   // evt. ogs gres i senere iterationer........
//      iteration>0 and   // ndret 17 mar 97
       secprmove>0 and magic equal 8)
    {//last_sel_ply=ANTSELPLY+w_antselply;  // lagt ind 17 mar 97
     /*everplay_setup();*/

//     ant_sel_ply=last_sel_ply;
//       last_sel_ply-=1;
     goto hertil;}

// this is too deep...
     //if (secprmove>0)   {   // gradually deepening the selektive search
     //ant_sel_ply=8;
     //if (iteration<5)  ant_sel_ply=6;
     //if (iteration<3)  ant_sel_ply=4;

//     if (secprmove>0)   {   // hmmmm kan fjernes...
//        ant_sel_ply=2;
//                        }

//     if (swhash==33 or swhash==333) ant_sel_ply=0;

//	 ant_sel_ply=6;       // must be removed again

//     ant_sel_ply=last_sel_ply;

     check_search=gem_check_search;

hertil:

//	       info_out=0;   // ind april 2012

  last_ply=iteration+ant_sel_ply; //+check_search;
  materiel_10_0=(w_materiel[0]+b_materiel[0]-two_kings)
                     / (startmateriel / 10);
	if (materiel_10_0<4) last_ply+=1; 
	if (materiel_10_0<6) last_ply+=1; 
//	if (materiel_10_0<8) last_ply+=1;  


  gem_last_ply[0]=last_ply; gem_first_sel_ply[0]=first_sel_ply;  

  //if (iteration equal 0)     // kan fjernes
    //{ant_sel_ply=0; last_ply=(char)mslim[0];
     //check_search=last_ply;
		//happens[0]='Z';
    //}
  //else


 
//	if (limitpawnscore>5) limitpawnscore-=5;

  
  if (pb_on equal true) move_pointer[0]=mobilitet[0]-1;
  else                  move_pointer[0]=0;

    if (ply==0 and mobilitet[0]>2 and move_pointer[0]==0) // then order the moves 
        {gngm: get_next_good_move();
		       ++move_pointer[0];
	           if (move_pointer[0]<mobilitet[0]) goto gngm;
        move_pointer[0]=0;  //press_any_key_to_continue();
//        happens[0]='G';
		}
// press_any_key_to_continue();


  if (discztrace>0)
        {writesecsofar();
         fprintf(fp,"\nSearch to depth %d",(int)iteration);
        }
  if (gameplay equal true and dummy_search equal false and status!=everplay)
        {writesecsofar_gi();
         fprintf(gi,"\nSearch to depth %d",(int)iteration);
        }
  if ((gameplay==true and gameplay_info equal true and dummy_search!=true
       and pb_on equal false) or
      (run_test equal true))
     printf("\n\n Search to depth %d",(int)iteration);
/*  if (info_out equal 0 and ztrace equal 0 and dummy_search!=true
      and run_test equal false and
      (pb_on equal false or pb_sw_move_received equal true)
      and status!=self_play and (gameplay==false or gameplay_info==false))
          printf("%d ",(int)iteration);    // was removed by JA?!
*/   
  if (info_out > 0 or qtrace > 0)
   {printf("\n\n Search to depth %d",(int)iteration);
    printf("\n    plus a %d ply extended selektive search", (int)ant_sel_ply);
    if (it4_qdyn<80) printf(" (plus dynamic quiet move extension)");
   }

if (dummy_search equal true) goto out; 


tita=-1;
titanic:
           ++tita;  
   if (show_pv && iteration>=0 /*and mpc > 0*/ and move_fr[0][tita] != stop)   // iteration>=0  ?!?
     {

 // the intension with all this was probably to show the principal variation for each move 
// in the current position.
		// A testpurpose tto check the hashtables....

                    
                   my_best_score = move_value[0][tita];
                   if (intern == black) my_best_score *=-1;
                  
          
          if(intern == white && wh_bl equal white ||
             intern == black && wh_bl equal black) {
          
          if (pv_on) {
			 dumdouble=henttid();
// this line comes out at the start of each iteration....  in DOS 
             if (!xboard) printf("\n%d %d %f %.0f ", iteration, 0, timeusedthismove, tv_nodes);   // hmmmm
 
             if (iteration equal 222 or iteration equal 333)   // hmmmmmmmmm
				{dum=vurdering();
                 if (iteration equal 2)
				    printf(" v=%d mat=%d opn=%d rnd=%d saf=%d %d bhp=%d nearK=%d pin/cov=%d ", dum, vurd_a, vurd_a2-vurd_a, vurd_b-vurd_a2, wkingsaf, bkingsaf, vurd_f-vurd_c, vurd_d-vurd_f, vurd_e-vurd_d);
                 if (iteration equal 3)
				    printf(" mob=%d cen=%d rook=%d 3paw=%d exch=%d pawn=%d king=%d ", vurd_e2-vurd_e, vurd_f2-vurd_e2, vrook, vurd_g2-vurd_g, vurd_i-vurd_g2, vurd_h-vurd_f2, vurd_j-vurd_i);
				}
             pv_on = false;
                     }
                
//           print_a1_h8(&move_fr[0][tita]);
//           print_a1_h8(&move_to[0][tita]);
//           printf(" %d %d ", move_value[0][tita], oldpre_value[0][tita]);   // to study prevalue...
          
           }
                 
//      if (tita == iteration) goto out;        
      
      goto titanic;

     }
/*
      printf(" dum-src=%d", dummy_search);
      printf(" %d %d %d %d", last_iteration, ant_sel_ply, check_search, mate_search);
      printf(" %d %d %d %d %d", iterativ, info_out, secprmove, gameinxmin, mateinx);
      printf(" %d %d %d", swhash, moves_inxmin, min_forxmoves);
      printf(" %d %d %d", Fischerstartmin, Fischersecmove, seconds_per_move);
      printf(" %d %d %d %d %d", experiment_quiet, quiet_depth_ply, pawn_value, knight_value, bishop_value);
      printf(" %d %d %d", rook_value, queen_value, check_search);
      printf(" %d %d %d %d %d %d", mate_search, iterativ, always_cut, s_kill, swhash, magic);
      printf(" %d %d %d %d", it4_qdyn, full_evalu, skift, exchf);
      printf(" %d %d %d %d %d %d", bishoppair, king_centre, king_corner, P_near_enemy_K, rook_placement, wmobil);
      printf(" %d %d %d %d", wcentr, wopen, weightkingsaf, wrand);
      printf(" %d %d %d", wpawn, resign_on, time_adjust);


    
      printf(" %d %d %d %d", w_0_0[0], w_0_0_0[0], b_0_0[0], b_0_0_0[0]);
      printf(" %d %d %d %d %d", e_p[0], sel_delay[0], first_sel_ply, sel_side[0], nullmove[0]);
      printf(" %d %d %d", king_in_check[0], best_move_fr[0], best_move_to[0]);
      printf(" %d %d %d", gem_sel_vurd[0], best_score[0], sel_search_score[0]);
      printf(" %d %d %d %d %d", mms[0], start_best_score[0], mate_score[0], w_materiel[0], b_materiel[0]);
      printf(" %d %d %d", centre[0], mobilitet[0], realmoves[0]);
      printf(" %d %d %d %d %d %d", mate_sch_pos[0], move_fr_before[0], move_to_before[0], prt_fr[0], prt_to[0], move_pointer[0]);
      printf(" %d %d %d %d %d %d", ztrace, two_kings, mate_ply, mpc, wpin, wcover);
      printf(" %d %d %d %d %d %d", mslim[0], mslim[1], mslim[2], mslim[3], mslim[4], mslim[5]);
      printf(" %d %d", info_out, gameplay_info);

      for (ix=a1;ix<=h8;++ix)
	      {if (sq[ix] != sq_illegal)
		{
            print_a1_h8(&ix);
	        printf(" %d %d %d ", sq[ix], attack_w_min[ix], attack_b_min[ix]);
        }
          }
*/

  out:
  // kan stadig g galt ved afbrydelse p tid.... se 15 linier nede....
   
// if console.....  printf("\n");


  do {

	   if (ply >= 1 and (secprmove > 0 or target_cs > 0.0))
       {if (tv_nodes >= check_time_at_nodes)
          {double chk_step = (hard_cs > 0.0 && hard_cs < 25.0) ? 512.0 : 4096.0;
           check_time_at_nodes = tv_nodes + chk_step;
           {
               double el_cs = henttid() - timemovestart + pb_opponents_time;
               int hit_hard = (hard_cs > 0.0 && el_cs >= hard_cs && iteration >= 1);
               if (hit_hard || (iteration > 2 && timepctmovesofar() > 90))
                 {
                  pb_undo_move_until_root(0);
                  if (iteration > 1) best_score[0] = most_recent_best_score;
                  time_stop = true;
                  move_pointer[0] = mobilitet[0];
                  mark_nodesstop = '#';
                  goto her;
                 }
           }
          }
       }

gngm1:  
     get_next_good_move();


		if (move_fr[ply][move_pointer[ply]]==stop) 
		 {if (discztrace>0 and ply<=discztrace) fprintf(fp," mpt=stop,gotoHer");
		  goto her; 		
	     }


/*
pb_move_typed_in:
    
    
     if (pb_on equal true)
       {++pb_count_bioskey;
        if (pb_count_bioskey>pb_count_limit)
           {pb_count_bioskey=0;
            if (bioskey()!=0)
              {bioschar=(char)bioskey();
               if (bioschar!='\b') printf("%c",bioschar);
               //pb_count_limit=speedfactor*10; // every 1/20 second
               if (pb_tv_1_4<19)
                  {if (bioschar equal '\b')
                    {if (pb_tv_1_4>0) {--pb_tv_1_4; printf("\b \b");}}
                   else pb_move_received[pb_tv_1_4++]=bioschar;
                   if ((int)bioschar equal 13)
                     {pb_move_received[pb_tv_1_4 - 1] = 0;
                      pb_opponents_time=(henttid() - startmovetime);
                      pb_oppo_nodes=tv_nodes;
                      add_movetime(pb_opponents_time, false, 0, 0);
                      startmovetime=henttid();
                      pb_sw_move_received=true;
                      pb_sw_move_guessed=pb_move_guessed();
                      if (pb_sw_move_guessed!=true) init_hash(); // hmmmmmmm

                      else {if (save_games==true) fprintf(pgn," {guessed:}");}


                      printf("\n"); 
                      if (pb_sw_move_guessed==true and pb_time_used==false)
                        {if (secprmove>0 and iteration>2)
                           {tpctmsf=timepctmovesofar();
                            if (tpctmsf>90 or
                                (move_pointer[1] equal 0 and
                                                 (tpctmsf-tpct_it_zero)>30)
                               )
                                 goto leave_now;
                           }
                        
                printf(" continue thinking...  time left: %d seconds   ",
                            (secprmove-(int)(pb_opponents_time/100)+1));
                        }
                      if (pb_sw_move_guessed==false or pb_time_used==true
                          or iteration equal last_iteration)
leave_now:              {keyboard_stop=true; // virker dette stop....

                         pb_undo_move_until_root(0);
       
       
       
        move_pointer[x]=mobilitet[x];
                         
                         
                         
                         best_score[0]=most_recent_best_score; // 28/4/98
                         move_pointer[0]=mobilitet[0]; goto her;
                        }
                     }
                  }
              }
           }
        
        if (iteration equal last_iteration)
           {pb_count_limit=0; goto pb_move_typed_in;}
       } // end of permanent brain on stuff
*/

     if (ply equal 0)
       {
        if (move_fr[0][ move_pointer[0]] equal stop)
           {gem_mobil_zero=mobilitet[0]; mobilitet[0]=-44; goto her;} //dirty

        it_out=iteration; move_out=move_pointer[0];

        if (mainline_out_ply_zero==true)
				{mainline(true, 0); mainline_out_ply_zero=false;    
			    }

        if (pb_on equal false)
          {if (iteration>2 and bioskey()!=0)
                        {bioschar=(char)bioskey();
                         if (bioschar equal 's')
                           {keyboard_stop=true;  
						    best_score[0]=most_recent_best_score; // 28/4/98
                            move_pointer[0]=mobilitet[0]; goto her;}
                        }
          }
        if ((secprmove>0 or target_cs>0.0) and (iteration>2 or (hard_cs>0.0 and iteration>=1)))
          {double el_cs = henttid() - timemovestart + pb_opponents_time;
           tpctmsf=timepctmovesofar();
           if (hard_cs > 0.0 && el_cs >= hard_cs && (iteration > 1 || move_pointer[0] > 0))
             {time_stop=true;
              if (iteration>1) best_score[0]=most_recent_best_score;
              move_pointer[0]=mobilitet[0]; goto her;}
           if (iteration > 2 &&
               (tpctmsf>90 or
                (((move_pointer[0] equal 0 and pb_on equal false) or
                  (move_pointer[1] equal 0 and pb_on equal true)
                 )
                   and (tpctmsf-tpct_it_zero)>30
                )
              ))
                 if (pb_on equal true)
                    {pb_time_used=true;
                     if (pb_sw_move_received==true)
                        {keyboard_stop=true;
                         best_score[0]=most_recent_best_score;
                         move_pointer[0]=mobilitet[0]; goto her;}
                    }
                 else   {if (extended_search_this_iteration==0 || tpctmsf > 110)
                           {time_stop=true;
                            best_score[0]=most_recent_best_score;
                            move_pointer[0]=mobilitet[0]; goto her;
                           }
                        }
          }
       }      // end of ply eq 0 stuff

//     if (nullmove[ply]<99) make_move(&nullmovesq, &nullmovesq, false);
//     else 
	       make_move(&move_fr[ply][ move_pointer[ply]],
                     &move_to[ply][ move_pointer[ply]], false);

  
     if (make_move_status equal score_is_found)
	   {//make_move_status=normal_move;   giver BEEEEEEEEEEEEEEEEP med denne linie		
			
		if (make2_move_status != pseudo_move)			
           {minimax();
            if (ply>=2) evt_cut_off();
            undonr=-23; undo_move();  if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#3");
            goto her;
           }
       }
     if (make2_move_status equal pseudo_move)
	   {if (discztrace>0 and ply<=discztrace) fprintf(fp," pseudomove2");
         undonr=-24; undo_move(); realmoves[ply]--;   if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#4");
         if (ply equal 0) {move_pointer[0]-=1;
                           remove_move(move_pointer[0]);
                          } 
		 //else
           //if (is_this_a_sel_ply[ply]==1 and move_fr[ply][move_pointer[ply]] == stop
				//and (mms[ply]>int_max or mms[ply]<int_min)) 
		      //{mms[ply]=best_score[ply]; happens[11]='A';   
               //if (discztrace>0 and ply<=discztrace) 
					//fprintf(fp," mms-set-to:%d", mms[ply]);
	          //}
        goto gngm1;  //her;   find1
       }
     else {if (make_move_status equal make_cut_off   //  sel vurd



 ///                                     and magic equal 25



              )
            {  if (magic equal 25)
			   {if (ply equal 1 and gem_sel_vurd[1] != 30111)   // hmmm
                   {move_value[0] [move_pointer[0]]=gem_sel_vurd[1];             // mv0x - magic 25
                    if (info_out > 0)  printf(" mv0(GemSelVurd)=%d ",gem_sel_vurd[1]); 
				   }

 //            if (ply<=ztrace)                 // and filztrace equal false)
               if (gem_sel_vurd[ply] != 30111)              // hmmm
                      best_score[ply]=gem_sel_vurd[ply];    // more hmmmmmmmmmmmmmmm
               if (ply<=qtrace) // flyttet 3 linier ned okt 2008....
                      printf("S/tpo-cut %d %d",best_score[ply], best_score[ply_1]);
        
               }  // end of magic equal 25 

             if (bishoppair==29) 
             //if (swhash>=78) 
					minimax();  // hmmmmmm aht mms   timetest langsom med denne linie... 
//				if (ply>=2) evt_cut_off();  // giver samme tid i timetest  
             undonr=-26; undo_move();  //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#6");
//				 minimax();  undo_move(); 
             goto her;
            }
          }
  
  
  
          
//     if (tv_nodes>10000)          
//              { printf(" fanges dette i Arena?"); shop();}           
          
          
          
          
    if (ply > last_ply) happens[0]='L'; 
    if (dotest>0 and ply > last_ply)
	{  printf("  ****ply > last_ply****  ");   shop(); 
	}
     if ( ply >= last_ply 
//		  or (ply equal (last_ply-1) and quiet_position() equal true)    // new in 2.61 	
			)
      {

  if (dotest>0) {attacknr=3; tjek_attack(); }

       if (realmoves[ply] equal 0)



         {if (king_in_check[ply] equal false and chess_variant != shatranj)
           {vu=draw_score; best_score[ply]=draw_score; ++tv_pat;  happens[6]='6';    
            scoretohash=draw_score; mms[ply]=draw_score;   // 06/01   
			if (ply==1) move_value[0] [move_pointer[0]]=draw_score;          // mv0x - stalemate	  
            if (discztrace>0 and ply<=discztrace) fprintf(fp," v=stalemate");
		   }
          else {best_score[ply]=start_best_score[ply]; mms[ply]=best_score[ply];   // mv0x   mate! 
                scoretohash=best_score[ply];
                if (ply==2) move_value[0] [move_pointer[0]]=mms[2];   
                if (bishoppair==26 and ply==2)
                                     printf(" mms[2]&mate=%d ",mms[2]);
		       } 
         }
       else {if (swhash>9 and readsw==1 and (      // find11
	                               hash.hash_score_final==14 or 
	                            hash.hash_score_final==wfinal_nr4)    // kan godt blive 14... hmmmmmm
			    )  // find1
		          {best_score[ply]=hash.hash_score; plus3=3; // only 25% with plus3=3 at last ply 
		          }
			 else 
			     if (swhash>9 and readsw==1     // swhash>9 
				      and hash.hash_score_final>0    // ok/bedre uden denne linie?   // vendt >0 01-07-2012    ikke godt endnu... alle med senere...?
          and hash.hash_score_final!=11
//    and hash.hash_depth>=fnhashdepth()
			        )			 
		             {best_score[ply]=hash.hash_score;  if (ply<5 and iteration<5) ++hashHitSw10;}
		    	 else 		 
			          {
//						  if (make2_move_status!=pseudo_move and sq[c4]==w_q and attack_w_min[c3]==8)
//                                      {printf(" lastply-vurd-WQ-c4 and c3 not covered"); shop();}
							
							
							best_score[ply]=vurdering(); plus3=3; // only 25% with plus3=3 at last ply   
			          }
					   // ply eq last ply
			 
	  if (dotest>0) {attacknr=7; tjek_attack(); }		 
             if (dotest==7 and readsw==1 
//		             and ply<first_sel_ply 
//		             and hash.hash_depth==fnhashdepth()
				 and (hash.hash_score_final==14 or 
		           hash.hash_score_final==wfinal_nr4) and abs(hash.hash_score-vurdering())>diff7)
		         {//show_delvurderinger(); 
						 printf(" lastply-final%d and vurd(hash) %d and vurd() %d idx=%12d",hash.hash_score_final, 
				       hash.hash_score, vurdering(), uli_id_index); show_delvurderinger(); shop();} 			 
             if (discztrace>0 and ply<=discztrace and readsw==1 
//		             and ply<first_sel_ply 
//		             and hash.hash_depth==fnhashdepth()
				 and (hash.hash_score_final==14 or 
		           hash.hash_score_final==wfinal_nr4) and abs(hash.hash_score-vurdering())>diff7)
		         { fprintf(fp," lastply-final%d and vurd %d %d ",hash.hash_score_final, hash.hash_score, vurdering());} 		    
			 //best_score[ply]=vurdering();  // ply eq last ply

 //            best_move_fr[ply]=e5; best_move_to[ply]=e5;  
//if (plus3==3 ) shop(); 
             scoretohash=best_score[ply]; gemvurd=scoretohash; //plus3=3; // only 25% with this plus3=3 
			 if (discztrace>0 and ply<=discztrace) fprintf(fp," v=%d", best_score[ply]); 
             vu=best_score[ply]; mms[ply]=best_score[ply];
			 if (ply==1) move_value[0] [move_pointer[0]]=vu;  // ply is never 1 at last ply JO!!      // mv0x
		     //if (swhash != 222 and swhash != 22 and swhash != 0) 			
                 //{
                 //++ply; ++ply_1; 
		         //opdat_hash(1, 1, vu, 1);
				 //--ply; --ply_1;
                 //}

             if (bishoppair==26 and ply==1)
                 printf(" mms[1]&movevalue[0](vurd)=%d ",best_score[1]);
             //if (info_out > 0 and ply==1)
             //    printf(" mms[1]=%d ",mms[1]);
            }
       //   if (ztrace <= -10000 and tv_printline < tv_nodes) 
       //  {tv_printline -= ztrace; printf("pl##01##"); print_line();}
       minimax();
       if (ply>=2) evt_cut_off();
       undonr=-27; undo_move();   //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#7");
	   goto her;
      }

    if (ply>88  // sker dette?      //  disabled by a ply>88 - ellers ply>0  
            and make2_move_status != pseudo_move  // sker dette? 
			and abs(best_score[ply]-best_score[ply_1])< 10)  
         // skal dette ligge et andet sted?
		// evt opdater score ply 0
		    {//best_score[ply]=(best_score[ply]+best_score[ply_1]) / 2;
			 //scoretohash=best_score[ply]; plus3=0; 
             if (discztrace>0 and ply<=discztrace) 
				fprintf(fp," ScAgree1=%d,%d", best_score[ply], best_score[ply_1]);
             //minimax();
             //if (ply>=2) evt_cut_off();
             undonr=-28; undo_move();   //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#8");
		    }

    if (ply>1  // sker dette?   //  disabled by a ply>88 - ellers ply>1 - 27 maj 2012 changed to ply>0
            and make2_move_status != pseudo_move  // sker dette? 
			and abs(best_score[ply-2]-best_score[ply_1])< 6
			and abs(best_score[ply_1])<(intmax100)
	   )    // any positive effect? 
         // skal dette ligge et andet sted?
		// evt opdater score ply 0
		    {//best_score[ply]=(best_score[ply-2]+best_score[ply_1]) / 2;
			 //make_move_status=score_is_found;
			 //scoretohash=best_score[ply];
             if (discztrace>0 and ply<=discztrace) 
				fprintf(fp," ScAgree2=%d,%d", best_score[ply], best_score[ply_1]);
             //minimax();
             //if (ply>=2) evt_cut_off();
             
             gemvurd=intmax100; // dirty
             scoretohash=(best_score[ply-2]+best_score[ply_1])/2; plus3=0; 
             gemscoretohash=scoretohash; mms[ply_1]=gemscoretohash;
             undonr=-29; undo_move();   //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#9");
			 //minimax();
             //if (ply>=2) evt_cut_off();
             
             scoretohash=gemscoretohash; mms[ply_1]=gemscoretohash;   //med??? hmmmmmmm
             undonr=-25; undo_move();
		    }


her:

     plybeforewhile=ply;
//     while ( move_pointer[ply]>=mobilitet[ply] )    // hmmm  når ply er 0 sættes mobilitet[0] til -44
     while ( move_pointer[ply]>=mobilitet[ply]
			or move_fr[ply][move_pointer[ply]]==stop
			) 
    { 	
		if (discztrace>0 and ply<=discztrace) fprintf(fp," while");	
		if (/* 22/12ply_1<=plydyb and */  swhash>0     and magic==32   // and p[ply].swnullhash==0 
           )
 //      kun hvis magic 32
        {happens[1]='1';
		  uli_id_index=p[ply].hash_idx & hash_maxindex;
          read_hash(uli_id_index);
          if (hash.hash_score_final equal 1
              and p[ply].hash_id  equal hash.hash_id
              and p[ply].hash_idx equal hash.hash_idx
			  and p[ply].hash_idx2 equal hash.hash_idx2
			  )
             {hash.hash_score_final=78; write_hash(uli_id_index);}
         } // end of magic 32 

       if (ply equal 0) { finished=true; break; }
 
       if (         realmoves[ply] equal 0    
//				and nullmoveinthisline[ply] equal false         // hmmmm   remove this....
		  )
           {if (king_in_check[ply] equal false and chess_variant != shatranj)
              {vu=draw_score; best_score[ply]=draw_score;         // mv0x - stalemate2
               mms[ply]=draw_score; //scoretohash=draw_score+7;  
					++tv_pat;  //if (tv_nodes>96800) {printf(" draw n=%d", tv_nodes); shop();}
					
               if (ply==1) {move_value[0] [move_pointer[0]]=mms[1];   // mv0x                 
                            if (bishoppair==26)
                                printf(" mv[0]&stalemate2=%d ",mms[1]);  
		                   }	          
		       if (discztrace>0 and ply<=discztrace) fprintf(fp," v=stalemate2");	
			  }
            else {best_score[ply]=start_best_score[ply]; mms[ply]=best_score[ply];   // mv0x   mate! 
				  //scoretohash=best_score[ply];
                  if (ply==2) move_value[0] [move_pointer[0]]=mms[2];   
                  if (bishoppair==26 and ply==2)
                                     printf(" mms[2]&mate2=%d ",mms[2]);
		       if (discztrace>0 and ply<=discztrace) fprintf(fp," v=mate!");                                     
		       } 
	       }
        
		
		
		scoretohash=mms[ply]; // fjernet i 6.32 - ingen effekt 
        
        
        
        
		//if (discztrace>0 and ply<=discztrace)   
				//fprintf(fp," moveptr=%d mobilitet=%d", move_pointer[ply], mobilitet[ply]);	
        if (discztrace>0 and ply<=discztrace and move_fr[ply][move_pointer[ply]]==stop) 
				fprintf(fp," movepointer=stop,sth=%d", scoretohash);
 
      			  
       minimax();
       if (ply>=2) evt_cut_off();
       undonr=-30; undo_move();   //if (discztrace>0 and ply<=discztrace) fprintf(fp," UP#10");
     }                             // end of WHILE

	 if (ply!=plybeforewhile and ply>0 and iteration>88    // disabled by iteration>88  (Qd4) 
//          and discztrace>3
           and (//is_this_a_sel_ply[ply_1]!=1
                //or 
				   (best_score[ply]<(intmax100) and
                    best_score[ply]>(intmin100)
                   )
			   )
			)  
		{//plybeforewhile=ply;			
		 if (discztrace>0 and ply<=discztrace) fprintf(fp," whileExtra:");

		 minimax();
         if (ply>=2) evt_cut_off();

		 if (discztrace>0 and ply<=discztrace) fprintf(fp," whileExtraSlut:");
		 if (discztrace>0 and ply<=discztrace) 
				fprintf(fp," Wmoveptr=%d Wmobilitet=%d", move_pointer[ply], mobilitet[ply]);	
         if (discztrace>0 and ply<=discztrace and move_fr[ply][move_pointer[ply]]==stop) 
				fprintf(fp," Wstop");
		 //if (ply!=plybeforewhile) 
				goto her; 
		}
     if (finished==true) break;

  }
  
  while ( true );                  // end of DO
  check_search=gem_check_search;
  if (mobilitet[0] equal -44) mobilitet[0]=gem_mobil_zero; //dirty
}   // end computer()


int game_evt_draw()
{
   int draw_lim = (chess_variant == shatranj) ? 140 : 100;
   if (chess_variant == shatranj && w_materiel[0] <= men_value[w_k] && b_materiel[0] <= men_value[w_k]) {
      if (!result_sent) { printf("\n1/2-1/2 {Draw by bare kings (K vs K)}\n"); fflush(stdout); result_sent = 1; }
      return true;
   }
   if (!variant && dead_draw() equal true){
      if (!result_sent) { printf("\n1/2-1/2 {Insufficient material}\n"); fflush(stdout); result_sent = 1; }
      return true;
      } else

        if (repeat3x_draw() equal true) {
           if (!result_sent) { printf("\n1/2-1/2 {Draw by 3-fold repetition}\n"); fflush(stdout); result_sent = 1; }
           return true;
           } else 
        
            if (p[0].draw50 >= draw_lim) {
                if (!result_sent) { printf("\n1/2-1/2 {Draw by %d move rule}\n", draw_lim/2); fflush(stdout); result_sent = 1; }
                return true;
                }
             else return false;

             }



void mainline_move( char fr,  char to,  char maliout,  char undoply)
{  if (ply==1) {pb_move_fr=fr; pb_move_to=to; pb_move_ready=true;}



   if (maliout equal true) {
           
           if (show_pv) {
			 // printf(" m="); 
			  if (ply<2) print_kqrbnp(sq[fr]);
              print_a1_h8(&fr);
              print_a1_h8(&to); 
              printf(" ");  // press_any_key_to_continue();
                          }
                        }
		if (discztrace>0) fprintf(fp," mainline#7 undoply=%d", undoply);
			if (discztrace>0) fprintf(fp," mainline#8 ply=%d", ply);
   if (ply>undoply)
      {move_pointer[ply]=0; move_fr[ply][0]=fr; move_to[ply][0]=to;}
   make_move(&fr, &to, true);
}

void mainline( char maliout,  char undoply) // always use 0 for undoply!!     find1 
{   char /*tv=0,*/ wchar, mpzero; int x, wint, i1, i2, i3;
 if (!xboard) printf(" mainline=");


//   goto leave3; 


 if (discztrace>0 and ply<=discztrace) fprintf(fp," mainline");
// printf(" mainline=");press_any_key_to_continue();
 mpzero=move_pointer[0];
 if (undoply==0)
{
   if (status equal self_play)  maliout=false;
    
   move_pointer[0]=0; 
		pb_move_ready=false;
   if (best_move_fr[0]==stop) {happens[4]='4'; goto leave1;}
   x=find_move_index(&best_move_fr[0], &best_move_to[0]);
   if (x==-1) {happens[5]='5'; goto leave2;} // skal slettes igen - skete dec 2011...
   if (x>0)  // disabled by 990 - should be zero 
      {wchar=move_fr[0][0];   move_fr[0][0]=move_fr[0][x];       move_fr[0][x]=wchar;
       wchar=move_to[0][0];   move_to[0][0]=move_to[0][x];       move_to[0][x]=wchar;
       wint=move_value[0][0]; move_value[0][0]=move_value[0][x]; move_value[0][x]=wint;
      }

   i1=move_value[0][0]; i2=mms[0]; i3=best_score[0];

   if (hashmove_is_wrong(move_fr[0][0], move_to[0][0])==true)
       {printf("wrong mainline-move: %d %d ",move_fr[0][0], move_to[0][0]);
        happens[0]='M';
		}
		
	goto leave2; 	


   mainline_move(move_fr[0][0], move_to[0][0], maliout, undoply);   
//   mainline_move(move_fr[0][x], move_to[0][x], maliout, undoply);   //  0--->x
}
// else mainline_move(move_fr[undoply][move_pointer[undoply]], move_to[undoply][move_pointer[undoply]], maliout, undoply); 

r: uli_id_index=p[ply].hash_idx & hash_maxindex;
   read_hash(uli_id_index);
   if (    p[ply].hash_id  equal hash.hash_id
       and p[ply].hash_idx equal hash.hash_idx
       and p[ply].hash_idx2 equal hash.hash_idx2	   
	   )
      {if (hash.hash_fr==stop or hash.hash_fr==1)  goto leave1;   // {happens[6]='6'; never seen 
			 if (discztrace>0) fprintf(fp," mainline#1");
	   if (hash.hash_fr==a4 and hash.hash_to==h5)  goto leave1;  // ??? 
		if (discztrace>0) fprintf(fp," mainline#2");
	   if (hash.hash_to>h8)  goto leave1;  // promotion gives some problems...
		if (discztrace>0) fprintf(fp," mainline#3");
	   x=find_move_index_at_ply(&hash.hash_fr, &hash.hash_to, ply);
       if (x==-1)   goto leave1; 
       if (hash.hash_fr<a1)  goto leave1; 
		if (discztrace>0) fprintf(fp," mainline#4 undoply=%d", undoply);

       mainline_move(hash.hash_fr, hash.hash_to, maliout, undoply);
//       if (ply==2 and maliout equal true) store_pb_pos();
		if (discztrace>0) fprintf(fp," mainline#5 ply=%d", ply);
       if (ply<14) goto r;
      }
	else  if (discztrace>0) 
		fprintf(fp," %12d %12d %12d %12d ", p[ply].hash_id, hash.hash_id, p[ply].hash_idx, hash.hash_idx); 
leave1:
   pb_undo_move_until_root(undoply);
leave2:
	 if (discztrace>0) fprintf(fp," mainlineExit");
	 if (mainline_out_ply_zero==true)  // dirty 
		{move_pointer[0]=mpzero;        // dirty...
		 mainline_out_ply_zero=false;}
     move_value[0][0]=i1; mms[0]=i2; best_score[0]=i3;

leave3:
	 ;
              
}



void print_move()
{ // char to;//,promotion=false;
    if (status equal self_play) printf("  ");  // 3------->2  4/7
  
  
  
   print_best_move_ply_zero(true);   // this sends the move to Arena
  
   
   if (status != self_play) printf("\n");
   
   
   if (experiment_quiet) {
   if (status != self_play )
      printf("\n  sel.depth=%d", (int)(ANTSELPLY+w_antselply));

    }

   

   game_evt_draw();

   if (discztrace>0)
      {writesecsofar(); fprintf(fp,"calculation of move ended\n\n\n");}
   if (gameplay equal true and dummy_search equal false and status!=everplay)
      {writesecsofar_gi(); fprintf(gi,"calculation of move ended\n\n");}
   if (xboard) { pb_move_ready=false; fflush(stdout); return; }

//   if (status != self_play && show_pv)
      {
                
        my_best_score = best_score[0];
        if (intern == black) my_best_score *=-1;
                         
       if(intern == white && wh_bl equal white ||  
          intern == black && wh_bl equal black)   
		{dumdouble=henttid();
//     printf("%d %d %d %8.0f ", it_out, my_best_score, secprmove, tv_nodes);   // hmmmm  
//       printf("%d %d %d %8.0f ", it_out, my_best_score, timeusedthismove, tv_nodes); 
		printf("\n%d %d %d %d ", (int)it_out, my_best_score, (int)(timeusedthismove), (int)tv_nodes);
   if (icc) printf("tellics whisper kibitz %d %d %d %8.0f ", it_out, my_best_score, secprmove, tv_nodes);  // hmmm        
//        printf("\nbest move so far: ");
        print_best_move_ply_zero(false);
		if (swhash>0 and bishoppair!=18) {printf(" mline1a"); mainline(true, 0);}
        print_vurdering(best_score[0]);      
            
        }
         
       }
             
   if (swhash>0 and bishoppair!=18) {;} // {printf(" mline1b"); mainline(true, 0);} // ses i DOS  
   else pb_move_ready=false;
  
}

void computer_x()
   { //char x;

    initialize_best_score();   
    mslim[1]=1000; mslim[2]=1000000; mslim[3]=100000000; mslim[4]=900000000;

a:  //fprintf(gi,"Search to depth %d",(int)iteration);
	computer();
    //if (iteration equal 0)
      //{if (best_score[0] != w_materiel[0]-b_materiel[0]+wh_bl*30 and
                //// silly.....................
          //best_score[0] != w_materiel[0]-b_materiel[0]-wh_bl*30)
          //{matesearch_score=best_score[0];
           //ms_fr=best_move_fr[0];
           //ms_to=best_move_to[0];
          //}
       //else   matesearch_score=no_good_found;
      //}


    //if (iteration equal 0 and status != self_play and status != everplay)
       //if (!(gameplay==true and gameplay_info != true))
         //{for (x=0; x<=max_ply and p[x].e_p != 107; ++x) {};   // dirty...    maxdybde
            //printf(" max depth reached = %d halfmoves.",x-1);
            //printf("\nnodes: %8.0f;  max: %8.0f ", tv_nodes, msmax);
            //if (matesearch_score!=no_good_found and mate_found()==false)
               //{printf("\n Something good was found...: ");
                //print_best_move_ply_zero(false);
                //print_vurdering(best_score[0]);
               //}
                //printf("\n End of mate-search...");
          //}

    //if (iteration equal 0 and last_ply<(max_ply) and                                  // maxdybde - earlier 24

         //((secprmove equal 0 and (msmax/(tv_nodes+1))>3)
            //or   // don't continue matesearch if more than 1/3 is used
          //(secprmove > 0 and
    
           //((double)secprmove* MSPCT) / (henttid()-timemovestart+1) >3)
         //)
        //and mate_found() equal false)
       //{if ((mslim[0] equal 8 or mslim[0] equal 16) and secprmove>0)
        //{if ((henttid()-timemovestart) > 20)
         //{
          //{
           //msmax=(((double)secprmove*100
                  //*MSPCT/100) / // 20% of time for matesearch
                  //(double)(henttid()-timemovestart  +1)  // time used so far
                 //) * tv_nodes;
           //if (msmax<500*(double)speedfactor)
                                   //msmax=500*(double)speedfactor;
          //}
         //}
         //else
         //{{//mate_sch_pos[0]=9000+(100*(d/f)speedfactor);  // denne kode ligger
                //msmax=(double)secprmove*(double)speedfactor*50; // dobbelt...
          //}
         //};
        //}
         //mslim[0]+=8; goto a;
       //}
    full_evalu=gem_full_evalu;

    if (run_test equal true and iteration > 3
           and exitsolfound equal true
           and solution_mark equal '!' and solution_to != false
           and best_move_fr[0]==solution_fr and best_move_to[0]==solution_to)
                 q_test=true;
   }


int play_early_game_fast()
{    int tid; // double q, step;
 //  if (secprmove<1) secprmove=1;
 //  q=(double)secprmove / sqrt((double)secprmove/2);
 //  step=((double)secprmove - q) / 4;
 //  return ( (double)secprmove - ( ((double)black_8-4  -1  ) * step)    );
     tid = secprmove * (14 - black_8) / 12; if (tid<1) tid=1;
	 return tid; 
}
 
void calculate_secprmove()
{  int mat_10_0;
   double avail_cs, inc_cs;
   time_left=0; moves_left=0; target_cs=0.0; hard_cs=0.0;

   mat_10_0=(w_materiel[0]+b_materiel[0]-two_kings)/(startmateriel/10);

   if (st_cs > 0.0 || seconds_per_move > 0) {
       double base = (st_cs > 0.0) ? st_cs : (double)seconds_per_move * 100.0;
       target_cs = base * (double)time_adjust / 100.0;
       hard_cs = target_cs * 0.95;
       if (target_cs < 1.0) target_cs = 1.0;
       if (hard_cs < 1.0) hard_cs = 1.0;
       secprmove = (int)((target_cs + 50.0) / 100.0);
       if (secprmove < 1) secprmove = 1;
       spm1 = secprmove; spm2 = secprmove;
       return;
   }

   if (moves_inxmin>0)
      {time_left=max_time/100;
       moves_left=2+(moves_inxmin-((mpc/2) % moves_inxmin));
       if (moves_left < 2) moves_left = 2;
       avail_cs = (double)max_time;
       target_cs = avail_cs / (double)moves_left;
      }
   else if (Fischerstartmin>0)
      {inc_cs = (fischer_inc_cs > 0.0) ? fischer_inc_cs : (double)Fischersecmove * 100.0;
       moves_left = 30;
       if (mat_10_0<10 and mat_10_0>5) moves_left-=6;
       if (mat_10_0==7 or mat_10_0>=8) moves_left-=6;
       if (moves_left < 8) moves_left = 8;
       if ((double)max_time < (3.0 * inc_cs + 50.0))
         {target_cs = ((double)max_time * 0.25) + inc_cs * 0.8;
          moves_left = 4;
         }
       else
         {avail_cs = (double)max_time + ((double)moves_left * inc_cs);
          target_cs = avail_cs / (double)moves_left;
         }
       time_left = (int)(max_time / 100);
      }
   else if (gameinxmin>0)
      {time_left=max_time/100;
       moves_left=30;
       if (mat_10_0<10 and mat_10_0>5) moves_left-=3;
       if (mat_10_0==7 or mat_10_0>=8) moves_left-=3;
       if (moves_left < 8) moves_left = 8;
       target_cs = (double)max_time / (double)moves_left;
      }

   if (black_8 > 6 && target_cs > 0.0) {
       target_cs = target_cs * (double)(14 - black_8) / 12.0;
   }
   if (target_cs >= 100.0) {
       target_cs = target_cs * 1.4;
   }
   if (max_time > 0) {
       double safe_rem = (max_time > 20) ? (double)(max_time - 10) : (double)max_time * 0.40;
       double max_safe = safe_rem * 0.35;
       if (max_safe < 1.0) max_safe = 1.0;
       if (target_cs > max_safe) target_cs = max_safe;
       hard_cs = (max_time < 500) ? (target_cs * 1.25) : (target_cs * 1.50);
       if (hard_cs > safe_rem * 0.50) hard_cs = safe_rem * 0.50;
       if (hard_cs < 1.0) hard_cs = 1.0;
   } else {
       target_cs = 1.0;
       hard_cs = 1.0;
   }
   if (target_cs < 1.0) target_cs = 1.0;
   secprmove = (int)((target_cs + 50.0) / 100.0);
   if (secprmove < 1) secprmove = 1;
   spm1 = secprmove; spm2 = secprmove;
}

void make_display()
{  double kommatal; int x;
   tid=henttid();
   kommatal=(tid-timemovestart-pb_opponents_time);
   if (kommatal<=0) kommatal=1;
   if (kommatal>maxmovetime) maxmovetime=kommatal;
   tv_sessionmovetime+=kommatal; ++tv_sessionmoves;
   if (matelvl_score!=30888)
     {best_score[0]=matelvl_score;
      best_move_fr[0]=matelvl_fr; best_move_to[0]=matelvl_to;
     }
   
   if (noprint equal true or pb_on equal true) goto zzz;
   if (status equal self_play) {
              print_move(); 
              goto zzz;}

   if (gameplay equal true) goto y;
   printf("\nnodes: %8.0f;  ", tv_nodes);
   printf("     of these pseudomoves: %8.0f", tv_pseudo_moves);
   printf("\nnodes at last ply: %8.0f", tv_last_ply);
   printf("       cut-off's: %8.0f;  ", tv_cutoff);
   if (tv_cutoff equal 0) tv_cutoff=1;
   printf("\n %8.1f nodes/cut-off.", (tv_nodes/tv_cutoff));
   printf("   repeat:%5.0f", tv_repeat);
   if (tv_error > 0)
     {if (run_test==false)  printf("\n %8.0f errors...", tv_error);}

y: 

     print_move();
     if (xboard) {
         if (mateinx>0 and mate_found() equal true) {
             matelvl_score=best_score[0];
             if (best_score[0]>0) best_score[0]-=1; else best_score[0]+=1;
             matelvl_fr=best_move_fr[0]; matelvl_to=best_move_to[0];
         }
         score_previous_move=best_score[0];
         goto zzz;
     }


    if (magic equal 1)  
	{	


// here is the move delivered to Arena - NO!!!
// printf("\n%d %d %d %d ", nbm_iteration, best_score[0]*intern, (int)(timeusedthismove), (int)tv_nodes);
//        print_best_move_ply_zero(false);

//         printf(" %d", best_score[0]*intern); 
        // print_vurdering(best_score[0]);

//		if (info_out == 0) printf("\n%d %d %d %d ", (int)nbm_iteration, best_score[0]*intern, (int)(timeusedthismove), (int)tv_nodes);
 
//        print_best_move_ply_zero(false);  // best move so far
//        printf(" jubiiiiiiiiiiiiiiiiiii"); 

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	    
//        printf(" TTT TTT TTT: ");

	if (happens[0] != '.') printf(" OBS OBS OBS OBS: ");
	printf("( happens= %s", happens);
	printf("   PC-speedfactor (ca. 500 on authors PC in 2008): %d ", speedfactor);

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	  
	printf("(seconds_per_move %d * %d %d %d %d final secprmove %d - max_time=%d time_left=%.0f moves_left=%d bm=%d wm=%d 2k=%d sm=%d ml=%d)", 
			seconds_per_move, spm1, spm2, spm3, spm4, secprmove, max_time, time_left, moves_left, zq1, zq2, zq3, zq4, zq5);

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	  
	//printf("(Fischerstart, move: %d %d ///", Fischerstartmin, Fischersecmove);
	//printf(" game in %d minutes /// mate in %d /// %d moves in %d minutes)", 
			//gameinxmin,  mateinx, moves_inxmin, min_forxmoves);

    printf("(nodes=%.0f LMR=%.0f Extension full=%.0f sel=%.0f fsp-1=%.0f nullmoves=%.0f nodes in nulllines=%.0f  pseudomoves: %8.0f  HmoveMissed: %8.0f  Henttid: %8.0f",
		tv_nodes, tv_LMR, tv_delay1, tv_delay2, tv_fsp_1, tv_nullmove, tv_moveinnullline, tv_pseudo_moves, tv_hashmovemissed, tv_henttid);
	 
    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("(hash-diff???: read-ok minus pre-va-hit minus - cut-off=%.0f NoHashHit=%.0f", 
			tv_hash_read_ok - tv_hash_pre_va_hit - tv_hash_nofinnal, tv_nohashhit);

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " (");
	for (x=1; x<=24; x+=1)
			printf(" %d:%.0f", x, tv_depth[x]);

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("(hash: write=%.0f nowrite=%.0f pre-va=%.0f pre-va-hit=%.0f", tv_hash_skriv, tv_hash_ejskriv, tv_pre_va, tv_hash_pre_va_hit);

    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("(hash: error=%.0f nofinal(cut-off!)=%.0f read=%.0f read_ok=%.0f read_ok_final(same position met again)=%.0f", tv_hash_error, tv_hash_nofinnal, tv_hash_read, tv_hash_read_ok, tv_hash_read_ok_finnal);


    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("(hash-elementer: max=%d used=%.0f used-pct=%.1f - VERSION %s Date %s", hash_maxindex, tv_hash_used_elem, tv_hash_used_elem*100/hash_maxindex, VERSION, BUILDDATE);

//	if (move_pointer[0]>=mobilitet[0]) wmopo=mobilitet[0]; else wmopo=1+move_pointer[0];
    printf("\n%d  %d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("(score previous move: %d  searched to %d/%d    hdepth(%d,%d) ", score_previous_move, searched_to_move, mobilitet[0], hdepthmin, hdepthmax);
    if (extended_search_this_iteration>0) printf(" Extended the search at move %d!", extended_search_this_iteration);
//    if (searched_to_move!=searched_to) printf(" DIFF SEARCHED TO "); 

		          dumdouble=henttid();
//    printf("\n%d  %d  %d  %d  %s ", nbm_iteration, my_best_score, 3, 4, 5, " ");
	printf("\ninfo depth %d score cp %d time %d nodes %d", nbm_iteration, my_best_score, (int)(timeusedthismove), (int)tv_nodes);
	if (timeusedthismove>0) printf(" nps %.0f", 100*tv_nodes/timeusedthismove);

    printf(" pv"); mainline(true, 0);



//	printf("\n%d  %d  %d  %d  %s ", 1, my_best_score, 3, 4, 5, " ");
//    printf("( used time before the current move: white = %8.2f    black = %8.2f)", wtid, btid);

//	printf("\n%d  %d  %d  %d  %s ", 1, my_best_score, 3, 4, 5, " ");
//    printf("( time spent in iteration 0 (mate-search): %8.2f)", time_spent_in_it_zero);


//	 if (magic equal 1)  printf("\n%d  %d  %.0f  %d  (%s) ", NULL, NULL, NULL, NULL, happens);

// appears in Arena......     
     }

// here is the move delivered to Arena - NO!!!
// printf("\n%d  %d  %d  %d  %s ", nbm_iteration, best_score[0]*intern, (timeusedthismove), (int)tv_nodes, " ");
//        print_best_move_ply_zero(false);

//         printf(" %d", best_score[0]*intern); 
        // print_vurdering(best_score[0]);

// Dabbaba
// 8.Na3 {(b1a3 1/29
//Ext=1! hash=78 score: -27 v=-17 10/10 sel=4 pawn=-43 rook=2 7 9 -2 -11 mob=-26 saf=44
//<80,-36> nearK=10 cen=-30 pin/cov=10 endg=21 opn=-5 n=1246965 time=12.67 N/S=98419)
// -0.27/7 23}

// Rybka 
//O-O {(00 e3xd4 c5xd4 Qd1c2 e6e5 c4c5 Bd6c7 Na3c4) +0.04/6} 


 
	score_previous_move=best_score[0];

//    if (swhash>0 and bishoppair!=18)  { 
//      printf("\n%d  %d  %d  %d  %s ", 1, 2, 3, 4, 5, " ");
        //printf("  line=");
        //printf(" mline2");        // ses i DOS  
//	    mainline(true, 0);    
//	 }


   if (solution_mark equal '!' and solution_to != false)
     {
        if (best_move_fr[0]==solution_fr and best_move_to[0]==solution_to
//        || best_move_to[0]==solution_fr || best_move_fr[0]==solution_fr   removed 25-10-2008
			) 
		{
        
        printf("\nRight move, DABBABA!\n");
 //       ++solved;
        solution_xxx[solu-1]='+';
        
        if (discztrace>0) fprintf(fp,"\nCorrect solution!\n\n");
        
      }else{
       
        printf("\nWrong, DABBABA...  The right move is ");
        ++unsolved;
        solution_xxx[solu-1]='-';
        if (discztrace>0) fprintf(fp,"\nIncorrect solution!\n\n");
        if (!normal_epd) {
        print_kqrbnp(sq[solution_fr]);
        print_a1_h8(&solution_fr);
                         print_a1_h8(&solution_to);
                         }else{
                         printf("-");
                         print_kqrbnp(sq[solution_fr]);
                         print_a1_h8(&solution_fr);
                        }
        printf("\n");
       }
     }
  
  
zzz:
   ;
}

void computer_and_display()
{  int gem_skift=skift, gem_swhash=swhash;
    char x, gem_pb_on;

   pb_opponents_time=0; pb_oppo_nodes=0;             w_antselply=0;            
   everplay_setup(); nulstil(); matelvl_score=30888;
   pb_count_bioskey=0; pb_count_limit=speedfactor*10; // every 1/20 second

//   tv_hash_error=0; tv_hash_used_elem=0; 
   tv_hash_nofinnal=0; tv_hash_pre_va=0;  
   tv_hash_read=0; tv_hash_read_ok=0; tv_hash_read_ok_finnal=0;
   tv_hash_skriv=0; tv_hash_ejskriv=0; tv_hash_pre_va_hit=0;   // tv_hash_opdat=0; 
   tv_pre_va=0;

   sort_pili(piliwq); sort_pili(piliwr); sort_pili(piliwb);
   sort_pili(piliwn); sort_pili(piliwp);
   sort_pili(pilibq); sort_pili(pilibr); sort_pili(pilibb);
   sort_pili(pilibn); sort_pili(pilibp);

//   limitpawnscore=20 + abs(bewerte_stellung() );
   check_time_at_nodes=10000/16; mark_nodesstop=' '; tpct_it_zero=0;
   black_8=count_black_8_row();

   spm1=0; spm2=0; spm3=0; spm4=0;  
   if (mateinx>0 or (seconds_per_move==0 and st_cs<=0.0 and gameinxmin==0 and moves_inxmin==0 and Fischerstartmin==0)) {target_cs=0.0; hard_cs=0.0; goto level_ready;}

   if (gameinxmin>0 or moves_inxmin>0 or Fischerstartmin>0 or seconds_per_move>0 or st_cs>0.0) calculate_secprmove();
   spm3=secprmove;
   if (more_time_first_move==0 and swhash>0) {
       more_time_first_move=1;
       if (target_cs > 0.0 && max_time > 0 && target_cs * 2.0 < (double)max_time * 0.35) {
           target_cs *= 2.0;
           hard_cs *= 1.5;
           if (hard_cs > (double)max_time * 0.50) hard_cs = (double)max_time * 0.50;
           secprmove = (int)((target_cs + 50.0) / 100.0);
           if (secprmove < 1) secprmove = 1;
       }
   }
   spm4=secprmove;

   //if ((info_out > 0) or
       //(gameplay equal true and status!=self_play and pb_on equal false))
      //printf("\nmaximum timelimit for my move is %d seconds...",secprmove);
   //if (gameplay equal true and dummy_search equal false and status!=everplay)
        //fprintf(gi,"\nmaximum timelimit for my move is %d seconds.",secprmove);

//   if (secprmove>0)
     {last_iteration=max_ply;                                                                      // maxdybde før 20
//	   if (magic equal 8) {ant_sel_ply=ANTSELPLY+w_antselply; last_sel_ply=ant_sel_ply;}  // ok.....?
      check_search=0;}

level_ready:
   keyboard_stop=false; time_stop=false;
   if (status != self_play)
      {gem_pb_on=pb_on; pb_on=false;  pb_on=gem_pb_on;}
                                                                     vu=0;
   if (status equal everplay)
      printf("\nEverplay score - white: %5.2f  black: %5.2f  (white %3.2f%)",
                w_ever, b_ever, (w_ever*100/(w_ever+b_ever+0.0001)));
//	printf(" nulstil simple-kill "); shop(); 
   for (x=0; x<=max_ply; ++x)
      {simple_kill1_to[x]=99; simple_kill2_to[x]=99;
       simple_kill1_fr[x]=0;  simple_kill2_fr[x]=0;
       tv_s_kill1[x]=0;       tv_s_kill2[x]=0;
//       s_kill1_oldpre[x]=0;   s_kill2_oldpre[x]=0;
//       simple_kill1_vu[x]=0;  simple_kill2_vu[x]=0;  // hjaelper det? nej....
//       if (x>0) p[x].e_p=107;   // dirty... fjernet 2 apr 2012 
//       if (x>0) shop();
       //nu ll mo ve[ply]=99;        // dirtysmart, but not enough...
      }

   for (x=0; x<max_moves_in_table; ++x)
      {
             score_locked[x]=false;
             }

//   if (wrand equal 0) random_move=0; else random_move=(random() % wrand);       // vurd_node=-1;    
   gem_sel_vurd[0]=30111;
   always=always_cut;
   if (always equal 2)
     {
              if (!analyze_on && last_iteration>=4) {
                              always=0; 
                            //  else always=1;
                              }else{
                               always =1;
                               }
              } // test p secprmove

// Reset for each move: nulstil for hvert træk 
   centre[0]=0; hdepthmin=127; hdepthmax=-127; 
   timemovestart=henttid(); desperado=0; tv_hashmovemissed=0; tv_henttid=0;
   tv_pseudo_moves=0; tv_nodes=0; tv_cutoff=0; tv_last_ply=0; tv_error=0;
   tv_LMR=0; tv_delay1=0; tv_delay2=0; tv_fsp_1=0;
   for (x=1; x<=24; x+=1) tv_depth[x]=0; 
   tv_nohashhit=0; tv_nullmove=0; tv_moveinnullline=0; hashHit4ply=0; hashHit4plyScore=0; hashHitSw10=0; 
   tv_repeat=0; tv_pat=0; matesearch_score=no_good_found;

   gem_full_evalu=full_evalu;
   iteration=1; sel_ply_now=false;
   if (mate_search != 0 and iterativ equal +1 and pb_on equal false
		and secprmove>3)  // not much time left......        zeitnot 
     {sel_ply_now=true; 
//		ant_sel_ply=0;    // hmmmmm fjernes...
      iteration=1;    // was zero before nov 2011
      skift=0; swhash=0;
      full_evalu=0;
      count_sel_checks[0]=0;
//      sel_side[0]=intern;
      gen_moves_ply_zero();
      if (mobilitet[0] equal 0)
         {iteration=1; skift=gem_skift;
          full_evalu=gem_full_evalu; swhash=gem_swhash;}
      else {mslim[0]=8;
            if (secprmove equal 0)            // hmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmmm
               {mate_sch_pos[0]=((double)speedfactor/10)*
                         (double)mate_search*1000*(double)last_iteration/4;
                msmax=(((double)last_iteration*20000)-10000)
                         *((double)mate_search/10)
                         *(double)speedfactor/10;
 
               }
            else
               {mate_sch_pos[0]=9000+(100*(double)speedfactor);
 
                msmax=(double)secprmove*(double)speedfactor*50;
    
               }
           }
     }

   tv_printline= -1 * qtrace;
   initialize_best_score();
   q_test=false;

   if (iterativ != +1 and secprmove equal 0) iteration=last_iteration;

   for (; (iteration<=last_iteration
           and (mate_found() equal false or mate_ply>=iteration
                or pb_on equal true)
           and keyboard_stop equal false  and time_stop equal false
                                     and q_test equal false
           and (iteration<3 or move_fr[0][1] != stop or pb_on equal true));  // zeitnot?!?  1maj 5->3
                               ++iteration)
          {extended_search_this_iteration=0;
		   if (iteration equal 1 or iterativ != +1)
             {skift=gem_skift; swhash=gem_swhash;
   
//              first_dynamic_sel_ply[0]=99;
              sel_ply_now=false;
              gen_moves_ply_zero();
          
             }
           
           if (iteration equal 1 && move_fr[0][0] != stop) {
               best_move_fr[0] = move_fr[0][0];
               best_move_to[0] = move_to[0][0];
           }
           if (iteration > 1 && target_cs > 0.0) {
               double el = henttid() - timemovestart + pb_opponents_time;
               if ((hard_cs > 0.0 && el >= hard_cs) || el >= target_cs * 0.70) {
                   time_stop = true;
                   break;
               }
           }
           if (move_fr [0][0] equal stop)
             {iteration=last_iteration+1;
              goto zzz2;
             }
           else
             computer_x();
          }

   if (move_fr[0][0] != stop) make_display();
zzz2:

   if (gameinxmin>0 or moves_inxmin>0 or Fischerstartmin>0) secprmove=0;      // hmmmmmmm
   tv_allnodes+=tv_nodes;
     skift=gem_skift; swhash=gem_swhash;
     full_evalu=gem_full_evalu; // aht mat i matesch
}

          


void menu_diverse()
  {

   char valg='0';
	int dumint;
       //  FILE *fp;
   for (; valg!='X'; )
      {printf("\n 1  Danish=German / English letters   ");
       printf("%s",men_letter);
       
       printf("\n 4  Value of queen : %d",men_value[6]);
       printf("\n 5  Value of knight: %d",men_value[3]);
       printf("\n 6  Moves without capture/pawnmove: %d",(int)p[0].draw50);
       printf("\n 7  Give draw a score of: %d",draw_score);
       printf("\n    total nodes in this session: %8.0f", tv_allnodes);
       printf("\n    max seconds for a move in this session: %6.2f",
                maxmovetime/100);
       printf("\n    avg seconds for the %8.0f moves in this session: ",
                tv_sessionmoves);
       if (tv_sessionmoves equal 0) printf("0");
       else printf("%4.2f",(tv_sessionmovetime / (100*tv_sessionmoves)) );
       printf("\n    max value reached for pawnstructure: %d ", maxpawn);
//       printf("\n    pawn limit exceeded %6.0f times", pawnexceed);
//       printf(" out of %8.0f\n", totalexcd);
       printf("\n--------------------------------------");
       print_pc_speed();
       printf("\n--------------------------------------\n");
       printf("\n X  Back to the main menu");
       printf("\n\n? ");
       scanf_char(&valg); valg=toupper(valg);
       if (valg equal '1')
          {if (men_letter[0] equal 'B') strlcpy(men_letter,"P  NBRQK",sizeof(men_letter));
           else                         strlcpy(men_letter,"B  SLTDK",sizeof(men_letter));
          }
      
       
       if (valg equal '4')
          {printf("queen value ? ");
           scanf_int(&men_value[6]);
          }
       if (valg equal '5')
          {printf("knight value ? ");
           scanf_int(&men_value[3]);
          }
       if (valg equal '6')
          {printf("number of halfmoves ? ");
           scanf_int(&dumint); p[0].draw50=(char)dumint;
          }
       if (valg equal '7')
          {printf("draw value ? ");
           scanf_int(&draw_score);
          }




      }
  }

void loaded_pos() {
     
     printf("\nposition loaded.\n");
     printf("to analyze this position now,\n");
     printf("go back to main menu and select (2)\n");
     press_any_key_to_continue();
     }                  

void menu_positions()
  {

    char valg='0';
   for (; valg!='X'; )
      {printf("\n\n");
      
       printf("\n 1  Quit");
       printf("\n 2  The matesearch finds g4+!! in a few seconds. (1,0,0)");
       printf("\n 3  Mate in 3 - 1.Nh6++ (4,4,0)");
 
       printf("\n 4  1.b7. quiet deep move: 4.Kb6! (4,6,0). Mate in 5 moves.");
       printf("\n 5  Mate in 12!! - in one second by the matesearch.");
       printf("\n 6  Mate in 2 moves by 1.Bb1!  (4,4,0)");
       printf("\n 7  Mate in 4 moves by 1.Rb6! (6,2,0)");
       printf("\n 8  Colditz-test 30: 1.Bxe5! (2,6,0)");
       printf("\n 9  P. Heine <> Larsen.  1.Bh4! (6,4,0) - yet too hard...");
       printf("\n A  Mate in 6 by 1.Kc2+ (discovered check...) (2,10,0)");
       printf("\n B  Kf6! (6,4,0) threat to a piece should extend the search");
       printf("\n C  Rg7+! - draw by repetition");
       printf("\n D  1. Qf1+# (6!,8!,0) - when is the mate in 7 seen?");
       printf("\n E  Type or copy/paste in a position");
       printf("\n F  Rd6 stalemate");
       printf("\n G  -,Rd6 stalemate");
       printf("\n H  -,Qc6 with mate");
       printf("\n I  Qc6 with mate");
       printf("\n J  Rh8+! mate in 6");
       printf("\n K  Re8+! (2,2,0) check-search/matesearch finds this");
       printf("\n L  Rxf4! (2,2,0) check-search/matesearch test...");
       printf("\n M  Position: 1.d7 mate in 2");
       printf("\n N  Position: 1.d6 mate in 3");
       printf("\n X  Back to the main menu");
       printf("\n\n? ");

       scanf_char(&valg); valg=toupper(valg);

       if (valg equal '1') {
                exit(0);
                }
       
       
       if (valg equal '2')
         {strlcpy(xxx,"q7/1p2pppb/7p/1P5k/4PP1b/2P3PP/1N1N3K/6B1/w g3-g4+!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }


       if (valg equal '3')
   {strlcpy(xxx,"3B1rk1/1B2bNpp/1pP2p2/pp5n/5n1r/RQP3Pq/R4P1P/6K1/w Nf7-h6+!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal '4')
         {strlcpy(xxx,"k1b5/P1P5/PPpP4/2K5/8/8/2p5/8/w  b6-b7+!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal '5')
{strlcpy(xxx,"3nn3/2p2p1k/1p1pp1p1/p2B3p/r2B2N1/4P2N/3PKPP1/6q1/w  Nh3-g5+!",BUFFERSIZE);

          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal '6')
         {strlcpy(xxx,"Q7/8/8/8/4B3/2K5/b7/k7/w  Be4-b1!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal '7')
         {strlcpy(xxx,"1R6/2p5/p1K5/k7/8/1P6/2P5/8/w Rb8-b6!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal '8')

         {strlcpy(xxx,"Q7/p4rkp/3q4/2p1p1N1/P1P5/8/7B/7K/w Bh2xe5!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }
       if (valg equal '9')
    {strlcpy(xxx,"1r3kr1/1bR1bp2/p3p3/3pP3/Rn4p1/6B1/1P2BPP1/3N2K1/w Bg3-h4!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }
       if (valg equal 'A')
         {strlcpy(xxx,"3r2bk/5p1p/4p3/8/1PP5/1PK4r/1Q6/B3b3/w",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }
       if (valg equal 'B')
         {strlcpy(xxx,"8/6n1/2p4p/R1P1K3/2P5/4P3/P6P/r5k1/w Ke5-f6!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }
       if (valg equal 'C')
         {strlcpy(xxx,"8/4bK1k/npp4p/3p4/4p3/5nR1/8/8/w Rg3-g7+!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
       if (valg equal 'D')
         {strlcpy(xxx,"8/8/p5q1/1p6/1P6/5K2/5Q1p/7k/w Qf2-f1+!",BUFFERSIZE);
          make_array_ply_zero();
          show_board();
          loaded_pos();
         
         }
       if (valg equal 'E')
         {printf("\n Type or copy/paste in a position - be careful!");
          printf("\n [example:] the startposition look like this");
          printf("\n  rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR/w\n? ");
          scanf_string();
          make_array_ply_zero();
          show_board();
          loaded_pos();
          
         }
         if (valg equal 'F')
          {strlcpy(xxx,"K2R4/8/k6q/8/8/8/8/8/w Rd8-d6! ",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
          
          }
         if (valg equal 'G')
          {strlcpy(xxx,"k2r4/8/K6Q/8/8/8/8/8/b Rd8-d6! ",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
           
          }
         if (valg equal 'H')
          {strlcpy(xxx,"K2R4/8/k6q/8/8/8/8/8/b Qh6-c6! ",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
           
          }
         if (valg equal 'I')
          {strlcpy(xxx,"k2r4/8/K6Q/8/8/8/8/8/w Qh6-c6! ",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
           
          }
         if (valg equal 'J')
          {strlcpy(xxx,"r3rbk1/ppq2pp1/2p3P1/8/2n3P1/2N5/PPP2P2/1KQR3R/w Rh1-h8!",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
          
          }
         if (valg equal 'K')
          {strlcpy(xxx,"7k/n7/8/8/4Rp2/8/8/7K/w Re4-e8+!",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
           
          }
         if (valg equal 'L')
          {strlcpy(xxx,"7k/n6r/8/8/4Rp2/8/8/6KN/w Re4xf4+!",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
          
          }
         if (valg equal 'M')
          {strlcpy(xxx,"k7/8/1K1P4/8/8/8/8/8/w d6-d7!",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
         
          }
         if (valg equal 'N')
          {strlcpy(xxx,"k7/8/1K6/3P4/8/8/8/8/w d5-d6!",BUFFERSIZE);
           make_array_ply_zero();
           show_board();
           loaded_pos();
           
          }
      }
}



void winboard_analyze() {
     
 //  char *i;
  // char path[1024];
  
  // double timeteststart;
   qtrace=-30000; filtrc_error=0; // wrand=0;  hmmmmm
   scoresum=0,unsolu=0;
   
//     last_iteration=100; ant_sel_ply=2; check_search=2;
     last_iteration=max_ply; check_search=0;  //ant_sel_ply=2;      // hmmm fjernes...
// secprmove=30000; gameinxmin=0; Fischerstartmin=0; Fischersecmove=0; mateinx=0; /* mate_search=10; */  
//   	moves_inxmin=0; min_forxmoves=0; better?

//          mate_search=0; 
//	it4_qdyn=100; 
	secprmove=0;              
     
  //   strcpy(solution_xxx,"..................................................");
     run_test = true; init_hash(); mpc=0; score_previous_move=0;

     exitsolfound = false;
     info_out=0;
     filztrace=1;
     strlcpy(xxx,gem_xxx,BUFFERSIZE);
     make_array_ply_zero();
     
     discztrace = 0;  
	            printpreval=1;
                printhash=0;   
                discztrace = 22;
                fp=fopen("dabbaba.trc","w");
     computer_and_display(); 
//             fclose(filptr);
     pb_move_ready=false;
     }
      
void show_SEE()
{ char x, ch2, ch3;  // y
	x=a1; printf("\n");
next:
	if ((sq[x]>=w_p or sq[x]<=b_p) and 
		 (x==e5 or find_SEE_value(x)!=0)		
	   )
		{//printf("\n");

		 printf(" ** SEE %d ", men_value[abs(sq[x])]);
         sq120_to_koordinat(&x, &ch2, &ch3);
         printf(" %1c%1c",'a' - 1 + ch2, '0' + ch3);
		 if (x==e5) printf("\ne5e5e5e5e5e5e5e5e5e5e5 e5 e5 e5 = %d \n", find_SEE_value(x));	
		 else       printf(" %d ** \n", find_SEE_value(x));    
	    }      
	if (x<h8) {++x; goto next;}
}     
     
 
 
void testfil()
  {FILE *filptr;
   char *i;
  // char path[1024];
   int gem_ztrace=qtrace, gem_info=info_out, take_a_look=0, 
   screen_info,posnr;
   int gemwrand=wrand, gemposnr;
   double timeteststart, timefortest;
   qtrace=-30000; filtrc_error=0; wrand=0;
   scoresum=0,unsolu=0;
   
   solved=0; unsolved=0;      solu=0;   // added 25-10-2008

   printf("Type in an epd filename [example: wac.epd]\n");
   printf("(must be in engine folder)\n");
   printf ("or choose from below:\n\n");
   printf("  (e=endgame, i=insufmat, rb=rookbish\n");
   printf("  b=badmoves, bt=bt2630, c=Colditz, l=Larsen1,");
   printf(" m=matesrch, t=timetest, s=start, w=work)\n\n? ");
   scanf_string(); strlcpy(filnavn, xxx,sizeof(filnavn));
   if (!strcmp(filnavn,"b")) {
                           strlcpy(filnavn,"badmoves.epd",sizeof(filnavn));
                           normal_epd = false;
                           }else
   if (!strcmp(filnavn,"bt")) {
                            strlcpy(filnavn,"bt2630.epd",sizeof(filnavn));
                            normal_epd=false;
                            }else
   if (!strcmp(filnavn,"c")) {
                           strlcpy(filnavn,"Colditz.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"e")) {
                           strlcpy(filnavn,"endgmate.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"i")     ) {
                           strlcpy(filnavn,"insufmat.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"rb")) {
                            strlcpy(filnavn,"rookbish.epd",sizeof(filnavn));
                            normal_epd=false;
                            }else
   if (!strcmp(filnavn,"l")) {
                           strlcpy(filnavn,"Larsen1.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"m")) {
                           strlcpy(filnavn,"matesrch.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"h")) {
                           strlcpy(filnavn,"hash.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else
   if (!strcmp(filnavn,"t")) {
                           strlcpy(filnavn,"timetest.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else{
                           normal_epd=true;
                           }
   if (!strcmp(filnavn,"s")) {
                           strlcpy(filnavn,"start.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else{
                           normal_epd=true;
                           }
   if (!strcmp(filnavn,"w")) {
                           strlcpy(filnavn,"work.epd",sizeof(filnavn));
                           normal_epd=false;
                           }else{
                           normal_epd=true;
                           }
                           
   filptr = fopen(filnavn,"r");
   if (filptr equal NULL)
      {printf("Bad OPEN of file..."); goto testfil_exit;}
   strlcpy(solution_xxx,"..................................................",sizeof(solution_xxx));
   run_test = true; init_hash(); mpc=0; score_previous_move=0;
   printf("Which position number do you want (0=all)\n? ");
   scanf_int(&posnr); gemposnr=posnr;
   if (posnr <= 0)
     {printf("Pause at every position (1=yes)\n? ");
      scanf_int(&take_a_look);}
   else take_a_look=1;
   printf("Make a tracefile (dabbaba.trc) (depth/0=no)\n? ");
   scanf_int(&discztrace);
   if (discztrace>0) {fp=fopen("dabbaba.trc","w");
      printf("Print read and write hash (1=yes/0=no)\n? ");
      scanf_int(&printhash);
      printf("Print prevalue of moves (1=yes/0=no)\n? ");
      scanf_int(&printpreval);
		            }

   printf("Exit position when right move is found (1=yes)\n? ");
   scanf_int(&exitsolfound);
   printf("Show full info? (1=yes)\n? ");
   scanf_int(&screen_info);
   if (screen_info) {
                    info_out=1, filztrace=1;
                    }else{
                    info_out=0, filztrace=0; 
                    }     
    
//hopdab4:
   i = fgets(xxx, 120*2, filptr);
   timeteststart=henttid();

   for (; i != NULL and solu<50;)
      {printf("\n%s",xxx);
       if (xxx[0] != '#' and posnr>=0)
         {++solu;
          if (posnr==solu or posnr==0)
            {make_array_ply_zero();
			 if (magic==44) show_SEE();
               printf("\n%s",solution_xxx);
             if (take_a_look==1)
                {press_any_key_to_continue();
                 printf("\nComputing a move now.....\n");}

//             mpc=0; score_previous_move=0;   // 18/4 2012   

   run_test = true; mpc=0; score_previous_move=0;      // 20/6 2012
   // er gjort 50 linier oppe........................
   
             init_hash(); computer_and_display(); pb_move_ready=false;
             scoresum+=best_score[0];
             //mpc+=2;
             if (solution_mark equal '!' and solution_to != false)
                          {if (best_move_fr[0]==solution_fr and
                   best_move_to[0]==solution_to)
                {++solved;  
                if (!normal_epd) solution_xxx[solu-1]='+';
                }
               else
                { ; if (!normal_epd) solution_xxx[solu-1]='-';}   // ++unsolved 
              }
             else if (solution_mark equal '?' and solution_to != false)
                   {if (best_move_fr[0]!=solution_fr or
                        best_move_to[0]!=solution_to)
                     {++solved;  
                     if (!normal_epd) solution_xxx[solu-1]='+';
                     
                     }
                    else
                     {  if (!normal_epd) solution_xxx[solu-1]='-';} //++unsolved;
                   }
                  else { 
                       solution_xxx[solu-1]='?';
                       unsolu++;
                       }
             if (take_a_look equal 1) press_any_key_to_continue();
             i = fgets(xxx, 120*2, filptr);
             if (posnr>0 or keyboard_stop equal true) i=NULL;
            }
          else i = fgets(xxx, 120*2, filptr);
         }
       else
         {if (xxx[1] equal 'x') /* ndlsning indtil videre.. */
              i=NULL;
          else
              {if (posnr<0 and xxx[0] != '#') ++posnr;
               i = fgets(xxx, 120*2, filptr);}
         }
      }

   printf("\n [+ :solved]  [- :wrong]  [? :no solution in the input-position]\n"); 
   line_with_numbers();
   printf("\n%s\n",solution_xxx);
   timefortest=(henttid()-timeteststart)/100;
   printf("\n The test lasted for %8.2f sec.     %d positions solved",
                      timefortest, solved);
   printf("\n %d positions wrong solution  |  %d positions unsolved/without a solution\n", unsolved, unsolu+unsolved);
   printf(" Sumscore = %10.0f\n",scoresum);
   if (filtrc_error>0) printf("\n*** %8.0f errors found ***",filtrc_error);
   if (gemposnr <= 0) {press_any_key_to_continue();}
   run_test = false; qtrace=gem_ztrace; info_out=gem_info;
   fclose(filptr);
testfil_exit:
   wrand=gemwrand;
   if (discztrace>0)
      {fprintf(fp,"\n%8.2f sec.   End of Disc-ztrace\n",timefortest);
       discztrace=0;}// i2=fclose(fp);}
  }




void make_real_move()
{   rnd_seed=2*wtid+3*btid+henttid()+pctid*100;  // using white and blacks used time should work - at least againt humans...
	--ply; --ply_1;
   p[0]=p[1]; ++mpc; 
//                      printf(" make real move calc hashkey "); shop();   
   change_black_white(); calculate_hashkey(); change_black_white();  // kan slettes.....
   if (p[0].hash_id!=uli_id or p[0].hash_idx!=uli_idx)  // kan slettes..... Nej, det er sket...
    {happens[2]='2';

     p[0].hash_id=uli_id; p[0].hash_idx=uli_idx;  // kan slettes.....
    }
   store_hash_for_3xrepeat();
   b_materiel[0]=b_materiel[1];  w_materiel[0]=w_materiel[1];
}


void remove_evt_pseudomoves()
{  // for ogsaa at fjerne pseudomoves i varianter af skak,
   // laves en minisearch...
   int aa, ab, ac, ad, ae, af, ag, ah, ai, aj, ak, al, am, an, ao, ap;
   aa = ab = ac = ad = ae = af = ag = ah = ai = aj = ak = al = am = an = ao = ap = 0;
   aa=last_iteration; ab=ant_sel_ply; ac=check_search; ad=mate_search;
   ae=iterativ; af=info_out; ag=secprmove; ah=gameinxmin; ai=mateinx;
   aj=swhash; ak=moves_inxmin; al=min_forxmoves; ap=sel_delay[0];
   am=Fischerstartmin; an=Fischersecmove; ao=seconds_per_move;
   last_iteration=1; ant_sel_ply=1; check_search=0; mate_search=0; sel_delay[0]=-500;
   iterativ=0; info_out=0; secprmove=0; seconds_per_move=0; gameinxmin=0; mateinx=0; swhash=0;
   moves_inxmin=0; min_forxmoves=0; Fischerstartmin=0; Fischersecmove=0; 
   intern*=-1; noprint=true;
   computer_and_display();
   intern*=-1; noprint=false;

   last_iteration=aa; ant_sel_ply=ab; check_search=ac; mate_search=ad;
   iterativ=ae; info_out=af; secprmove=ag; gameinxmin=ah; mateinx=ai;
   swhash=aj; moves_inxmin=ak; min_forxmoves=al; sel_delay[0]=ap; 
   Fischerstartmin=am; Fischersecmove=an; seconds_per_move=ao;
}

void end_selfplay_game()
{   status=normal_game;
  
      show_seconds_used();
  
}

void turn_gamesaving_on()
{
   if (xboard) return;   
    if (save_games equal false)
      {
       save_games=true;
       pgn=fopen("games.txt","w"); fprintf(pgn,"\n\n\n[Event \"x\"]\n");
  
   }
}

int game_over()
{       
      
        if (variant) {                            
              
        if (game_evt_draw() equal true or 
             chess_variant equal rooksquare and rooksquare_mate() equal true)  {
        return true; 
        }

    
        if (chess_variant equal rooksquare and rooksquare_mate() equal true 
        or chess_variant equal extinct and extinct_mate() equal true )  {
        return true; 
        }}
        
             
        if (!variant && game_evt_draw() equal true) {
        return true; 
        }
        
        
        return false;
      
        }
        
                      



       void helpmenu() {
        char valg='0';
	   int dumint, valg2;
	   int aa, ab, ac, ad, ae, af, ag, ah, ai, aj, ak, al, am, an, ao, ap;
       info_out=1, qtrace=0;
   for (; valg!='!'; ) {
        
        printf("\n");
        printf("\n 0  Level: ");
        if (seconds_per_move>0) printf(" %d seconds pr. move",seconds_per_move);
       if (gameinxmin>0) printf(" Game in %d minutes",gameinxmin);
       if (moves_inxmin>0) printf(" %d moves in %d minutes", moves_inxmin, min_forxmoves);
       if (mateinx>0) printf(" Mate in %d moves",mateinx);
       if (seconds_per_move equal 0 and gameinxmin equal 0 and mateinx equal 0
           and moves_inxmin equal 0 and Fischerstartmin equal 0)
        {printf("fixed depth - see next line");
         printf("\n 1  (x,x,x) Brute-force depth: %d",(int)last_iteration);
         printf("  selektive depth: %d",(int)ant_sel_ply);
//         printf("  check-search depth : %d",check_search);
         }
        printf("\n 1  Quit");
        printf("\n 2  Compute a single move in the current testposition");
      
       printf("\n 3  Menu: positions");
       printf("\n 4  Menu: Special options");
       printf("\n 5  Chesspositions in files");
       printf("\n 6"); //  Top-kill : %d",top_kill);
       printf("  selektiv search dynamic limit: %d",it4_qdyn);
//       printf("   initiativ change : %d",skift);
       printf("\n 7  Iterativ search : %d",iterativ);
       printf("   simple-kill : %d",s_kill);
       printf("   always-cutoff it. 2: %d",always_cut);
//       printf("\n A  trace: %d",qtrace);
       printf("\n A  screen-info: %d",info_out);
       printf("  full evaluation: %d",full_evalu);
       printf("\n C  Weights - mobility : %d",wmobil);
       printf("   centre : %d",wcentr);
       printf("   opening-tips : %d",wopen);
       printf("  king safety : %d",weightkingsaf);
       printf("\n D  hash : %d  random : %d", swhash, wrand);
       printf("\n E  Bishop pair......: %d",bishoppair);
//       printf("    QbackOP factor NOT USED : %d",exchf);
       printf("\n J  Magic number.....: %d",magic);
       printf("    weight pawnstruct. : %d",wpawn);
//       printf("    quiet-pos sel.depth: %d",quiet_depth); 
//       printf("  experiment-quit: %d",experiment_quiet);   
       printf("\n K  King centre: %d",king_centre);
       printf("    King corner: %d",king_corner);
       printf("    P near K: %d",P_near_enemy_K);
       printf("    Rook: %d",rook_placement);
//menu_50:
       

       printf("\n\n? ");
       scanf_char(&valg); valg=toupper(valg);

       if (valg equal '1') {
                exit(0);
                }
       
       if (valg equal '0'){
                
         printf("\n 1. x seconds pr. move");
         printf("\n 2. game in x minutes");
         printf("\n 3. y moves in x minutes");
         printf("\n 4. fixed depth");
         printf("\n 5. mate in x moves\n\n? ");
         set_levels_to_zero(); 
        // full_evalu=1; mate_search=10; removed 23-10-2008
         scanf_int(&valg2);
         if (valg2 equal 1)
             {printf("\nseconds pr. move\n? ");
              scanf_int(&dumint); secprmove=dumint; seconds_per_move=dumint;}
         if (valg2 equal 2)
             {printf("\nminutes pr. game\n? ");
              scanf_int(&dumint); gameinxmin=dumint;}
         if (valg2 equal 3)
             {printf("\nnumber of moves\n? ");
              scanf_int(&dumint); moves_inxmin=dumint;
              printf("\nin minutes\n? ");
              scanf_int(&dumint); min_forxmoves=dumint;}
         if (valg2 equal 4) valg='1';
         if (valg2 equal 5)
             {printf("\nnumber of moves\n? ");
              scanf_int(&dumint); mateinx=dumint;
              full_evalu=0;    mate_search=0;/* hmm */        matelvl_stop=true;
              if (mateinx<0) {mateinx=0-mateinx; matelvl_stop=false;}
              last_iteration=(2*mateinx)-1; ant_sel_ply=1; check_search=0;
             }
        }
       if (valg equal '1')
         {printf("Brute-force depth\n? ");
          scanf_int(&dumint); last_iteration=(char)dumint;
          printf("selektive depth\n? ");
     //     printf("(should be even; 6 is recommended)\n? ");
          scanf_int(&dumint); ant_sel_ply=(char)dumint;
//          printf("check-search depth\n? ");
     // printf("check-search depth (should be even; 4 evt. 2 is recommended)\n? ");
//          scanf_int(&dumint); check_search=dumint;
         }
       if (valg equal '2') {strlcpy(xxx,gem_xxx,BUFFERSIZE);
                            make_array_ply_zero();
			  mpc=0; score_previous_move=0;   // 18/4 2012 
   aa=last_iteration; ab=ant_sel_ply; ac=check_search; ad=mate_search;
   ae=iterativ; af=info_out; ag=secprmove; ah=gameinxmin; ai=mateinx;
   aj=swhash; ak=moves_inxmin; al=min_forxmoves; ap=sel_delay[0];
   am=Fischerstartmin; an=Fischersecmove; ao=seconds_per_move;


                            init_hash(); computer_and_display(); pb_move_ready=false;




   last_iteration=aa; ant_sel_ply=ab; check_search=ac; mate_search=ad;
   iterativ=ae; info_out=af; secprmove=ag; gameinxmin=ah; mateinx=ai;
   swhash=aj; moves_inxmin=ak; min_forxmoves=al; sel_delay[0]=ap; 
   Fischerstartmin=am; Fischersecmove=an; seconds_per_move=ao;






                           }
       if (valg equal '3') menu_positions();
       if (valg equal '4') menu_diverse();
       if (valg equal '5') testfil();
       if (valg equal '6')
         {
          printf("selektiv search DYNAMIC limit (999=no)\n? ");
          scanf_int(&dumint); it4_qdyn=dumint;
          //printf("initiative change side in selektiv search (1=yes)\n? ");
          //scanf_int(&dumint); skift=dumint;
         }
       if (valg equal '7')
         {
          printf("iterative search (1=yes)\n? ");
          scanf_int(&dumint); iterativ=dumint;
          printf("simple killers (0=no, 1,2(mate) (3='advanced'...) )\n? ");
          scanf_int(&dumint); s_kill=dumint;
          printf("always cut off (0=no,1=yes,2=auto)\n? ");
          scanf_int(&dumint); always_cut=dumint;
         }
       if (valg equal 'A')
         {//printf("trace depth 0-99\n");
          //printf("   (-30000 = print line every 30000 nodes)\n\n? ");
          //scanf_int(&qtrace);
          printf("information on screen (1=yes, 2=delvurderinger, 0=no)\n? ");
          scanf_int(&dumint); info_out=dumint;

          printf("full evaluation (1=yes, 0=no=only materiel)\n? ");
          scanf_int(&dumint); full_evalu=dumint;
         }
         if (valg equal 'C')
         {//printf("weights (8=normal, 16=double, 4=half etc.)\n");
          printf("mobility\n? ");
          scanf_int(&wmobil);
          printf("centre\n? ");
          scanf_int(&wcentr);
          printf("opening-tips\n? ");
          scanf_int(&wopen);
          printf("king safety\n? ");
          scanf_int(&weightkingsaf);
         }
       if (valg equal 'D')
          {//printf("mate search size at iteration 4 (0=none)\n? ");
           //scanf_int(&dumint); mate_search=dumint;
           printf("use hashtables (0=no, 1=prevalue, 78=use scores)\n? ");
           scanf_int(&dumint); swhash=dumint;
        printf("weight random opening moves\n? ");
           scanf_int(&dumint); wrand=dumint;
          }
       if (valg equal 'E')
          {printf("bishoppair weight\n? ");
           scanf_int(&dumint); bishoppair=dumint;
           //printf("QbackOp factor\n? ");
           //scanf_int(&dumint); exchf=dumint;
          }

       if (valg equal 'J')
         {
          //printf("( 3 iteration 1: no cut-off; try all moves)\n");
          //printf("( 4 don't try to save time on pawn-evaluation)\n");
          //printf("( 5 no extra make-array-ply-zero in 2) compute a move)\n");
          //printf("( 6 no change side by non-quiet positions)\n");
          //printf("(13 don't display ++-+-+...... line)\n");
          scanf_int(&magic);
          printf("\n\n weight pawn structure\n\n? ");
          scanf_int(&wpawn);
          //printf("\n\n check quiet pos. depth in sel. search(0=never)\n\n? ");
          //scanf_int(&quiet_depth);
        }


       if (valg equal 'R') {if (wrand==0) wrand=8; else wrand=0;}
       if (valg equal 'S')
           {if (mate_search==0) mate_search=10; /* hmm */  else mate_search=0;}
       if (valg equal 'T')
         {last_iteration=2; check_search=2; //  ant_sel_ply=2;
          mate_search=0; wrand=0; secprmove=0;  //  it4_qdyn=100;
         }

      
       if (valg equal 'Y')   // hard-coded position
   {strlcpy(xxx,"K1k4/8/P1r5/4rR2/5B2/4P1b1/7q/5Q2 w",BUFFERSIZE);   // SEE på e5
//   {strcpy(xxx,"1k6/3R4/4K3/8/8/8/8/8 w ");   // KRK - mate in 5 - test hashtables
//       {strcpy(xxx,"8/7p/2k1bR2/2p5/2p1rBp1/2K5/PP5P/8 w ");   // depth.......
       make_array_ply_zero();
       show_board(); loaded_pos();
            }
       if (valg equal 'Z')   // hard-coded position
//   {strcpy(xxx,"8/8/2k5/3R4/4K3/8/8/8 w ");   // KRK - mate in 9 - test hashtables
   {strlcpy(xxx,"r3k2r/1ppq1ppp/p2bpn2/3pP3/P7/2N1P3/1PPBbPPP/R2Q1RK1 w ",BUFFERSIZE);   // score 2 isf -100
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'L')   // hard-coded position
   {strlcpy(xxx,"r3k2r/1ppq1ppp/p2bpn2/3pP3/P7/2N1P3/1PPBbPPP/R2Q1RK1 w ",BUFFERSIZE);   // score 2 isf -100
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'M')   // hard-coded position
   {strlcpy(xxx,"8/8/2p5/P1N2ppk/8/4K1PP/6b1/8 b ",BUFFERSIZE);   // play -,Bf1 to stop the passed pawn
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'N')   // hard-coded position
   {strlcpy(xxx,"1k4rr/1bpnqp2/1pnpp3/p5p1/2PPP3/1NP2P2/PKQ1BBP1/3R3R b ",BUFFERSIZE);   // do not play a5a4
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'O')   // hard-coded position
//   {strcpy(xxx,"8/4ppk1/6p1/1N5p/P5n1/6P1/4KP1P/8 b ");   // do not play Nxh2, but stop the passed pawn
      {strlcpy(xxx,"2r5/pp1qrpk1/2n2np1/1P1p3p/N2P4/P3NP2/3Q2PP/2R1R1K1 b ",BUFFERSIZE);   // Nc6e5;Dab357 played this
// check the search; try Nd8 and Nb8 before Ne5
// if the score drops try the remaining moves
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'P')   // hard-coded position
   {strlcpy(xxx,"bq4k1/5pbp/p2r2p1/2pPp3/P1P1P3/r1BR1BPQ/5P1P/3R2K1 w ",BUFFERSIZE);   // do not play Bxe5
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'U')   // hard-coded position
			   {strlcpy(xxx,"K1k1r3/8/P1r5/4RR2/5B2/4P1b1/7q/5Q2 b",BUFFERSIZE);  // SEE på e5
//   {strcpy(xxx,"8/8/pRnPk1K1/2P5/2r5/8/8/8 b ");   // avoid Rxc5 --> RN<>R
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'V')   // hard-coded position
   {strlcpy(xxx,"1k4rr/1bpnqp2/1pnpp3/6p1/p1PPP3/2P2P2/PKQNBBP1/3R3R b ",BUFFERSIZE);   // pawn a4 will be lost
//   {strcpy(xxx,"7k/8/7K/8/P7/8/8/8 w ");   // passed pawn selective move
       make_array_ply_zero();
       show_board(); loaded_pos();
            }


       if (valg equal 'X')   // hard-coded position
 //  {strcpy(xxx,"8/4ppk1/6p1/1N5p/P52/5PP1/4K2n/8 b ");   // do not play Nxh2, but stop the passed pawn
//   {strcpy(xxx,"8/4ppk1/6p1/PN5p/8/6P1/4KP1n/8 b ");   // understand the promotion
//   {strcpy(xxx,"3q3k/1pp3pp/5p2/1P6/4PQ2/3B2P1/1r3b1P/R6K b ");  // timetest-6
 //    {strcpy(xxx,"kr4r1/pp1P4/4p1q1/P1Np3p/2pP1p2/2P5/2P2RnP/RQ5K b ");  // giver beep NIX timetest-8 
//      {strcpy(xxx,"r4rk1/1bqn1pbp/pp4pB/4p1Nn/P3P2Q/2NB4/1PP3PP/R4RK1 b ");  // giver beep timetest-7 
       {strlcpy(xxx,"r3brk1/p6p/2p2p2/2Pp1p2/3QqP2/P2N4/1P4PP/R4RK1 w ",BUFFERSIZE); // dab hash78 Nd3f2 looses Q
       make_array_ply_zero();
       show_board(); loaded_pos();
            }

       if (valg equal 'W')   // hard-coded position
 //  {strcpy(xxx,"8/4ppk1/6p1/1N5p/P52/5PP1/4K2n/8 b ");   // do not play Nxh2, but stop the passed pawn
//   {strcpy(xxx,"8/4ppk1/P5p1/1N5p/6n1/6P1/4KP2/8 b ");   // understand the promotion
//   {strcpy(xxx,"1k4rr/1bpnqp2/1pnpp3/6p1/2PPP3/p1P2P2/PKQNBBP1/3R3R w ");   // score +80 is correct
//   {strcpy(xxx,"4r1k1/6p1/1R3b2/2P1N2K/5P2/6r1/8/4R3 b "); // don't announce mate
//   {strcpy(xxx,"1k4rr/1bpnqp2/1pnpp3/6p1/2PPP3/K1P2P2/P1QNBBP1/3R3R b ");   // score +80 is correct
//{strcpy(xxx,"3qk2r/prp1bpp1/4pn1p/8/1p1PN3/6P1/PPP1QP1P/R1B2RK1 w ");  // dab406  Bc1e3?? hash78 beep loop find-move-index
//{strcpy(xxx,"2b5/5k2/4pNpp/p3R3/3r4/6P1/5PKP/8 w  "); // dab418 spiller Rc5 med hash78 og nullmove on
//{strlcpy(xxx,"rn1q1rk1/pp1n1ppp/4p3/3p2N1/1b6/1PN1P3/P1P2PPP/R1BQ1RK1 w  ",BUFFERSIZE); // dab418 spiller Qd3 med hash78
//{strlcpy(xxx,"8/5p2/p7/1p2k2p/1Bn1p3/P5P1/4KP1P/8 w",BUFFERSIZE); //  - - 2 41 am Ke2f1;bad
//{strlcpy(xxx,"8/1K6/4P2p/2Q3p1/3n2P1/3k2P1/1p6/8 w",BUFFERSIZE);   // Qc5xd4 is bad - prevalue/promotionFix 
{strlcpy(xxx,"8/8/5pk1/6p1/7p/3K3P/1r4P1/6R1 w",BUFFERSIZE);   //   bm Kd3e3; - get king near pawns 


     make_array_ply_zero();      
       show_board(); loaded_pos();
            }

// valg ? er ledige     
 


}
}  


void ponder_move() {
     
      
    pb_sw_move_guessed=false;
    pb_sw_move_received=false;
    if (pb_move_ready equal true)
       {pb_on=true;
        pb_time_used=false;
        pb_tv_1_4=0;
        
        
        printf("   ...thinking on ");

        print_kqrbnp(sq[pb_move_fr]);
        print_a1_h8(&pb_move_fr); print_a1_h8(&pb_move_to);

        printf("\n");
        intern*=-1;                     
        computer_and_display();  
        intern*=-1; 
        pb_on=false;
       
        strlcpy(xxx,pb_move_received,BUFFERSIZE);
           
       }
    else {if (save_games equal true) fprintf(pgn," {no perm.brain} ");
          scanf_string();
          
}    
}      



void play_a_game()
{    char fr, to, fri, toi, fri2, toi2, x/*, asp*/; int w_int;
     char to_9_10_11, promote_piece,gem_info=info_out;
     char pb_remember_fr, pb_remember_to;
    int moves;
    double everscore;
    char     command[256*4];
    char        line[256*4];
    char buf[256*4], buf2[30], buf3[30], buf4[30], buf5[30],
         buf6[30], buf7[30], buf8[30], buf9[30], buf10[30];
    char         msg[356];
    char fen[162*4];

   
    gameplay=true; info_out=0; qtrace=0;
    analyze_on = false;
    gi=fopen("gameinfo.trc","w");

    status=normal_game; solution_mark=false;
    if (count_black_8_row()<8)
      {
                              
     
    new_game();
      }
    intern*=-1;
    
     

 a:
    dummy_search=true;
    remove_evt_pseudomoves();
    dummy_search=false;

   

    if (game_over()==true or move_fr[0][0] equal stop)
       {
       move_fr[0][0]=stop; goto end_the_game;
       }

    startmovetime=henttid();                // undvendig?


signal(SIGINT, catch_sigint);
	 
 	 
 	 
 	 if (!xboard) printf("> "); 
 
  for (;;) {
      
      
      
       if (!fgets(line, 256, stdin)) { fflush(stdout); if (gi) { fclose(gi); gi = NULL; } if (save_games && pgn) { fclose(pgn); pgn = NULL; } exit(0); }

       if (line[0] == '\n') continue;

       
       
       sscanf(line, "%s", xxx); 
       
      

          
     
if (!strcmp(xxx,"go")) {
     status = normal_game;
     goto b;
     }                      
     
if (!strcmp(xxx,"quit") || (!analyze_on && !strcmp(xxx,"exit"))) {
   fflush(stdout);
   if (gi) { fclose(gi); gi = NULL; }
   if (save_games && pgn) { fclose(pgn); pgn = NULL; }
   exit(0);
}
if (analyze_on && !strcmp(xxx,"exit")) {
   analyze_on = false;
   continue;
}
if (!analyze_on && 
     !strcmp(xxx,"new")) {
     status=normal_game;  
     move_count = 0;
    
     //******* variant selection must be initialized here before new_game()/setboard ********* - JA
     if (nightrider_variant)     printf("playing nightrider\n"),    nightrider_chess();
     else
     if (chancellor_variant)     printf("playing chancellor\n"),    chancellor_chess();
     else
     if (archbishop_variant)     printf("playing archbishop\n"),    archbishop_chess();
     else
     if (knightwazir_variant)    printf("playing knightwazir\n"),   knightwazir_chess();
     else
     if (knightferz_variant)     printf("playing knightferz\n"),    knightferz_chess();
     else
     if (knightdabbaba_variant)  printf("playing knightdabbaba\n"), knightdabbaba_chess();
     else
     if (knightalfil_variant)    printf("playing knightalfil\n"),   knightalfil_chess();
     else
     if (extinct_variant)        printf("playing extinct\n"),       extinct_chess();
     else
     if (gridchess_variant)      printf("playing gridchess\n"),     grid_chess();
     else
     if (rooksquare_variant)     printf("playing rooksquare\n"),    rooksquare_chess();
     else
     if (pawnfreeze_variant)     printf("playing pawnfreeze\n"),    pawnfreeze_chess();
     else
     if (knightmate_variant)     printf("playing knightmate\n"),    knightmate_chess();
     else
     if (shatranj_variant)       printf("playing shatranj\n"),      shatranj_chess();
     else
     if (fischerandom_variant)   printf("playing fischerandom\n"),  fischerandom_chess();
     else
     if (nocastle_variant)       printf("playing nocastle\n"),      nocastle_chess();
     else
     if (wildcastle_variant)     printf("playing wildcastle\n"),    wildcastle_chess();
     
     //*********************************************************************************
        
// old code 
     //new_game();   
     //intern*=-1;  
     //if (icc) printf("tellics say Thanks for playing me!\n");
     //goto a;

// JA bug-fix
       use_setboard = false;
       new_game();
          intern=black;
           if (icc) printf("tellics say Thanks for playing me!\n");
           goto a;


     } 
     
     
     
// old code      
     //if (analyze_on && !strcmp(xxx,"new")) {                     
     //new_game();   
     //intern*=-1;  
     //goto a;


// JA bug-fix 
           if (analyze_on && !strcmp(xxx,"new")) {
           //new_game();      // JA turns this off 
           //intern*=-1;      // JA turns this off
               intern=black;  // JA turns this on
           goto a;




     }
                      
     
     
       
     
     
if (!strcmp(xxx,"setboard")) {
      int ntok;
      char *toks[9];
      int ti;
      buf[0] = buf2[0] = buf3[0] = buf4[0] = buf5[0] = '\0';
      buf6[0] = buf7[0] = buf8[0] = buf9[0] = buf10[0] = '\0';
      ntok = sscanf(line, "setboard %255s %29s %29s %29s %29s %29s %29s %29s %29s %29s",
                    buf, buf2, buf3, buf4, buf5, buf6, buf7, buf8, buf9, buf10);
      if (ntok >= 1) {
          toks[0]=buf2; toks[1]=buf3; toks[2]=buf4; toks[3]=buf5;
          toks[4]=buf6; toks[5]=buf7; toks[6]=buf8; toks[7]=buf9; toks[8]=buf10;
          for (ti = 0; ti < ntok - 1 && ti < 9; ++ti) {
              strcat(buf, " ");
              strcat(buf, toks[ti]);
          }
          strlcpy(xxx,buf,BUFFERSIZE);
          make_array_ply_zero();
          use_setboard=true;
          strlcpy(fen,xxx,BUFFERSIZE);
          new_game();
          use_setboard=false;
          intern*=-1;
      }
      goto a;
}

if (!strcmp(xxx,"variant")) {
      char varname[64] = "";
      sscanf(line, "variant %63s", varname);
      shatranj_variant = knightmate_variant = nightrider_variant = 0;
      fischerandom_variant = nocastle_variant = wildcastle_variant = 0;
      if (!strcmp(varname, "shatranj")) {
          shatranj_variant = 1;
          shatranj_chess();
      } else if (!strcmp(varname, "knightmate")) {
          knightmate_variant = 1;
          knightmate_chess();
      } else if (!strcmp(varname, "fischerandom")) {
          fischerandom_variant = 1;
          fischerandom_chess();
      } else if (!strcmp(varname, "nocastle")) {
          nocastle_variant = 1;
          nocastle_chess();
      } else if (!strcmp(varname, "wildcastle")) {
          wildcastle_variant = 1;
          wildcastle_chess();
      } else if (!strcmp(varname, "normal")) {
          normal_chess();
      }
      use_setboard = false;
      new_game();
      intern = black;
      goto a;
}

if (!strcmp(xxx, "protover")) {
     printf("feature colors=0 myname=\"Dabbaba %s by Jens Bæk Nielsen\"\n",VERSION);
     printf("feature time=1 pause=0 name=1 reuse=1 draw=1 analyze=1 setboard=1 memory=1\n");
//      printf("feature time=1 pause=0 name=1 reuse=0 ping=0 draw=1 analyze=1 setboard=1\n");
     printf("feature sigint=0 sigterm=0 ics=1\n");
     printf("feature variants=\"normal,knightmate,fairy,shatranj,fischerandom,nocastle,wildcastle\"\n");
     printf("feature done=1\n");
     continue;
     }
           
    

     
if(!strcmp(xxx,"ping")) {
  int ping = 0;
  sscanf(line,"%*s %d",&ping);
  printf("pong %d\n",ping);
  fflush(stdout);
  continue;
}   


if (!strcmp(xxx, "draw")) { // if opponent offers a draw - JA

           my_best_score = best_score[0];
           if (intern == black) my_best_score *=-1;
           
           if (mpc > 200 && my_best_score <= 0) {         
		   printf("offer draw\n");                          
           continue;
	}else{
           printf("draw offer declined! Dabbaba is still optimistic about its chances to win!\n");
           continue;
}}
              
       
if (!strcmp(xxx, "result")) {
     char result[256];
     sscanf(line,"result %s",result);
     continue;
     }   
     
     
 if (!strcmp(xxx, "force")) {
     status = monitor;
     continue;
     }       
           
           
           
if (!strcmp(xxx, "white")) {
     continue;
     }


if (!strcmp(xxx, "black")) {
     continue;
     }


 
if (!strcmp(xxx, "sd")) {
            set_levels_to_zero();
			sscanf(line, "sd %d", &max_depth);
			max_time = 1000000;
			mateinx=(max_depth - 2)/2; 
//			last_iteration = max_depth;  
			continue;
		}    



if (!strcmp(xxx, "st")) {
            double st_val = 0.0;
            set_levels_to_zero();
            if (sscanf(line, "st %lf", &st_val) == 1 && st_val > 0.0) {
                st_cs = st_val * 100.0;
                seconds_per_move = (int)(st_val + 0.5);
                if (seconds_per_move < 1) seconds_per_move = 1;
                secprmove = seconds_per_move;
            }
            happens[9]='9';
            continue;
            };
 
 
 
 
             
 //secprmove     = seconds per move
 //gameinxmin    = minutes per game
 //moves_inxmin  = number of moves
 //min_forxmoves = minutes for x moves
         
         
 if (!strcmp(xxx,"otim")) {
		sscanf(line, "otim %d", &time_left_opp);
		time_left_opp *= 10; // centi to milli
		continue;
	}        
         
       
             
     
if (!strcmp(xxx, "time")) {
     sscanf(line, "time %d", &max_time);
//     max_moves = 40;
//     max_time /=1000; 
//	 set_levels_to_zero();
//     moves_inxmin = max_moves;
//     min_forxmoves = max_time;
	 happens[8]='8';    
     continue;
     }     
           
    
         
if (!strcmp(xxx, "level")) {
     int mps = 0;
     char base_buf[64] = "";
     double inc_val = 0.0;
     set_levels_to_zero();
     if (sscanf(line, "level %d %63s %lf", &mps, base_buf, &inc_val) >= 2) {
         int mins = 0, secs = 0;
         double base_sec = 0.0;
         if (sscanf(base_buf, "%d:%d", &mins, &secs) == 2) {
             base_sec = (double)mins * 60.0 + (double)secs;
         } else {
             base_sec = atof(base_buf) * 60.0;
         }
         max_moves = mps;
         max_time = (int)(base_sec * 100.0 + 0.5);
         inc_time = (int)(inc_val + 0.5);
         fischer_inc_cs = inc_val * 100.0;
         if (max_moves equal 0) {
             if (fischer_inc_cs > 0.0) {
                 Fischerstartmin = (max_time > 0) ? (max_time + 5999) / 6000 : 1;
                 Fischersecmove = (inc_time > 0) ? inc_time : 1;
             } else {
                 gameinxmin = (max_time > 0) ? (max_time + 5999) / 6000 : 1;
             }
         } else {
             moves_inxmin = max_moves;
             min_forxmoves = (max_time > 0) ? (max_time + 5999) / 6000 : 1;
         }
     }
     happens[7]='7';
     continue;
}       
       
  
        
        
        
if (!strcmp(xxx, "computer")) {    
     continue;          
     }
     
     
     
if (!strcmp(xxx, "help")) {
     helpmenu();
     continue;          
     }   
                
           
        
if (!strcmp(xxx, "hard")) {
     ponder_on = false; // switched off till fixed - JA
     continue;          
     }   
           
                  
if (!strcmp(xxx, "easy")) {
     ponder_on = false;
     continue;          
     }    
     
        
     
if (!strcmp(xxx, "analyze")) {
      max_time = 1000000; 
      max_depth = 32; 
      analyze_on = true;
      status=monitor;                
      winboard_analyze(); 
      goto a;
     }  
     
       
     
 if (!strcmp(xxx, "post")) {
     show_pv = true;
     continue;          
     }  
     
if (!strcmp(xxx, "nopost")) {
     show_pv = false;
     continue;          
     }              
     
     
     
if (!strcmp(xxx, "told")) {
			strlcpy(msg, (line+5),BUFFERSIZE);
			printf("tellics kibitz %s\n",msg);
			printf("tellics draw\n");
			continue;
		}
if (!strcmp(xxx, "whispered")) { continue; }
if (!strcmp(xxx, "heardkibitz")) { continue; }
if (!strcmp(xxx, "heardshout")) { continue; }
if (!strcmp(xxx, "heardsshout")) { continue; }
if (!strcmp(xxx, "memory")) {
    int mem_mb = 0;
    if (sscanf(line, "memory %d", &mem_mb) == 1 && mem_mb > 0) {
        resize_hash(mem_mb);
        init_hash();
    }
    continue;
}
if (!strcmp(xxx, "accepted") || !strcmp(xxx, "rejected") || !strcmp(xxx, "random") ||
    !strcmp(xxx, "name") || !strcmp(xxx, "cores") ||
    !strcmp(xxx, "option")) { continue; }

if (!strcmp(xxx, "ics")) { // are we on an internet chess server?
			if(line[4] == '-') {
				icc = false;
			} else {
				icc = true;
			}
			continue;
		}
		

if (!strcmp(xxx,"rating")) {
		int my_rating=0, opp_rating=0;
		sscanf(line, "rating %d %d", &my_rating, &opp_rating);
		continue;
	}
     
     

if (!strcmp(xxx, "?")) { 
          
      //    printf("aborting search...\n");
      //    abort_search=true;
      
          continue;
          }          
                                 
                        
           
if (!strcmp(xxx, "xboard")) {
     printf("feature done=0\n");
     xboard = true;
     continue;          
     }      
              
  

          if  (!ponder_on) {
          intern*=-1; add_movetime(henttid() - startmovetime, true, 0, 0);
          intern*=-1;
          startmovetime=henttid();
          }           
      
//efter_scanstring:


 
    if (strcmp(xxx,"sg") equal 0) strlcpy(xxx,"savegames",BUFFERSIZE);
    if (strcmp(xxx,"savegames") equal 0) {turn_gamesaving_on(); goto a;}


     if (strcmp(xxx,"info") equal 0)
       {if (gameplay_info==true) {gameplay_info=false;
                                  printf("\nInfo is now OFF");}
        else                     {gameplay_info=true;
                                  printf("\nInfo is now ON");}
        goto a;}
   
   
   
    if (strcmp(xxx,"e16") equal 0) {strlcpy(xxx,"everplay",BUFFERSIZE); evermoves_160=16;}
    if (strcmp(xxx,"e2") equal 0) {strlcpy(xxx,"everplay",BUFFERSIZE); evermoves_160=2;}
    if (strcmp(xxx,"e60") equal 0) {strlcpy(xxx,"everplay",BUFFERSIZE); evermoves_160=60;}
    if (strcmp(xxx,"e") equal 0) strlcpy(xxx,"everplay",BUFFERSIZE);
    if (strcmp(xxx,"s") equal 0) strlcpy(xxx,"selfplay",BUFFERSIZE);
    if (strcmp(xxx,"selfplay") equal 0)
      {status=self_play; goto play2;}
    if (strcmp(xxx,"everplay") != 0) goto play3;
    
    
    
    status=everplay; 
    w_ever=0; 
    b_ever=0; 
    fclose(gi);
    
       
    
play2:
    gameplay_info=-1; moves=0;  goto b;
play3:
    if (!strcmp(xxx, "usermove")) {
        if (sscanf(line, "usermove %255s", xxx) != 1) continue;
    }
    if (strlen(xxx) < 4 ||
        tolower((unsigned char)xxx[0]) < 'a' || tolower((unsigned char)xxx[0]) > 'h' ||
        xxx[1] < '1' || xxx[1] > '8' ||
        tolower((unsigned char)xxx[2]) < 'a' || tolower((unsigned char)xxx[2]) > 'h' ||
        xxx[3] < '1' || xxx[3] > '8') {
        if (xboard) printf("Error (unknown command): %s\n", xxx);
        continue;
    }
    fri=xxx[0]; fri=tolower(fri); fri2=xxx[1];
    fr = (10 + (fri2 - '1' + 1) * 10) + (fri - 'a' + 1);
    toi=xxx[2]; toi=tolower(toi); toi2=xxx[3];
    to = (10 + (toi2 - '1' + 1) * 10) + (toi - 'a' + 1);
//promotion:
    if ((sq[fr]==w_p or sq[fr]==b_p) and (to>=a8 or to<=h1))
      {
      char pc = (strlen(xxx) >= 5) ? tolower((unsigned char)xxx[4]) : 'q';
      if (chess_variant == shatranj) {
          w_int = w_q;
      } else {
          if (pc == 'r') w_int = w_r;
          else if (pc == 'b') w_int = w_b;
          else if (pc == 'n') w_int = w_n;
          else w_int = w_q;
      }
      goto prom;  
             
    
prom:
       for (x=prom_q_9; x<=prom_n_11; ++x)
          {unpack_promotion(&x, &to_9_10_11, &promote_piece);
           if (w_int==promote_piece and to==fr + wh_bl * to_9_10_11)
             to=x;
          }

      };
      
//    iteration=0; // fjernes engang.....
    x=0;
loop_x:
    if (move_fr[0][x] equal stop)
      { printf("\n\n"); goto a;}
    if ((move_fr[0][x] != fr) or (move_to[0][x] != to))
      {++x; goto loop_x;}

    fprintf(gi,"\n Opponent move: %s\n", xxx);
     
    if (save_games equal true)
       {fprintf(pgn," %s ", xxx);
        if ((mpc+1) % 10 equal 0) fprintf(pgn,"\n");}

    last_ply=77;                        // fjernes engang.....
    if (pb_sw_move_guessed equal true)
       {best_move_fr[0]=pb_move_fr; best_move_to[0]=pb_move_to;
		printf(" mline3");
        mainline(false, 0);
        if (pb_move_ready equal false)


           pb_sw_move_guessed=false;
           
        else {pb_remember_fr=pb_move_fr; pb_remember_to=pb_move_to;

             }
       }


    make_move(&fr, &to, true);

      

    make_real_move();
    intern*=-1;
     
    if (status equal monitor) goto a;
b:
    if (game_over() equal true)
       {printf("\n"); move_fr[0][0]=stop; goto end_the_game;}

    intern*=-1;
    if (pb_sw_move_guessed equal false)
       {
        if (magic equal 22) init_hash(); // don't make init hash here!
        computer_and_display();
       
        }
      
    else {best_move_fr[0]=pb_remember_fr; best_move_to[0]=pb_remember_to;
          
          make_display();
          
         }

    add_movetime(henttid() - startmovetime, false,
                 pb_opponents_time, pb_oppo_nodes); // giver midnatsfejl...


    if (status!=self_play && !xboard) show_seconds_used();

    if (move_fr [0][0] equal stop) goto end_the_game;


               last_ply=1;             // fjernes engang.......
	if (!xboard) printf(" mline4");
    mainline(false, 0);

    make_move(&best_move_fr[0], &best_move_to[0], true); ++moves;

  
    if (status equal self_play and moves % 8 equal 0) printf("\n");

    make_real_move();
    
    
    if (status equal self_play or status equal everplay)
      {
      if (moves < evermoves_160 and
                 (keyboard_stop equal false or magic>999) ) {
                 startmovetime=henttid(); 
          goto b;
      }
      
           else goto end_the_game;
      }
      
       goto a;
  

end_the_game:
    if (move_fr [0][0] equal stop and status != everplay)
      {
       if (!result_sent) {
           if (king_in_check[0]) {
               if (wh_bl == white) printf("\n0-1 {Black mates}\n");
               else                printf("\n1-0 {White mates}\n");
           } else if (chess_variant == shatranj) {
               if (wh_bl == white) printf("\n0-1 {Black wins by stalemate}\n");
               else                printf("\n1-0 {White wins by stalemate}\n");
           } else {
               printf("\n1/2-1/2 {Stalemate}\n");
           }
           fflush(stdout);
           result_sent = 1;
       }
       use_setboard = false;
       new_game();
       moves=0; intern=-1;
       pb_move_ready=false;
       if (!xboard) printf("\n Oh, the game is over...   \n");
       goto a;
       }
    
    if (status equal self_play) end_selfplay_game();
    if (status equal everplay and keyboard_stop equal false)
       {everscore=abs((double)best_score[0]);
        if (everscore>300) everscore=300;
        everscore=(everscore+((300-everscore)/2))/300;
        if (best_score[0]>0) {
        w_ever+=everscore; b_ever+=(1-everscore);
        }
        else{
        b_ever+=everscore; w_ever+=(1-everscore);
        }    
        new_game(); moves=0; intern=-1; goto b;
       }
    info_out=gem_info; fclose(gi);
    intern*=-1; gameplay=false; 
  }
}

     
  

void main_menu()
  {
          
       static int value;
           
       printf("\n");
       printf("\nWelcome to D A B B A B A  1995-1998 and 2008-2009 and 2011-2012.\n");
       printf("         by: Jens Bæk Nielsen\n");       
       printf("         version %s\n",VERSION);
       printf("\nD A B B A B A plays chess & variants of chess\n");
       printf("Winboard support by Jim Ablett [%s]\n",BUILDDATE);
       printf("\n");
       printf("type help for menu or\n");
       printf("type exit or quit to terminate\n");     
      
      
      
     
       // set piece values from Dabbaba.ini //  
      
        for (value = 0; value <= 2000; value++) {
            
        if (queen_value  == value) men_value[6] = nc_men_value[6]  = value;  
        if (rook_value   == value) men_value[5] = nc_men_value[5]  = value;  
        if (bishop_value == value) men_value[4] = nc_men_value[4]  = value;   
        if (knight_value == value) men_value[3] = nc_men_value[3]  = value;  
        if (pawn_value   == value) men_value[2] = nc_men_value[2]  = value;  
       
       }
      
      
      
       
       play_a_game();

      }


     

int CDECL
   main()
   {

 char sc, sc2, wsc, dir;
int x, y;
uint64_t il1, il2, il3, il4, il5, il6, maxil, w15;
nullmove[0]=99;    


setbuf(stdout, NULL);
setbuf(stdin, NULL);
setvbuf(stdout, NULL, _IONBF, 0);
setvbuf(stdin, NULL, _IONBF, 0);     

signal(SIGINT, catch_sigint);

ReadINIFile(INI_FILENAME);

//wrand=16;    deleted jn2008

if (experiment_quiet)
   quiet_depth= quiet_depth_ply;





do_alloc:
/*      hash_totbytes=(hash_maxindex)*sizeof(hash);
    //  hash_totbytes=32768*1000*3;
    hash_totbytes=32768;
    
//    farp = (char far *) malloc((unsigned) hash_totbytes);    does not work anymore - don't know why........
	    farp =  malloc((unsigned) hash_totbytes);
    
//    printf("allocated %lu bytes for hashtables\n", hash_totbytes);
  

//hash_maxindex=256*1000*3;  
hash_maxindex=256;     
hash_maxindex-=1;
*/

//   new big hash
//do_alloc:
    
//    hash_totbytes=32768;
    resize_hash(0);
    if (swhash>0) printf("allocated %lu bytes for hashtables\n", hash_totbytes);
// end of new big hash
   printf("\n hash_maxindex=%12lu ", hash_maxindex); 


#define TTTT
#define TT

//    plydyb=8;
    
    maxil=0; w15=0; 
    for (x=0; x<=h8; ++x) {
        for (y=0; y<=12; ++y) {
        w15+=15; il1=my_random()+w15; il2=my_random()+w15; il3=my_random()+w15; il4=my_random()+w15;
        il5=my_random()+w15; il6=my_random()+w15;
//		printf("\n il1=%12d ", il1);
        if (il1>maxil)	{maxil=il1; 
//				         printf("\n maxil=%12d ", maxil);
			            }  
//        randi_id [x][y]=il1*256*256+il2;
//        randi_idx[x][y]=il3*256*256+il4; 
        randi_id [x][y]=(unsigned long int)(il1 & 0x7fffffffUL)+(unsigned long int)(il2 & 0x7fffffffUL);
        randi_idx[x][y]=(unsigned long int)(il3 & 0x7fffffffUL)+(unsigned long int)(il4 & 0x7fffffffUL);
        randi_idx2[x][y]=(unsigned long int)(il5 & 0x7fffffffUL)+(unsigned long int)(il6 & 0x7fffffffUL);
//        printf("\n randi-id=%22d ", randi_id [x][y]=il1+il2);            
//        randi_id [x][y]=random()*256*256+random();
//        randi_idx[x][y]=random()*256*256+random();
        }
       }
	printf("\n maxil=%12u ", maxil);   // 2146319451

        //for (il1=maxil, il2=maxil-2222, il3=0; il1>il2; il1+=1000, il2+=1000) {if (il1>il3) il3=il1; }
	//printf("\n max unsigned int long=%22d  %22d %22d", il2, il1, il3);   // prints negative numbers--- 
    //if (il3>0) printf("\n il3 is positive   %22d", il3/1000000);   //  prints 4294

/*  the original 1998 code:
    for (x=0; x<=h8; ++x)
       {for (y=0; y<=11; ++y)
          {randi_id [x][y]=random(42949)*100000+random(65535);
           randi_idx[x][y]=random(42949)*100000+random(65535);}
       }
*/


   randomize();
//   dumdouble=henttid(); rnd_seed=(int)timeused % 99999;   // this does not work. 
//   dumdouble=henttid() is the number of centiseconds since the program started; not the time of day.


if (swhash>0) { 
for (qqq=0; qqq<99; qqq+=1)     // for (qqq=0; qqq<hash_maxindex; qqq+=23)
{   hash.hash_id=qqq+1; hash.hash_idx=qqq; hash.hash_idx2=qqq+2;
    hash.hash_fr=qqq % 13; hash.hash_to=qqq % 17;
    hash.hash_depth=qqq % 12; hash.hash_score=qqq % 22222;
    hash.hash_score_final=qqq % 2;
    hash.hash_mpc=qqq % 53; hash.hash_ply=qqq % 61;
    write_hash(qqq);
}
for (qqq=hash_maxindex-100; qqq<hash_maxindex; qqq+=1)    
{   hash.hash_id=qqq+1; hash.hash_idx=qqq; hash.hash_idx2=qqq+2;
    hash.hash_fr=qqq % 13; hash.hash_to=qqq % 17;
    hash.hash_depth=qqq % 12; hash.hash_score=qqq % 22222;
    hash.hash_score_final=qqq % 2;
    hash.hash_mpc=qqq % 53; hash.hash_ply=qqq % 61;
    write_hash(qqq);
}
for (qqq=1; qqq<99; qqq+=1)
//for (qqq=99; qqq>0; qqq-=1)     gives one error......
{   read_hash(qqq);
    if (hash.hash_id!=qqq+1 or hash.hash_idx!=qqq or hash.hash_idx2!=qqq+2 or
        hash.hash_fr!=qqq % 13 or hash.hash_to!=qqq % 17 or
        hash.hash_depth!=qqq % 12 or hash.hash_score!=qqq % 22222 or
        hash.hash_score_final!=qqq % 2 or
        hash.hash_mpc!=qqq % 53 or hash.hash_ply!=qqq % 61)
        {printf("Error hash1 "); press_any_key_to_continue();}
}
for (qqq=hash_maxindex-100; qqq<hash_maxindex; qqq+=1)
{   read_hash(qqq);
    if (hash.hash_id!=qqq+1 or hash.hash_idx!=qqq or hash.hash_idx2!=qqq+2 or
        hash.hash_fr!=qqq % 13 or hash.hash_to!=qqq % 17 or
        hash.hash_depth!=qqq % 12 or hash.hash_score!=qqq % 22222 or
        hash.hash_score_final!=qqq % 2 or
        hash.hash_mpc!=qqq % 53 or hash.hash_ply!=qqq % 61)
        {printf("Error hash2 "); press_any_key_to_continue();}
}
printf("\n End of check-hashtables\n"); 
             }

    init_hash(); 


  
   intern=white;
   
   normal_chess();
   
   two_kings=2*men_value[w_k];

   status=normal_game;

   if (save_games) turn_gamesaving_on();

   new_game(); 



for (sc=0; sc<=h8; sc+=1)
    {for (sc2=0; sc2<=h8; sc2+=1)
	       {tab_dir[sc][sc2]=0;}
    }

//	goto aaa;

for (sc=a1; sc<=h8; sc+=1)
    {
        if (sq[sc] != sq_illegal) {
            const int knoff[8] = {8, 19, 21, 12, -8, -19, -21, -12};
            int ki;
            for (ki = 0; ki < 8; ++ki) {
                int t = (int)sc + knoff[ki];
                if (t >= a1 && t <= h8 && sq[t] != sq_illegal) tab_dir[sc][t] = 21;
            }
        }
		for (sc2=a1; sc2<=h8; sc2+=1)
	   {

   if (sq[sc]==sq_illegal or sq[sc2]==sq_illegal) goto c_dir_90;

   dir=0;  // one-step or more-steps in element zero  

c_dir_10:          
   ++dir; 
   if (queen[dir]==stop) goto c_dir_90;  
   wsc=sc;

c_dir_20:                    
   wsc+=queen[dir];
   if (sq[wsc]==sq_illegal) goto c_dir_10;
 
   tab_dir[sc][wsc]=queen[dir]; 
   goto c_dir_20; 
	
c_dir_90:  
   ;
       }
    }

aaa:
    {
    filztrace=false; 
    main_menu();
    }

   if (save_games equal true) {new_game(); // to get happens out
                               fclose(pgn);
                              }
  
  if (compa) free(compa);
//shit:
   return true;
  }



