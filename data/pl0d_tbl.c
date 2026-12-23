/* Akuma (fighter 13): the animations, PL0D_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl0d_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl0d_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl0d.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl0d_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl0d_shot_NN, pl0d_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl0d_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl0d_hit.c)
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

extern const Sint32 pl0d_nml_27[], pl0d_nml_00[], pl0d_nml_01[], pl0d_nml_04[], pl0d_nml_05[], pl0d_nml_06[],
	pl0d_nml_06_loop[], pl0d_nml_07[], pl0d_nml_08[], pl0d_nml_09[], pl0d_nml_09_loop[], pl0d_nml_10[],
	pl0d_nml_11[], pl0d_nml_12[], pl0d_nml_12_loop[], pl0d_nml_13[], pl0d_nml_14[], pl0d_nml_15[],
	pl0d_nml_15_loop[], pl0d_nml_02[], pl0d_nml_03[], pl0d_nml_16[], pl0d_nml_16_loop[], pl0d_nml_17[],
	pl0d_nml_17_loop[], pl0d_nml_18[], pl0d_nml_51[], pl0d_nml_19[], pl0d_nml_19_loop[], pl0d_nml_20[],
	pl0d_nml_20_loop[], pl0d_nml_37[], pl0d_nml_21[], pl0d_nml_22[], pl0d_nml_23[], pl0d_nml_23_loop[],
	pl0d_nml_24[], pl0d_nml_25[], pl0d_nml_26[], pl0d_nml_26_loop[], pl0d_nml_30[], pl0d_nml_30_loop[],
	pl0d_nml_32[], pl0d_nml_34[], pl0d_nml_54[], pl0d_nml_55[], pl0d_nml_56[], pl0d_nml_33[], pl0d_nml_35[],
	pl0d_nml_36[], pl0d_nml_64[], pl0d_nml_39[], pl0d_nml_39_loop[], pl0d_nml_40[], pl0d_nml_44[],
	pl0d_nml_44_loop[], pl0d_nml_45[], pl0d_nml_65[], pl0d_nml_42[], pl0d_dm_00[], pl0d_dm_01[],
	pl0d_dm_01_loop[], pl0d_dm_02[], pl0d_dm_02_loop[], pl0d_dm_03[], pl0d_dm_03_loop[], pl0d_dm_04[],
	pl0d_dm_04_loop[], pl0d_dm_05[], pl0d_dm_05_loop[], pl0d_dm_06[], pl0d_dm_06_loop[], pl0d_dm_07[],
	pl0d_dm_07_loop[], pl0d_dm_08[], pl0d_dm_08_loop[], pl0d_dm_09[], pl0d_dm_09_loop[], pl0d_dm_34[],
	pl0d_dm_19[], pl0d_dm_19_loop[], pl0d_dm_20[], pl0d_dm_20_loop[], pl0d_dm_21[], pl0d_dm_22[], pl0d_dm_27[],
	pl0d_dm_32[], pl0d_dm_32_loop[], pl0d_dm_33[], pl0d_dm_33_loop[], pl0d_nml_52[], pl0d_dm_44[],
	pl0d_dm_23[], pl0d_dm_46[], pl0d_dm_36[], pl0d_dm_37[], pl0d_dm_39[], pl0d_dm_41[], pl0d_dm_42[],
	pl0d_dm_24[], pl0d_dm_24_loop[], pl0d_dm_26[], pl0d_dm_25[], pl0d_dm_25_loop[], pl0d_dm_47[],
	pl0d_dm_47_loop[], pl0d_dm_48[], pl0d_dm_48_loop[], pl0d_own_13[], pl0d_own_13_loop[], pl0d_own_14[],
	pl0d_own_14_loop[], pl0d_own_39[], pl0d_own_39_loop[], pl0d_own_40[], pl0d_own_40_loop[], pl0d_own_47[],
	pl0d_own_47_loop[], pl0d_own_38[], pl0d_own_38_loop[], pl0d_own_29[], pl0d_own_29_loop[], pl0d_own_23[],
	pl0d_own_23_loop[], pl0d_own_24[], pl0d_own_24_loop[], pl0d_own_00[], pl0d_own_00_loop[], pl0d_own_01[],
	pl0d_own_01_loop[], pl0d_own_11[], pl0d_own_02[], pl0d_own_02_loop[], pl0d_own_03[], pl0d_own_03_loop[],
	pl0d_own_19[], pl0d_own_21[], pl0d_own_21_loop[], pl0d_own_45[], pl0d_unused_00[], pl0d_own_04[],
	pl0d_own_04_loop[], pl0d_own_05[], pl0d_own_06[], pl0d_own_07[], pl0d_own_08[], pl0d_own_08_loop[],
	pl0d_own_09[], pl0d_own_09_loop[], pl0d_own_10[], pl0d_own_15[], pl0d_own_15_loop[], pl0d_own_16[],
	pl0d_own_16_loop[], pl0d_own_17[], pl0d_own_12[], pl0d_atck_00[], pl0d_atck_01[], pl0d_atck_02[],
	pl0d_atck_03[], pl0d_atck_04[], pl0d_atck_05[], pl0d_atck_06[], pl0d_atck_07[], pl0d_atck_08[],
	pl0d_atck_09[], pl0d_atck_10[], pl0d_atck_11[], pl0d_atck_12[], pl0d_atck_13[], pl0d_atck_14[],
	pl0d_atck_18[], pl0d_atck_15[], pl0d_atck_19[], pl0d_atck_20[], pl0d_atck_21[], pl0d_atck_22[],
	pl0d_atck_22_loop[], pl0d_own_32[], pl0d_own_32_loop[], pl0d_own_33[], pl0d_own_33_loop[], pl0d_own_34[],
	pl0d_own_34_loop[], pl0d_own_35[], pl0d_shot_00[], pl0d_shot_00_loop[], pl0d_shot_01[],
	pl0d_shot_01_loop[], pl0d_shot_02[], pl0d_shot_02_loop[], pl0d_shot_03[], pl0d_shot_09[],
	pl0d_shot_09_loop[], pl0d_shot_10[], pl0d_shot_10_loop[], pl0d_shot_11[], pl0d_shot_11_loop[],
	pl0d_shot_15[], pl0d_shot_15_loop[], pl0d_shot_12[], pl0d_shot_12_loop[], pl0d_shot_13[],
	pl0d_shot_13_loop[], pl0d_shot_14[], pl0d_shot_14_loop[], pl0d_shot_06[], pl0d_shot_06_loop[],
	pl0d_shot_07[], pl0d_shot_07_loop[], pl0d_shot_08[], pl0d_shot_08_loop[], pl0d_shot_16[], pl0d_shot_17[],
	pl0d_shot_20[], pl0d_shot_23[], pl0d_shot_26[], pl0d_shot_27[], pl0d_shot_28[], pl0d_shot_29[],
	pl0d_shot_30[], pl0d_shot_31[], pl0d_ef_00[], pl0d_ef_01[], pl0d_ef_02[], pl0d_ef_03[], pl0d_ef_04[],
	pl0d_ef_05[], pl0d_ef_06[], pl0d_ef_07[], pl0d_ef_08[], pl0d_ef_09[], pl0d_ef_10[], pl0d_ef_11[],
	pl0d_ef_12[], pl0d_ef_13[], pl0d_ef_14[], pl0d_ef_15[], pl0d_ef_16[], pl0d_ef_17[];
extern const Sint32 *const pl0d_unk_04[], *const pl0d_nml_tbl[], *const pl0d_own_tbl[], *const pl0d_atck_tbl[],
	*const pl0d_dm_tbl[], *const pl0d_shot_tbl[], *const pl0d_ef_tbl[];
extern const Sint32 *const *const pl0d_grp_tbl[];
extern const void *const pl0d_char_head[];

const void *const pl0d_char_head[] = {
	pl0d_grp_tbl, pl0d_unk_04, pl0d_shot_tbl, pl0d_ef_tbl,
};

const Sint32 *const pl0d_unk_04[] = {
	pl0d_nml_00, 0,
};

const Sint32 *const *const pl0d_grp_tbl[] = {
	pl0d_nml_tbl, pl0d_dm_tbl, pl0d_own_tbl, pl0d_atck_tbl, pl0d_nml_tbl, pl0d_dm_tbl,
	pl0d_own_tbl, pl0d_atck_tbl, pl0d_nml_tbl, pl0d_dm_tbl, pl0d_own_tbl, pl0d_atck_tbl,
};

const Sint32 *const pl0d_nml_tbl[] = {
	pl0d_nml_00, pl0d_nml_01, pl0d_nml_02, pl0d_nml_03, pl0d_nml_04, pl0d_nml_05,
	pl0d_nml_06, pl0d_nml_07, pl0d_nml_08, pl0d_nml_09, pl0d_nml_10, pl0d_nml_11,
	pl0d_nml_12, pl0d_nml_13, pl0d_nml_14, pl0d_nml_15, pl0d_nml_16, pl0d_nml_17,
	pl0d_nml_18, pl0d_nml_19, pl0d_nml_20, pl0d_nml_21, pl0d_nml_22, pl0d_nml_23,
	pl0d_nml_24, pl0d_nml_25, pl0d_nml_26, pl0d_nml_27, pl0d_nml_27, pl0d_nml_27,
	pl0d_nml_30, pl0d_nml_30, pl0d_nml_32, pl0d_nml_33, pl0d_nml_34, pl0d_nml_35,
	pl0d_nml_36, pl0d_nml_37, pl0d_nml_27, pl0d_nml_39, pl0d_nml_40, pl0d_nml_02,
	pl0d_nml_42, pl0d_nml_42, pl0d_nml_44, pl0d_nml_45, pl0d_nml_44, pl0d_nml_45,
	pl0d_nml_44, pl0d_nml_45, pl0d_nml_27, pl0d_nml_51, pl0d_nml_52, pl0d_nml_52,
	pl0d_nml_54, pl0d_nml_55, pl0d_nml_56, pl0d_nml_56, pl0d_nml_27, pl0d_nml_27,
	pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_nml_64, pl0d_nml_65,
	0,
};

const Sint32 *const pl0d_own_tbl[] = {
	pl0d_own_00, pl0d_own_01, pl0d_own_02, pl0d_own_03, pl0d_own_04, pl0d_own_05,
	pl0d_own_06, pl0d_own_07, pl0d_own_08, pl0d_own_09, pl0d_own_10, pl0d_own_11,
	pl0d_own_12, pl0d_own_13, pl0d_own_14, pl0d_own_15, pl0d_own_16, pl0d_own_17,
	pl0d_own_17, pl0d_own_19, pl0d_own_19, pl0d_own_21, pl0d_own_21, pl0d_own_23,
	pl0d_own_24, pl0d_own_24, pl0d_own_24, pl0d_nml_00, pl0d_nml_00, pl0d_own_29,
	pl0d_nml_00, pl0d_nml_00, pl0d_own_32, pl0d_own_33, pl0d_own_34, pl0d_own_35,
	pl0d_own_35, pl0d_own_35, pl0d_own_38, pl0d_own_39, pl0d_own_40, pl0d_nml_00,
	pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_own_45, pl0d_own_21, pl0d_own_47,
	0,
};

const Sint32 *const pl0d_atck_tbl[] = {
	pl0d_atck_00, pl0d_atck_01, pl0d_atck_02, pl0d_atck_03, pl0d_atck_04, pl0d_atck_05,
	pl0d_atck_06, pl0d_atck_07, pl0d_atck_08, pl0d_atck_09, pl0d_atck_10, pl0d_atck_11,
	pl0d_atck_12, pl0d_atck_13, pl0d_atck_14, pl0d_atck_15, pl0d_atck_12, pl0d_atck_13,
	pl0d_atck_18, pl0d_atck_19, pl0d_atck_20, pl0d_atck_21, pl0d_atck_22, pl0d_nml_00,
	pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_nml_00, pl0d_nml_00,
	pl0d_nml_00, pl0d_nml_00, 0,
};

const Sint32 *const pl0d_dm_tbl[] = {
	pl0d_dm_00, pl0d_dm_01, pl0d_dm_02, pl0d_dm_03, pl0d_dm_04, pl0d_dm_05,
	pl0d_dm_06, pl0d_dm_07, pl0d_dm_08, pl0d_dm_09, pl0d_nml_21, pl0d_nml_22,
	pl0d_nml_23, pl0d_nml_24, pl0d_nml_25, pl0d_nml_26, pl0d_nml_27, pl0d_nml_27,
	pl0d_nml_27, pl0d_dm_19, pl0d_dm_20, pl0d_dm_21, pl0d_dm_22, pl0d_dm_23,
	pl0d_dm_24, pl0d_dm_25, pl0d_dm_26, pl0d_dm_27, pl0d_dm_19, pl0d_dm_21,
	pl0d_nml_30, pl0d_nml_30, pl0d_dm_32, pl0d_dm_33, pl0d_dm_34, pl0d_nml_00,
	pl0d_dm_36, pl0d_dm_37, pl0d_dm_37, pl0d_dm_39, pl0d_dm_39, pl0d_dm_41,
	pl0d_dm_42, pl0d_nml_52, pl0d_dm_44, pl0d_nml_27, pl0d_dm_46, pl0d_dm_47,
	pl0d_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 38: pl0d_roll1, pl_dash_ism1; nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init,
   dm_grd_piyo */
const Sint32 pl0d_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 0: pl0d_win0, pl0d_appear1, pl0d_appear_3, pl0d_sp082, pl0d_sp0b3_ng, pl_init, pl_mv000,
   plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set; own 43: pl0d_sp0d0 */
const Sint32 pl0d_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0, 129,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     1,     -1,   1,    0,   3,     0,   0,     0, 128,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     2,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     3,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     4,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,     6,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0d_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0d_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    43,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0d_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    41,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    42,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0d_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0d_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    49,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    50,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    50,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_15_loop ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0d_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    11,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    12,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    13,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    14,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    15,     -1,   1,    0,   3,     0,   0,     0,   9,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,  41,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    10,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl0d_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    19,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    21,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    22,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    23,     -1,   1,    0,   3,     0,   0,     0, 104,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    16,     -1,   1,    0,   3,     0,   0,     0,  72,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    17,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    18,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0d_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_16_loop ),
};

/* nml 17: pl0d_sp023, pl_mv031, pl_mv033 */
const Sint32 pl0d_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl0d_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    28,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl0d_sp032, pl0d_sp042, pl0d_sp093, pl_to_ochi */
const Sint32 pl0d_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0d_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    39,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    40,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0d_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    40,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    39,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_20_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl0d_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,    67,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    70,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    72,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_37 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0d_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0d_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     1, 146,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     1, 155,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0d_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0d_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    60,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0d_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    61,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0d_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    61,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    60,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    60,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_26_loop ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl0d_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    83,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_30_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0d_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    62,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    63,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    64,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    64,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl0d_catch1 */
const Sint32 pl0d_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0d_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl0d_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0d_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0, 128,    208,     0,      0,    0,     0 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0d_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    73,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl0d_catch1 */
const Sint32 pl0d_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 36: pl0d_appear0 */
const Sint32 pl0d_nml_36[] = {
	CG_FRAME(    16,          0,    0,    1,   121,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0, 130,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 64: pl0d_appear_2 */
const Sint32 pl0d_nml_64[] = {
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   188, 0x301c,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0, 131,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197, 0x301d,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197, 0x1008,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197, 0x1334,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   198,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0, 132,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0, 130,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206, 0x1340,   1,    0,   3,     0,   0,     0, 103,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214, 0x1332,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     2 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0d_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,  70,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106, 0x1335,   1,    0,   3,     0,   1,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   1,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   106,     -1,   1,    0,   3,     0,   1,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0d_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_00 ),
};

const Sint32 pl0d_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,  70,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104, 0x300f,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105, 0x1335,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   1,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   107,     -1,   1,    0,   3,     0,   1,     0, 128,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_44_loop ),
};

const Sint32 pl0d_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119, 0x3013,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 130,    112,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    1,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_nml_65[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119, 0x3013,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 130,    112,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    1,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0d_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   111, 0x1341,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   451,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   452,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   483,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   485,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   473,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_00 ),
};

const Sint32 pl0d_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0d_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_01_loop ),
};

const Sint32 pl0d_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   451,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0d_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl0d_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   452,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   451,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0d_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_03_loop ),
};

const Sint32 pl0d_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0d_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0d_dm_04_loop ),
};

const Sint32 pl0d_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0d_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0d_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0d_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   456,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0d_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0d_dm_06_loop ),
};

const Sint32 pl0d_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0d_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   458,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0d_dm_07_loop ),
};

const Sint32 pl0d_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   459,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   460,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0d_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   458,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0d_dm_08_loop ),
};

const Sint32 pl0d_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   461,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   459,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0d_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   458,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0d_dm_09_loop ),
};

const Sint32 pl0d_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   455,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl0d_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl0d_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl0d_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0d_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl0d_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl0d_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0d_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0d_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0d_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl0d_dm_27 ),
};

const Sint32 pl0d_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   457,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_32_loop ),
};

const Sint32 pl0d_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   455,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0d_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl0d_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl0d_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,  51,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,  21,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl0d_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    96,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    97,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   463,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   462,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   473,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   474,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl0d_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl0d_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl0d_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0d_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl0d_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl0d_dm_42 ),
};

const Sint32 pl0d_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   466,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    31,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    32,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0d_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   480,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   481,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0d_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,    51,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    52,     -1,   6,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    53,     -1,   6,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    55,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    56,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    57,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0d_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   487, 0x1341,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   475,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    51,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    52,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    53,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    55,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    56,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    57,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0d_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   487, 0x1341,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0d_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   475,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_dm_48_loop ),
};

/* own 13: pl0d_nage0 */
const Sint32 pl0d_own_13[] = {
	CG_FRAME(    15,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428, 0x300c,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,  82,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,  64,    208,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
};

const Sint32 pl0d_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   435,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_13_loop ),
};

/* own 14: pl0d_nage0 */
const Sint32 pl0d_own_14[] = {
	CG_FRAME(    15,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   436, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   438, 0x1333,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
};

const Sint32 pl0d_own_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   444,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_14_loop ),
};

/* own 39: pl0d_sp0b0 */
const Sint32 pl0d_own_39[] = {
	CG_FRAME(     3,          0,    0,    0,    33, 0x3010,   9,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    33,     -1,   9,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    33, 0x3029,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    33,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_39_loop ),
};

/* own 40: pl0d_sp0b3_ok */
const Sint32 pl0d_own_40[] = {
	CG_FRAME(     1,          0,    0,    0,   427, 0x3019,   0,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   121,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   121,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_40_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   118,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_40_loop ),
};

/* own 47: pl0d_sp0b5, pl0d_sp0e_p_check */
const Sint32 pl0d_own_47[] = {
	CG_FRAME(     8,          0,    0,    1,   121,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   121,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_47_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   121,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_47_loop ),
};

/* own 38: pl0d_sp080 */
const Sint32 pl0d_own_38[] = {
	CG_FRAME(     3,          0,    0,    2,   106, 0x3006,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   106,     -1,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   106,     -1,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -4,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -2,   106,     -1,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    33, 0x3029,   0,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_38_loop ),
};

const Sint32 pl0d_own_29[] = {
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_29_loop ),
};

/* own 23: pl0d_sp050 */
const Sint32 pl0d_own_23[] = {
	CG_FRAME(     3,          0,    0,    0,   106, 0x3018,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   106,     -1,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_23_loop ),
};

/* own 24: pl0d_sp052 (24 + atck_level) */
const Sint32 pl0d_own_24[] = {
	CG_FRAME(     1,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381, 0x301b,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   382, 0x3028,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382, 0x1050,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_24_loop ),
};

const Sint32 pl0d_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x300c,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382,     -1,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   382, 0x3028,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_00_loop ),
};

const Sint32 pl0d_own_01[] = {
	CG_FRAME(     3,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x300c,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382,     -1,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   382, 0x3028,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_01_loop ),
};

/* own 11: pl0d_sp0a0 */
const Sint32 pl0d_own_11[] = {
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   9,    0,   3,     0,   1,     0, 129,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0, 128,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   107,     -1,   9,    0,   3,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_11 ),
};

/* own 2: pl0d_sp0a1 (2 + atck_level) */
const Sint32 pl0d_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x300c,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   382, 0x3028,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x1050,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    17,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_02_loop ),
};

const Sint32 pl0d_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x300c,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   382, 0x3028,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x1050,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    19,          0,    0,    0,   385,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_03_loop ),
};

/* own 19: pl0d_sp040 (19 + atck_level) */
const Sint32 pl0d_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  58,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   420,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422, 0x300d,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   423, 0x3028,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  58,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   426,     -1,  58,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* own 21: pl0d_sp4_land_set (21 + atck_level); own 46: pl0d_sp09_land_set, pl0d_sp0e0 */
const Sint32 pl0d_own_21[] = {
	CG_FRAME(     2,          0,    0,    0,    41, 0x1340,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    42,     -1,  21,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    42,     -1,  21,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_21_loop ),
};

/* own 45: pl0d_sp090, pl0d_sp0d0 */
const Sint32 pl0d_own_45[] = {
	CG_FRAME(     2,          0,    0,   -1,   422, 0x300f,  11,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   423,     -1,  11,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   424,     -1,  11,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  58,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   426, 0x301a,  58,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   426, 0x3028,  58,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   426, 0x1050,  58,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

const Sint32 pl0d_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	0x00002cbc,
};

/* own 4: pl0d_sp020 */
const Sint32 pl0d_own_04[] = {
	CG_FRAME(     2,          0,    0,    0,   402, 0x133a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402, 0x1024,   1,   88,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403, 0x300a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_04_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_04_loop ),
};

/* own 5: pl0d_sp022, pl0d_sp031 */
const Sint32 pl0d_own_05[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   418,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_05 ),
};

/* own 6: pl0d_sp021 */
const Sint32 pl0d_own_06[] = {
	CG_FRAME(     2,          0,    0,    0,   407, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  34,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  35,   39,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   412,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_06 ),
};

/* own 7: pl0d_sp021 */
const Sint32 pl0d_own_07[] = {
	CG_FRAME(     2,          0,    0,    0,   407, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  34,   40,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  35,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   412,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_07 ),
};

/* own 8: pl0d_sp030 (8 + atck_level) */
const Sint32 pl0d_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,   404, 0x300a,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   407, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  34,   42,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  35,   43,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   412,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_08_loop ),
};

const Sint32 pl0d_own_09[] = {
	CG_FRAME(     1,          0,    0,    0,   404, 0x300a,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   407, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  34,   44,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  35,   45,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   412,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_09_loop ),
};

/* own 10: pl0d_sp03_e */
const Sint32 pl0d_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    43,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 15: pl0d_sp000 (15 + atck_level) */
const Sint32 pl0d_own_15[] = {
	CG_FRAME(     2,          0,    0,    1,   391, 0x3009,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   392, 0x1021,  77,   86,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   393,     -1,  77,   34,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   394,     -1,  28,   35,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_15_loop ),
};

const Sint32 pl0d_own_16[] = {
	CG_FRAME(     2,          0,    0,    1,   391, 0x3009,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   392, 0x1021,  78,   87,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   393,     -1,  78,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   394,     -1,  30,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_16_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_16_loop ),
};

/* own 17: pl0d_sp003 (17 + atck_level) */
const Sint32 pl0d_own_17[] = {
	CG_FRAME(     2,          0,    0,    1,   400, 0x1340,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   401,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   401,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 12: pl0d_sp0c0 */
const Sint32 pl0d_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,  70,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103, 0x3010,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106, 0x1335,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   224, 0x1120,   1,    0,   0,     0,   0,     0, 113,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   225,     -1,   1,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   226,     -1,   1,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   227,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   255, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   256,     -1,  73,    2,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   257,     -1,  73,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   258,     -1,  73,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   229,     -1,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   230, 0x1221,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  39,    5,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,  39,   25,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  39,   25,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,  39,   25,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   235,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   260,     -1,  68,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261, 0x1221,  68,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,  68,    0,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  69,   84,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,  69,   84,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   265,     -1,  69,   84,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,  69,   84,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   267,     -1,  69,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   268,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,  12,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240, 0x1123,  41,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  74,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,  74,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,  74,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0, 109,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x1123,  42,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   273,     -1,  43,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,  43,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   246,     -1,  44,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247, 0x1224,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,  45,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,  45,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  46,   26,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   252,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279, 0x1224,  48,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  49,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,  50,   27,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  50,   27,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   288, 0x1120,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   289,     -1,  75,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   290,     -1,  75,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   291,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   292,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   293,     -1,  52,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294, 0x1221,  52,    0,   0,     0,   0,     0,   7,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  53,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  54,   28,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,  54,   28,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   298,     -1,  54,   28,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,  54,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,  53,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,  52,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   288,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   292,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   304, 0x1123,  55,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   305,     -1,  76,   10,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   306,     -1,  76,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   307,     -1,  76,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   308,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   308,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   2,    0,   0,     0,   0,     0,  18,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1224,  56,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,  56,   12,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  56,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  56,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   372,     -1,  56,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  56,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl0d_jatck_set; atck 16: pl0d_jatck_set */
const Sint32 pl0d_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   319, 0x1120,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320,     -1,  57,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   319,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* atck 13: pl0d_jatck_set; atck 17: pl0d_jatck_set */
const Sint32 pl0d_atck_13[] = {
	CG_FRAME(     1,          0,    0,    0,   324,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1221,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  57,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  57,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  57,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    31,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    32,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* atck 14: pl0d_jatck_set */
const Sint32 pl0d_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   332, 0x1123,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,  58,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   332,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* atck 18: pl0d_jatck_set */
const Sint32 pl0d_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   344,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1123,  57,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   344,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* atck 15: pl0d_jatck_set */
const Sint32 pl0d_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   338, 0x1224,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  58,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  59,   30,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,  59,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   343,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

/* atck 19: pl0d_jatck_set */
const Sint32 pl0d_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   349,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   350, 0x1224,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,  60,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   352,     -1,  60,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    30,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    31,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    32,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_nml_51 ),
};

const Sint32 pl0d_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,   354,     -1,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   356,     -1,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   357, 0x1021,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   358, 0x300a,  62,   31,   0,     0,   0,     0,  59,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   359,     -1,  63,   32,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   360,     -1,  63,   32,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,  63,   32,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,  63,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,  63,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,  63,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,  62,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310, 0x1224,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,  64,   33,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  64,   33,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   313,     -1,  64,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   315,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   316,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   317,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    50,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    50,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 22: pl0d_jatck_set */
const Sint32 pl0d_atck_22[] = {
	CG_FRAME(     4,          0,    0,    1,   349, 0x3007,  70,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   350, 0x1024,  70,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375,     -1,  71,   85,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_atck_22_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  71,   85,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   377,     -1,  71,   85,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_atck_22_loop ),
};

/* own 32: pl0d_sp070 (32 + atck_level) */
const Sint32 pl0d_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   391, 0x3018,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   391,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x1021,   1,   66,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  29,   67,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   393, 0x300d,   1,   68,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   394,     -1,  29,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_32_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_32_loop ),
};

const Sint32 pl0d_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   391, 0x3018,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   391,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392, 0x1021,   1,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  29,   71,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  29,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   391, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392,     -1,   1,   73,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   393, 0x300d,   1,   74,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   394,     -1,  29,   75,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_33_loop ),
};

const Sint32 pl0d_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   391, 0x3018,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   391,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x1021,   1,   76,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  29,   77,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x3009,   1,   78,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  29,   79,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   391, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392,     -1,   1,   80,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   393, 0x300d,   1,   81,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    1,    0,   394,     -1,  29,   82,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0d_own_34_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_own_34_loop ),
};

/* own 35: pl0d_sp075 (35 + atck_level) */
const Sint32 pl0d_own_35[] = {
	CG_FRAME(     3,          0,    0,    1,   400, 0x1340,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   401,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   401,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 *const pl0d_shot_tbl[] = {
	pl0d_shot_00, pl0d_shot_01, pl0d_shot_02, pl0d_shot_03, pl0d_shot_03, pl0d_shot_03,
	pl0d_shot_06, pl0d_shot_07, pl0d_shot_08, pl0d_shot_09, pl0d_shot_10, pl0d_shot_11,
	pl0d_shot_12, pl0d_shot_13, pl0d_shot_14, pl0d_shot_15, pl0d_shot_16, pl0d_shot_17,
	pl0d_shot_17, pl0d_shot_17, pl0d_shot_20, pl0d_shot_20, pl0d_shot_20, pl0d_shot_23,
	pl0d_shot_23, pl0d_shot_23, pl0d_shot_26, pl0d_shot_27, pl0d_shot_28, pl0d_shot_29,
	pl0d_shot_30, pl0d_shot_31, 0,
};

const Sint32 pl0d_shot_00[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_00_loop ),
};

const Sint32 pl0d_shot_01[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_01_loop ),
};

const Sint32 pl0d_shot_02[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_02_loop ),
};

const Sint32 pl0d_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_03 ),
};

const Sint32 pl0d_shot_09[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_09_loop ),
};

const Sint32 pl0d_shot_10[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_10_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_10_loop ),
};

const Sint32 pl0d_shot_11[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_11_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_11_loop ),
};

const Sint32 pl0d_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_15_loop ),
};

const Sint32 pl0d_shot_12[] = {
	CG_FRAME(     8,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_12_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_12_loop ),
};

const Sint32 pl0d_shot_13[] = {
	CG_FRAME(     8,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_13_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_13_loop ),
};

const Sint32 pl0d_shot_14[] = {
	CG_FRAME(     8,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_14_loop ),
};

const Sint32 pl0d_shot_06[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_06_loop ),
};

const Sint32 pl0d_shot_07[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_07_loop ),
};

const Sint32 pl0d_shot_08[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0d_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_08_loop ),
};

const Sint32 pl0d_shot_16[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_15_loop ),
};

const Sint32 pl0d_shot_17[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_17 ),
};

const Sint32 pl0d_shot_20[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_20 ),
};

const Sint32 pl0d_shot_23[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_23 ),
};

const Sint32 pl0d_shot_26[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_26 ),
};

const Sint32 pl0d_shot_27[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_27 ),
};

const Sint32 pl0d_shot_28[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_28 ),
};

const Sint32 pl0d_shot_29[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_29 ),
};

const Sint32 pl0d_shot_30[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_30 ),
};

const Sint32 pl0d_shot_31[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0d_shot_31 ),
};

const Sint32 *const pl0d_ef_tbl[] = {
	pl0d_ef_00, pl0d_ef_01, pl0d_ef_02, pl0d_ef_03, pl0d_ef_04, pl0d_ef_05,
	pl0d_ef_06, pl0d_ef_07, pl0d_ef_08, pl0d_ef_09, pl0d_ef_10, pl0d_ef_11,
	pl0d_ef_12, pl0d_ef_13, pl0d_ef_14, pl0d_ef_15, pl0d_ef_16, pl0d_ef_17,
	0,
};

const Sint32 pl0d_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl0d_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1 ),
};

const Sint32 pl0d_ef_02[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   130,     -1 ),
	CG_NEXT( pl0d_ef_02 ),
};

const Sint32 pl0d_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   174,     -1 ),
};

const Sint32 pl0d_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   175,     -1 ),
};

const Sint32 pl0d_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   176,     -1 ),
};

const Sint32 pl0d_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   177,     -1 ),
};

const Sint32 pl0d_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   178,     -1 ),
};

const Sint32 pl0d_ef_08[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   179,     -1 ),
};

const Sint32 pl0d_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   180,     -1 ),
};

const Sint32 pl0d_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   181,     -1 ),
};

const Sint32 pl0d_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   182,     -1 ),
};

const Sint32 pl0d_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   183,     -1 ),
};

const Sint32 pl0d_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   184,     -1 ),
};

const Sint32 pl0d_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   185,     -1 ),
};

const Sint32 pl0d_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   186,     -1 ),
};

const Sint32 pl0d_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   187,     -1 ),
};

const Sint32 pl0d_ef_17[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   3,    0,   0,     0, 174,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   -81,          0,   -1,   -1,     4, 0x0000, 176,    0, 255,   255,   4,     0,   0,      0,   177,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   4,    0,   0,     0, 179,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   -76,          0,   -1,   -1,     4, 0x0000, 181,    0, 255,   255,   4,     0,   0,      0,   182,      0,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   4,    0,   0,     0, 184,     0, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   -71,          0,   -1,   -1,     4, 0x0000, 186,    0, 255,   255,   4,     0,   0,      0,   187,      0,  255,   255 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1,   2,    0,   1,     0, 255,    -1, 255,    255,     0,      0,    0,     0 ),
};
