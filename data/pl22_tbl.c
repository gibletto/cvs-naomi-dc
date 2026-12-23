/* Joe Higashi (fighter 34): the animations, PL22_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl22_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl22_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl22.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl22_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl22_shot_NN, pl22_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl22_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl22_hit.c)
     atck      its attack, the row of hit_data, 0 for none
     act       its row of frame_act_tbl
     jphos     the height of its feet over its place
     own       a number for the fighter's own code
     guard     how it guards, -1 for no body
     fm, unk_0f  what the program does not use
     catch     where a throw holds the one it throws (CATCH_POS)
     ef_pos    its places for the effects round it (ef_pos_tbl)
     back, front  the fighter's parts drawn behind and in front of it */
#include "work.h"
#include "char_tbl.h"

extern const Sint32 pl22_nml_27[], pl22_nml_00[], pl22_nml_01[], pl22_nml_04[], pl22_nml_05[], pl22_nml_06[],
	pl22_nml_06_loop[], pl22_nml_07[], pl22_nml_08[], pl22_nml_09[], pl22_nml_09_loop[], pl22_nml_10[],
	pl22_nml_11[], pl22_nml_12[], pl22_nml_12_loop[], pl22_nml_13[], pl22_nml_14[], pl22_nml_15[],
	pl22_nml_15_loop[], pl22_nml_02[], pl22_nml_03[], pl22_nml_16[], pl22_nml_16_loop[], pl22_nml_17[],
	pl22_nml_17_loop[], pl22_nml_18[], pl22_nml_51[], pl22_nml_19[], pl22_nml_19_loop[], pl22_nml_20[],
	pl22_nml_20_loop[], pl22_nml_37[], pl22_nml_21[], pl22_nml_22[], pl22_nml_23[], pl22_nml_23_loop[],
	pl22_nml_24[], pl22_nml_25[], pl22_nml_26[], pl22_nml_26_loop[], pl22_nml_30[], pl22_nml_30_loop[],
	pl22_nml_31[], pl22_nml_31_loop[], pl22_nml_32[], pl22_nml_34[], pl22_nml_54[], pl22_nml_55[],
	pl22_nml_56[], pl22_nml_33[], pl22_nml_35[], pl22_nml_36[], pl22_nml_39[], pl22_nml_39_loop[],
	pl22_nml_40[], pl22_nml_44[], pl22_nml_45[], pl22_nml_45_loop[], pl22_nml_42[], pl22_dm_00[], pl22_dm_01[],
	pl22_dm_01_loop[], pl22_dm_02[], pl22_dm_02_loop[], pl22_dm_03[], pl22_dm_03_loop[], pl22_dm_04[],
	pl22_dm_04_loop[], pl22_dm_05[], pl22_dm_05_loop[], pl22_dm_06[], pl22_dm_06_loop[], pl22_dm_07[],
	pl22_dm_07_loop[], pl22_dm_08[], pl22_dm_08_loop[], pl22_dm_09[], pl22_dm_09_loop[], pl22_dm_34[],
	pl22_dm_19[], pl22_dm_19_loop[], pl22_dm_20[], pl22_dm_20_loop[], pl22_dm_21[], pl22_dm_22[], pl22_dm_27[],
	pl22_dm_32[], pl22_dm_32_loop[], pl22_dm_33[], pl22_dm_33_loop[], pl22_nml_52[], pl22_dm_44[],
	pl22_dm_23[], pl22_dm_46[], pl22_dm_36[], pl22_dm_37[], pl22_dm_39[], pl22_dm_41[], pl22_dm_42[],
	pl22_dm_24[], pl22_dm_24_loop[], pl22_dm_26[], pl22_dm_25[], pl22_dm_25_loop[], pl22_dm_47[],
	pl22_dm_47_loop[], pl22_dm_48[], pl22_dm_48_loop[], pl22_own_00[], pl22_own_01[], pl22_own_01_loop[],
	pl22_own_14[], pl22_own_02[], pl22_own_03[], pl22_own_08[], pl22_own_04[], pl22_own_05[], pl22_own_06[],
	pl22_own_07[], pl22_own_12[], pl22_own_11[], pl22_atck_00[], pl22_atck_01[], pl22_atck_02[],
	pl22_atck_03[], pl22_atck_04[], pl22_atck_05[], pl22_atck_06[], pl22_atck_07[], pl22_atck_20[],
	pl22_atck_08[], pl22_atck_09[], pl22_atck_10[], pl22_atck_11[], pl22_atck_12[], pl22_atck_13[],
	pl22_atck_14[], pl22_atck_15[], pl22_ef_00[], pl22_ef_01[], pl22_ef_02[], pl22_ef_03[], pl22_ef_04[],
	pl22_shot_00[], pl22_shot_00_loop[], pl22_shot_01[], pl22_shot_01_loop[], pl22_shot_09[],
	pl22_shot_09_loop[], pl22_shot_02[], pl22_unused_00[], pl22_shot_03[], pl22_shot_03_loop[], pl22_shot_06[],
	pl22_shot_06_loop[], pl22_unused_01[];
extern const Sint32 *const pl22_unk_04[], *const pl22_nml_tbl[], *const pl22_own_tbl[], *const pl22_atck_tbl[],
	*const pl22_dm_tbl[], *const pl22_ef_tbl[], *const pl22_shot_tbl[];
extern const Sint32 *const *const pl22_grp_tbl[];
extern const void *const pl22_char_head[];

const void *const pl22_char_head[] = {
	pl22_grp_tbl, pl22_unk_04, pl22_shot_tbl, pl22_ef_tbl,
};

const Sint32 *const pl22_unk_04[] = {
	pl22_own_00, pl22_own_01, pl22_own_14, 0,
};

const Sint32 *const *const pl22_grp_tbl[] = {
	pl22_nml_tbl, pl22_dm_tbl, pl22_own_tbl, pl22_atck_tbl, pl22_nml_tbl, pl22_dm_tbl,
	pl22_own_tbl, pl22_atck_tbl, pl22_nml_tbl, pl22_dm_tbl, pl22_own_tbl, pl22_atck_tbl,
};

const Sint32 *const pl22_nml_tbl[] = {
	pl22_nml_00, pl22_nml_01, pl22_nml_02, pl22_nml_03, pl22_nml_04, pl22_nml_05,
	pl22_nml_06, pl22_nml_07, pl22_nml_08, pl22_nml_09, pl22_nml_10, pl22_nml_11,
	pl22_nml_12, pl22_nml_13, pl22_nml_14, pl22_nml_15, pl22_nml_16, pl22_nml_17,
	pl22_nml_18, pl22_nml_19, pl22_nml_20, pl22_nml_21, pl22_nml_22, pl22_nml_23,
	pl22_nml_24, pl22_nml_25, pl22_nml_26, pl22_nml_27, pl22_nml_27, pl22_nml_27,
	pl22_nml_30, pl22_nml_31, pl22_nml_32, pl22_nml_33, pl22_nml_34, pl22_nml_35,
	pl22_nml_36, pl22_nml_37, pl22_nml_27, pl22_nml_39, pl22_nml_40, pl22_nml_02,
	pl22_nml_42, pl22_nml_42, pl22_nml_44, pl22_nml_45, pl22_nml_44, pl22_nml_45,
	pl22_nml_44, pl22_nml_45, pl22_nml_27, pl22_nml_51, pl22_nml_52, pl22_nml_52,
	pl22_nml_54, pl22_nml_55, pl22_nml_56, pl22_nml_56, pl22_nml_27, pl22_nml_27,
	pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00, 0,
};

const Sint32 *const pl22_own_tbl[] = {
	pl22_own_00, pl22_own_01, pl22_own_02, pl22_own_03, pl22_own_04, pl22_own_05,
	pl22_own_06, pl22_own_07, pl22_own_08, pl22_own_08, pl22_own_08, pl22_own_11,
	pl22_own_12, pl22_own_12, pl22_own_14, pl22_nml_00, 0,
};

const Sint32 *const pl22_atck_tbl[] = {
	pl22_atck_00, pl22_atck_01, pl22_atck_02, pl22_atck_03, pl22_atck_04, pl22_atck_05,
	pl22_atck_06, pl22_atck_07, pl22_atck_08, pl22_atck_09, pl22_atck_10, pl22_atck_11,
	pl22_atck_12, pl22_atck_13, pl22_atck_14, pl22_atck_15, pl22_atck_12, pl22_atck_13,
	pl22_atck_14, pl22_atck_15, pl22_atck_20, pl22_nml_00, pl22_nml_00, pl22_nml_00,
	pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00, pl22_nml_00,
	pl22_nml_00, pl22_nml_00, 0,
};

const Sint32 *const pl22_dm_tbl[] = {
	pl22_dm_00, pl22_dm_01, pl22_dm_02, pl22_dm_03, pl22_dm_04, pl22_dm_05,
	pl22_dm_06, pl22_dm_07, pl22_dm_08, pl22_dm_09, pl22_nml_21, pl22_nml_22,
	pl22_nml_23, pl22_nml_24, pl22_nml_25, pl22_nml_26, pl22_nml_27, pl22_nml_27,
	pl22_nml_27, pl22_dm_19, pl22_dm_20, pl22_dm_21, pl22_dm_22, pl22_dm_23,
	pl22_dm_24, pl22_dm_25, pl22_dm_26, pl22_dm_27, pl22_dm_19, pl22_dm_21,
	pl22_nml_30, pl22_nml_31, pl22_dm_32, pl22_dm_33, pl22_dm_34, pl22_nml_00,
	pl22_dm_36, pl22_dm_37, pl22_dm_37, pl22_dm_39, pl22_dm_39, pl22_dm_41,
	pl22_dm_42, pl22_nml_52, pl22_dm_44, pl22_nml_27, pl22_dm_46, pl22_dm_47,
	pl22_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 38: pl22_spd1, pl_dash_ism1; nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init,
   dm_grd_piyo */
const Sint32 pl22_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 0: pl22_win0, pl22_appear3, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl22_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0, 129,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0, 128,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl22_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl22_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   107,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl22_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   105,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   106,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   106,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl22_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   110,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl22_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   114,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_15_loop ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl22_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   9,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,  41,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl22_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0, 104,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,  72,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl22_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl22_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl22_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl22_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl22_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl22_nml_20[] = {
	CG_FRAME(     6,          0,    0,    0,    98,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   104,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_20_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl22_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   128,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   130,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   131,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   133,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_37 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl22_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl22_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1, 146,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1, 155,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl22_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl22_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl22_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl22_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl22_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl22_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    75,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_31_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl22_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   124,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   125,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl22_catch1 */
const Sint32 pl22_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl22_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl22_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl22_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl22_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl22_catch1 */
const Sint32 pl22_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 36: pl22_appear0 */
const Sint32 pl22_nml_36[] = {
	CG_FRAME(     5,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   189,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl22_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   148,     -1,  28,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   149,     -1,  28,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl22_nml_40[] = {
	CG_FRAME(     3,          0,    0,    0,   150,     -1,  28,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_00 ),
};

const Sint32 pl22_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   202, 0x303c,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196, 0x303e,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl22_nml_42[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   506,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   507,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   508,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   485,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   486,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   487,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   488,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   489,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   490,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   491,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   492,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   493,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   494,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   495,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   478,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   479,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_00 ),
};

const Sint32 pl22_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   461,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_01_loop ),
};

const Sint32 pl22_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   462,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   463,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   461,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl22_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   464,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   463,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl22_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   461,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_03_loop ),
};

const Sint32 pl22_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   465,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_04_loop ),
};

const Sint32 pl22_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   465,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl22_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   468,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl22_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   465,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl22_dm_06_loop ),
};

const Sint32 pl22_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_07_loop ),
};

const Sint32 pl22_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_08_loop ),
};

const Sint32 pl22_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   473,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl22_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl22_dm_09_loop ),
};

const Sint32 pl22_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   467,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl22_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl22_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl22_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl22_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl22_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl22_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl22_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl22_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl22_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   495,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl22_dm_27 ),
};

const Sint32 pl22_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_32_loop ),
};

const Sint32 pl22_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl22_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   488,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl22_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl22_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,  51,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,  21,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl22_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   122,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   169,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   170,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl22_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   474,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   476,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl22_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl22_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl22_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl22_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   488,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl22_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl22_dm_42 ),
};

const Sint32 pl22_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   497,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   498,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   104,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl22_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl22_dm_25[] = {
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl22_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   512,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   518, 0x1341,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   521,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   522, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   115,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   116,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   117,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl22_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   512,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   515,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   518, 0x1341,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   519,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl22_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl22_dm_48_loop ),
};

/* own 0: pl22_nage0 */
const Sint32 pl22_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,  82,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,  64,    208,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   439, 0x300c,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   444,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   445,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 1: pl22_K_nage0 */
const Sint32 pl22_own_01[] = {
	CG_FRAME(    15,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,  44,    208,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
};

const Sint32 pl22_own_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   450, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   452,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_NEXT( pl22_own_01_loop ),
};

/* own 14: pl22_K_nage1 */
const Sint32 pl22_own_14[] = {
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454, 0x3010,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   456,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   460,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 2: pl22_sp10 (2 + atck_level) */
const Sint32 pl22_own_02[] = {
	CG_FRAME(     7,          0,    0,    0,   369,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   370, 0x3018,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371, 0x1024,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   372, 0x3028,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   373,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(    14,          0,    0,    0,   374,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(    10,          0,    0,    0,   375,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     6,          0,    0,    0,   376,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   377,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
};

const Sint32 pl22_own_03[] = {
	CG_FRAME(    12,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   379, 0x3018,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380, 0x1024,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   381, 0x3028,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388, 0x1024,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     4,          0,    0,    2,   389, 0x3028,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    14,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    10,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
};

/* own 8: pl22_sp30 */
const Sint32 pl22_own_08[] = {
	CG_FRAME(     3,          0,    0,    0,   378,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   378, 0x301e,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380, 0x1024,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   381, 0x3028,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   383,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   384,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387, 0x1024,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388, 0x301f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     4,          0,    0,    2,   389, 0x3029,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    14,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    10,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     2 ),
};

/* own 4: pl22_sp00 (4 + atck_level) */
const Sint32 pl22_own_04[] = {
	CG_FRAME(     4,          0,    0,    1,   396, 0x301a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   397,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   398, 0x1024,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   399, 0x1050,  50,   24,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  52,   25,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  52,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl22_own_05[] = {
	CG_FRAME(     6,          0,    0,    1,   396, 0x301a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   397,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   398, 0x1024,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   399, 0x1050,   9,   26,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  52,   27,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  52,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

/* own 6: pl22_sp20 (6 + atck_level) */
const Sint32 pl22_own_06[] = {
	CG_FRAME(     5,          0,    0,    1,   404, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   406,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407, 0x1056,  51,    0,   0,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408, 0x1024,  54,   28,   0,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   409,     -1,  54,   28,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl22_own_07[] = {
	CG_FRAME(     5,          0,    0,    1,   404, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   405,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   406,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407, 0x1056,  51,    0,   0,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   408, 0x1024,  54,   29,   0,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   409,     -1,  54,   29,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 12: pl22_sp22 (12 + atck_level), pl22_sp23 (12 + atck_level) */
const Sint32 pl22_own_12[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 11: pl22_sp50 */
const Sint32 pl22_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   172, 0x3011,   1,    0,   0,     0,   0,     0, 129,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,   1,    0,   0,     0,   0,     0, 128,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   174,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   175,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   226, 0x1120,  29,    0,   0,     0,   0,     0, 113,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   227,     -1,  29,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   228,     -1,  29,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   229,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   229,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   252, 0x1120,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   253,     -1,  30,    2,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   254,     -1,  30,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   255,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,   -1,   255,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   231,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1221,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  31,    5,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  31,   23,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   257,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258, 0x1221,  31,    0,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  32,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,  32,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   263,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   239, 0x1123,   1,    0,   0,     0,   0,     0,  12,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  33,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,  33,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   265,     -1,   1,    0,   0,     0,   0,     0, 109,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267, 0x1123,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268,     -1,  35,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   269,     -1,  35,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   244,     -1,  37,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,  37,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246, 0x1224,  38,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,  39,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,  39,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   273,     -1,  37,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  37,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  38,    0,   0,     0,   0,     0, 128,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1224,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,  42,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   277,     -1,  42,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_20[] = {
	CG_FRAME(     7,          0,    0,    0,   278,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   289, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   290,     -1,  40,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   291,     -1,  40,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   292,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,   -1,   292,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  41,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294, 0x1221,  41,    0,   0,     0,   0,     0,   7,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  41,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   296,     -1,  41,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   300,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   301, 0x1123,  43,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   302,     -1,  43,   10,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,  43,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   306,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl22_atck_11[] = {
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  43,    0,   0,     0,   0,     0,  18,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   308, 0x1224,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   309, 0x1330,  44,    0,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   310,     -1,  44,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   311,     -1,  43,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   312,     -1,  43,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl22_jatck_set; atck 16: pl22_jatck_set */
const Sint32 pl22_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   314, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  45,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   316,     -1,  45,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   321,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

/* atck 13: pl22_jatck_set; atck 17: pl22_jatck_set */
const Sint32 pl22_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,  46,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   320,     -1,  46,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   321,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

/* atck 14: pl22_jatck_set; atck 18: pl22_jatck_set */
const Sint32 pl22_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   322, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,  47,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   324,     -1,  47,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   321,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

/* atck 15: pl22_jatck_set; atck 19: pl22_jatck_set */
const Sint32 pl22_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   325,     -1,  48,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326, 0x1224,  48,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  49,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,  49,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   329,     -1,  49,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl22_nml_51 ),
};

const Sint32 *const pl22_ef_tbl[] = {
	pl22_ef_00, pl22_ef_01, pl22_ef_02, pl22_ef_03, pl22_ef_04, 0,
};

const Sint32 pl22_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl22_ef_01[] = {
	CG_FRAME(     4,          0,    0,    0,     0,     -1,   4,    0,   0,     0,   1,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,   -1,   -1,     4, 0x0000,   3,    0, 255,   255,   4,     0,   0,      0,     4,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,     5,     -1,   4,    0,   0,     0,   6,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -1,   -1,     4, 0x0000,   8,    0, 255,   255,   4,    64,   0,      0,   255,    255,  255,   255 ),
};

const Sint32 pl22_ef_02[] = {
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   4,    0,   0,     0,  10,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    11,          0,   -1,   -1,     4, 0x0000,  12,    0, 255,   255,   4,     0,   0,      0,    13,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   4,    0,   0,     0,  15,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    16,          0,   -1,   -1,     4, 0x0000,  17,    0, 255,   255,   4,    64,   0,      0,   255,    255,  255,   255 ),
};

const Sint32 pl22_ef_03[] = {
	CG_FRAME(     4,          0,    0,    0,    33,     -1,   4,    0,   0,     0,  34,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    35,          0,   -1,   -1,     4, 0x0000,  36,    0, 255,   255,   4,     0,   0,      0,    37,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,    38,     -1,   4,    0,   0,     0,  39,     0, 255,    255,     4,    128,    0,     0 ),
	0xffff0028,
	0x000030a0,
};

const Sint32 pl22_ef_04[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 *const pl22_shot_tbl[] = {
	pl22_shot_00, pl22_shot_01, pl22_shot_02, pl22_shot_03, pl22_shot_03, pl22_shot_03,
	pl22_shot_06, pl22_shot_06, pl22_shot_06, pl22_shot_09, 0,
};

const Sint32 pl22_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_00_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_00_loop ),
};

const Sint32 pl22_shot_01[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_01_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_01_loop ),
};

const Sint32 pl22_shot_09[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_09_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_09_loop ),
};

const Sint32 pl22_shot_02[] = {
	CG_FRAME(    30,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_unused_00[] = {	/* nothing reaches it */
	0x000031d8,
};

const Sint32 pl22_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_03_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,    -1,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_03_loop ),
};

const Sint32 pl22_shot_06[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   2,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl22_shot_06_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,    -1,     -1,   2,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl22_shot_06_loop ),
};

const Sint32 pl22_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};
