/* The fighters' shots and effects, each set by its character's modules, and the shared sparks,
   dust and screen effects they use. */
#ifndef EFFECT_H
#define EFFECT_H

#include "pl_work.h"

/* the fighters' shots and effects */
extern PLAYER_WORK *pshl00_set( PLAYER_WORK *w, Uint8 type ) ;	/* Ryu's Hadouken: 0, 1 Shakunetsu, 2 to 4 Shinkuu */
extern void pshl00_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern void shl00_ef_init( PLAYER_WORK *w ) ;	/* Ryu's effects set up (nothing calls it) */
extern void efct01_set( PLAYER_WORK *w ) ;	/* Ken's effects set up */
extern void pls01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Shoryuken's flame */
extern PLAYER_WORK *pshl01_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Hadouken */
extern void pshl01_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about it */
extern PLAYER_WORK *efct02_set( PLAYER_WORK *w ) ;	/* Chun-Li's effects set up, the work */
extern PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Chun-Li's: 0 the thing of one of her entrances; its work */
extern PLAYER_WORK *pshl02_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* her Kikouken: 0, 1 Kikoushou */
extern void pshl02_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about her Kikouken */
extern void pshl02_set2( PLAYER_WORK *w, int type ) ;	/* an effect of her supers: 0 and 1 */
extern void pshl02_set3( PLAYER_WORK *w, int type ) ;	/* an effect of her last super */
extern PLAYER_WORK *efct03_set( PLAYER_WORK *w ) ;	/* Guile's effects set up, the work */
extern PLAYER_WORK *pshl03_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Sonic Boom: its type his strength, 15 his entrance's */
extern void pshl03_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about it */
extern PLAYER_WORK *efct04_set( PLAYER_WORK *w ) ;	/* Zangief's effects set up, the work */
extern PLAYER_WORK *pshl05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Yoga Fire, 1 the Flame, 2 the Blast */
extern PLAYER_WORK *pls05_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Dhalsim's: 0 the picture of his entrance; its work */
extern PLAYER_WORK *efct06_set( PLAYER_WORK *w ) ;	/* E. Honda's effects set up, the work */
extern PLAYER_WORK *pls06_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of E. Honda's: 0 the picture of his stamp; its work */
extern PLAYER_WORK *pshl06_set( PLAYER_WORK *w ) ;	/* the Oni-Musou's effect */
extern PLAYER_WORK *efct07_set( PLAYER_WORK *w ) ;	/* Blanka's effects set up, the work */
extern void pls07_set( PLAYER_WORK *w, Uint8 type ) ;	/* the Ground Shave's sparks, by its step */
extern PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind ) ;	/* a piece of Vega's (nothing sets one) */
extern PLAYER_WORK *efct08_nail_set( PLAYER_WORK *w ) ;	/* Vega's claw set up, the work */
extern PLAYER_WORK *efct09_set( PLAYER_WORK *w ) ;	/* Sagat's */
extern PLAYER_WORK *pshl09_set( PLAYER_WORK *w, Uint8 type ) ;	/* his Tiger Shot: 0, 1 the Ground Tiger Shot, 2 to 7 the Tiger Cannon's */
extern void pshl09_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about it */
extern PLAYER_WORK *efct08_mask_set( PLAYER_WORK *w ) ;	/* his mask, which a hit can knock off, the work */
extern PLAYER_WORK *efct08_set( PLAYER_WORK *w ) ;	/* the effect of his second win pose, the work */
extern void efct08_nail_int( PLAYER_WORK *ew ) ;	/* his claw's first step: his data, place and colours taken */
extern void nail_char_set( PLAYER_WORK *ew, PLAYER_WORK *w ) ;	/* the claw's picture, by his frame */
extern PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Vega's: 0 the thing he tosses, 1 the thing that drops as he comes in; its work */
extern PLAYER_WORK *efct0a_set( PLAYER_WORK *w ) ;	/* M. Bison's effects set up */
extern PLAYER_WORK *pls0a_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* an effect of M. Bison's: 0 his glow, 1 the cape of his entrance, 2 his warp's shadows (type0 1 the other way); its work */
extern PLAYER_WORK *pshl0a_set( PLAYER_WORK *w ) ;	/* his Psycho Shot, by the button's strength */
extern void efct0f_set( PLAYER_WORK *w ) ;	/* Evil Ryu's effects set up */
extern void efct22_set( PLAYER_WORK *w ) ;	/* Joe Higashi's effects set up */
extern void pshl22_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of his tornados, by its type */
extern PLAYER_WORK *efct0b_set( PLAYER_WORK *w ) ;	/* Sakura's effects set up */
extern PLAYER_WORK *efct0b_set2( PLAYER_WORK *w ) ;	/* the effect of her third win pose */
extern PLAYER_WORK *pshl0b_set( PLAYER_WORK *w, Uint8 type ) ;	/* her Hadouken: 0 held, 1 to 3 the Shinkuu's, 4 the plain one */
extern void pshl0b_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about it */
extern void pshl0b_part4_set( PLAYER_WORK *ew, int type ) ;	/* and about the one at her hands */
extern PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, VER( Uint8, Sint16 ) type ) ;	/* Cammy's entrance effect */
extern PLAYER_WORK *efct0d_set( PLAYER_WORK *w ) ;	/* Akuma's effects set up */
extern void pls0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Akuma's: 0 the mark on his frames, 1 and 2 the pictures that fade out and in beside him, 3 one that follows his frames, 4 the mark at the screen's middle; 5 on the Dreamcast, a solid one beside him */
extern PLAYER_WORK *pshl0d_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Gou Hadouken, 1 the Zankuu, 2 to 4 the Shakunetsu, 5 to 7 the Messatsu Gou Hadou, 8 to 10 the Tenma Gou Zankuu */
extern void pshl0d_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern PLAYER_WORK *pshl0f_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Hadouken, 1 the Shakunetsu, 2 to 4 the Shinkuu Hadouken */
extern void pshl0f_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern PLAYER_WORK *efct10_set( PLAYER_WORK *w ) ;	/* Kyo's effects set up */
extern void pls10_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Kyo's, his flames */
extern void exp10_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* his flames, at a place by him */
extern PLAYER_WORK *pshl10_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Orochinagi's flame, 1 the flame he throws */
extern void pshl10_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern void pshl_light_set( PLAYER_WORK *w ) ;	/* the light about the shot w, coloured by the stage, that fades where it ends */
extern void pshl_light_set2( PLAYER_WORK *w, Uint8 id ) ;	/* the same, its pictures by id (unused) */
extern void efct11_set( PLAYER_WORK *w ) ;	/* Iori's effects set up */
extern void pls11_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Iori's */
extern PLAYER_WORK *pshl11_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Yami Barai, 1 the Saika's flame */
extern PLAYER_WORK *pshl11_02_set( PLAYER_WORK *sw, Uint8 type ) ;	/* a pillar of the Saika's, from sw */
extern void pshl11_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern void pshl1f_part_set( PLAYER_WORK *ew, int type ) ;	/* the same for Orochi Iori's */
extern void exp11_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* a fire of Iori's at a place by him */
extern void yasakazuki_set( PLAYER_WORK *sw ) ;	/* the Saika's run of pillars, from his shot sw */
extern PLAYER_WORK *efct12_set( PLAYER_WORK *w ) ;	/* Terry's effects set up */
extern void pls12_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of Terry's */
extern PLAYER_WORK *pshl12_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 to 2 the Power Geyser's blasts, 3 to 5 and 6 to 7 other blasts, 8 and 9 the Power Wave */
extern void pshl12_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern void pshl12_03_ef_set( PLAYER_WORK *mw ) ;	/* what trails his blast of kind 3 mw */
extern PLAYER_WORK *efct13_set( PLAYER_WORK *w ) ;	/* Ryo's effects set up */
extern void efct13_dash_set( PLAYER_WORK *w ) ;	/* Ryo's effect of the Ryuuko Ranbu's dash */
extern PLAYER_WORK *pshl13_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 and 1 the Ko-Ou Ken, 4 and 5 it in the air, 8 to 10 the Haoh Shoukou Ken */
extern void pshl13_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern void pshl13_part2_set( PLAYER_WORK *ew, int type ) ;	/* the second kind, from his hands (types 2, 3, 6 and 7) */
extern PLAYER_WORK *efct14_set( PLAYER_WORK *w ) ;	/* Mai's effects set up */
extern void shl20_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* her flames through the Hishou Ryuu En Jin, set by nothing */
extern PLAYER_WORK *pshl14_00_set( PLAYER_WORK *w, Uint8 type ) ;	/* her shots: 0 to 3 the Ka Chou Sen, 4 and 5 the Ryuu En Bu's flame, 6 to 9 and 13 to 15 the Kagerou no Mai's, 10 to 12 a flame that stays with her */
extern PLAYER_WORK *pl0e_bat_set( PLAYER_WORK *w, Uint8 no ) ;	/* Morrigan's bats: 0 to 3 in the fight, 4 to 7 in her entrance and win poses; the work */
extern PLAYER_WORK *darkness_eff_set( PLAYER_WORK *w, Uint8 type ) ;	/* the bats as she leaves the Darkness Illusion */
extern PLAYER_WORK *pl0e_eff_set( PLAYER_WORK *w, VER( Uint8, Sint16 ) no, VER( Uint8, Sint16 ) type ) ;	/* her other effects: 0 to 3 following her dash, 4 the bits off her, 5 a picture stepped by her buttons, 6 the Vector Drain's, 7 one at a place by its type, 8 one held to her opponent; the work */
extern PLAYER_WORK *pshl0e_00_set( PLAYER_WORK *w ) ;	/* her Soul Fist */
extern void pshl0e_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about her Soul Fist, by its type */
extern PLAYER_WORK *pshl0e_01_set( PLAYER_WORK *w ) ;	/* the Soul Fist in the air */
extern void darkness_set( PLAYER_WORK *w ) ;	/* the Darkness Illusion's screen, once it catches */
extern void pl16_atemi_set( PLAYER_WORK *w ) ;	/* Geese's counter: an attack caught, the throw starts */
extern void pls16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* an effect of Geese's */
extern PLAYER_WORK *pshl16_set( PLAYER_WORK *w, Uint8 type, Uint8 no ) ;	/* his shots: 0 the Shippuken, 1 and 2 the Reppuken, 3 the Raging Storm's and the three shots */
extern void pshl16_part_set( PLAYER_WORK *ew ) ;	/* the two parts drawn about the Reppuken and its gust */
extern void pshl19_part_set( PLAYER_WORK *ew, EF_KIND type ) ;	/* the two parts drawn about a shot of Rugal's (type unused) */
extern void efct16_end_set( PLAYER_WORK *w, int type ) ;	/* the dust and sparks as a super ends, for each of its pieces */
extern void efct16_rush_set( PLAYER_WORK *w, int type ) ;	/* the dust of his rush, for each of its pieces */
extern void pl17_sado_set( PLAYER_WORK *w ) ;	/* Yamazaki's counter: an attack caught, the blow back starts */
extern void pl17_kaesi_set( PLAYER_WORK *w ) ;	/* a shot met by his Baigaeshi, and lost */
extern void efct17_set( PLAYER_WORK *w ) ;	/* Ryuji Yamazaki's effects set up */
#ifdef CVS1
extern void pls17_set() ;	/* ( PLAYER_WORK *w, Uint8 no ): its callers pass an int */
#else
extern void pls17_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Yamazaki's */
#endif
extern PLAYER_WORK *pshl17_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* the shot the Baigaeshi sends back, by its strength */
extern PLAYER_WORK *efct18_set( PLAYER_WORK *w ) ;	/* Raiden's effects set up */
extern void shl24_ef_set( PLAYER_WORK *w, Uint8 type ) ;	/* a flash of his, set by nothing */
extern PLAYER_WORK *pshl18_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his mist: 0 the Dokugiri's, 2 the super combo's */
extern PLAYER_WORK *efct19_set( PLAYER_WORK *w ) ;	/* Rugal's effects set up */
extern void pls19_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Rugal's: 0 to 3 his entrances', 4 to 6 his special move 8's */
#ifdef CVS1
extern PLAYER_WORK *pshl19_set() ;	/* ( PLAYER_WORK *w, Uint8 type ): its callers pass an int */
#else
extern PLAYER_WORK *pshl19_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
#endif
extern PLAYER_WORK *efct1a_set( PLAYER_WORK *w ) ;	/* Vice's effects set up */
extern void pls1a_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Vice's: 0 to 3 and 5 to 8 her grabs' and slams', 43 on a picture of her frames' */
extern void efct1b_set( PLAYER_WORK *w ) ;	/* Benimaru's effects set up */
extern void shl27_third_ef_init( PLAYER_WORK *w ) ;	/* the third loose part of shl27_init alone, set up */
extern void pls1b_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of Benimaru's */
extern PLAYER_WORK *pshl1b_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots, by the move */
extern void pef1b_set( PLAYER_WORK *w, int type ) ;	/* one of his effects, by the move */
extern void pef1b_pair_set( PLAYER_WORK *w, int type ) ;	/* the two parts of an effect of his set up */
#ifdef CVS1
#define efct1c_set	efct1b_set
#else
extern void efct1c_set( PLAYER_WORK *w ) ;	/* Yuri's effects set up */
#endif
extern PLAYER_WORK *pshl1c_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* her shots, by type */
extern void pef1c_set( PLAYER_WORK *w, int type ) ;	/* one of her effects, by type */
extern void pef1c_sp1_set( PLAYER_WORK *w, int type ) ;	/* special move 1's pair about her shot */
extern void pef1c_blast_set( PLAYER_WORK *w, int type ) ;	/* special move 2's blast's trail */
#ifdef CVS1
#define efct1d_set	efct1b_set
#else
extern void efct1d_set( PLAYER_WORK *w ) ;	/* King's effects set up */
#endif
extern void pls1d_set( PLAYER_WORK *w, Uint8 no ) ;	/* an effect of hers */
extern PLAYER_WORK *pshl1d_set( PLAYER_WORK *w, Uint8 type ) ;	/* her kicked shots, by type */
extern void pef1d_set( PLAYER_WORK *w, int type ) ;	/* one of her effects, by type */
extern void efct1e_set( PLAYER_WORK *w ) ;	/* Nakoruru's effects set up */
extern PLAYER_WORK *pls1e_set( PLAYER_WORK *w, Uint8 no, Uint8 kind ) ;	/* an effect of hers, its work */
extern void ef1e_set( PLAYER_WORK *w, int type ) ;	/* two effects of hers, by the type */
extern void pet1e_set( PLAYER_WORK *w ) ;	/* Mamahaha, her hawk, set up to follow her */
extern void pet1e_int( PLAYER_WORK *ew, PLAYER_WORK *w ) ;	/* her first step */
extern PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no ) ;	/* a shot of Mamahaha's, its work */
extern void efct1f_set( PLAYER_WORK *w ) ;	/* Orochi Iori's effects set up */
extern void ef1f_set( PLAYER_WORK *w ) ;	/* a work that sets two of his effects at the frames that mark them */
extern void pls1f_set( PLAYER_WORK *w, Uint8 type ) ;	/* an effect of his */
extern PLAYER_WORK *pshl1f_set( PLAYER_WORK *w, Uint8 type ) ;	/* his shots: 0 the Yami Barai */
extern void shl31_fire_set( PLAYER_WORK *w, Uint8 type, Sint16 x, Sint16 y ) ;	/* a fire of his at a place by him */
extern PLAYER_WORK *pl20_eff_set( PLAYER_WORK *w, VER( Sint8, Sint16 ) type, VER( Sint8, Sint16 ) no ) ;	/* an effect of Balrog's */
extern PLAYER_WORK *pshl20_00_set( PLAYER_WORK *w, Uint8 no ) ;	/* his shots: 0 the Gigaton Blow's */
extern PLAYER_WORK *pshl21_set( PLAYER_WORK *w, EF_KIND type ) ;	/* his shots: 0 the Gadouken, 1 the Shinkuu Gadouken */
extern void pshl21_part_set( PLAYER_WORK *ew, int type ) ;	/* the parts drawn about one of them, by its type */
extern PLAYER_WORK *pshl04_set( PLAYER_WORK *w, Uint8 type, Uint8 type0 ) ;	/* the Banishing Flat's effect */
extern void cam_shake_set( Uint8 type ) ;	/* the screen shaken */
extern void cam_shake_set2( Uint8 type ) ;	/* the same, a second copy: his throws use it */
extern void gouki_mp_on( void ) ;	/* both fighters hidden, the screen dark */
extern void gouki_mp_off( PLAYER_WORK *em ) ;	/* both shown again */
extern void ef_gr_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* a heavy landing's dust, with a shake */
extern void ef_sp_gr_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* the dust as someone is slammed down */
extern void ef_sp_wall_hit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* the dust as someone hits the screen's side, with a shake */
extern void ef_gr_spark_set( PLAYER_WORK *w, int x, int y ) ;	/* stage 13's sparks in place of the dust */
extern void ef_bomb_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* a blow's spark at x ahead of the fighter and y up (ef_bomb.c) */
extern void ef_phit_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* a small hit's sparks at x and y from the fighter */
extern void ef_phit_scale_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y, float scale ) ;	/* the same, the sparks scaled */
extern void ef_hit_set( PLAYER_WORK *w ) ;	/* the sparks where the attack hit, by its kind, and the pieces */
extern void hit_efct_set( PLAYER_WORK *w ) ;	/* the pieces that fly off a hit, by its attacker's level */
extern void ef_hit_super_set( PLAYER_WORK *w ) ;	/* the two streaks at a slant across a super combo's hit (ef_hit_sup.c) */
extern void ef_hit_blade_set( PLAYER_WORK *w ) ;	/* the slash across a blade's hit (ef_hit_blade.c) */
extern void ef_guard_set( PLAYER_WORK *w ) ;	/* a guarded hit's sparks at its place (hit_mark_x0 to hit_mark_y1) */
extern void ef_guard2_set( PLAYER_WORK *w ) ;	/* what a special or a super adds to them */
extern void ef_hit_spark2_set( PLAYER_WORK *w, int x, int y ) ;	/* what ef_hit_spark_set adds */
extern void ef_gcrush_set( PLAYER_WORK *w ) ;	/* the other guard's burst at the hit's place, with sound 68 */

#endif
extern void ef_burn_set( PLAYER_WORK *w, int no ) ;	/* three dust effects at a move's start (the Burn Knuckle's) */
extern void ef_hit_spark_set( PLAYER_WORK *w, EF_OFS x, EF_OFS y ) ;	/* sparks at x and y from the fighter, for the attack in hit_adrs_buff */
extern void ef_throw_land_set( PLAYER_WORK *w, int time ) ;	/* a thrown fighter's landing: its dust, following it for time steps */
extern void pef19_pair_set( PLAYER_WORK *w, int type ) ;	/* the two parts of an effect of his set up */
