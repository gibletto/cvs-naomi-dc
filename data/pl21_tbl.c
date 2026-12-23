/* Dan (fighter 33): the animations, PL21_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl21_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl21_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl21.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl21_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl21_shot_NN, pl21_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl21_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl21_hit.c)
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

extern const Sint32 pl21_nml_38[], pl21_nml_00[], pl21_nml_01[], pl21_nml_02[], pl21_nml_03[], pl21_nml_04[],
	pl21_nml_05[], pl21_nml_06[], pl21_nml_06_loop[], pl21_nml_07[], pl21_nml_08[], pl21_nml_09[],
	pl21_nml_09_loop[], pl21_nml_10[], pl21_nml_11[], pl21_nml_12[], pl21_nml_12_loop[], pl21_nml_13[],
	pl21_nml_14[], pl21_nml_15[], pl21_nml_15_loop[], pl21_nml_16[], pl21_nml_16_loop[], pl21_nml_17[],
	pl21_nml_17_loop[], pl21_nml_18[], pl21_nml_51[], pl21_unused_00[], pl21_nml_19[], pl21_nml_19_loop[],
	pl21_nml_20[], pl21_nml_20_loop[], pl21_nml_37[], pl21_nml_21[], pl21_nml_22[], pl21_nml_23[],
	pl21_nml_23_loop[], pl21_nml_24[], pl21_nml_25[], pl21_nml_26[], pl21_nml_26_loop[], pl21_nml_27[],
	pl21_nml_28[], pl21_nml_29[], pl21_nml_29_loop[], pl21_nml_30[], pl21_nml_30_loop[], pl21_nml_36[],
	pl21_nml_36_loop[], pl21_nml_64[], pl21_nml_64_loop[], pl21_nml_39[], pl21_nml_39_loop[], pl21_nml_40[],
	pl21_nml_44[], pl21_nml_44_loop[], pl21_nml_45[], pl21_nml_45_loop[], pl21_nml_46[], pl21_nml_46_loop[],
	pl21_nml_47[], pl21_nml_47_loop[], pl21_nml_48[], pl21_nml_48_loop[], pl21_nml_42[], pl21_unused_01[],
	pl21_own_42[], pl21_own_42_loop[], pl21_own_43[], pl21_own_43_loop[], pl21_own_27[], pl21_own_27_loop[],
	pl21_own_28[], pl21_own_28_loop[], pl21_own_29[], pl21_own_29_loop[], pl21_own_35[], pl21_own_35_loop[],
	pl21_own_36[], pl21_own_36_loop[], pl21_own_37[], pl21_own_37_loop[], pl21_own_48[], pl21_own_48_loop[],
	pl21_dm_00[], pl21_dm_01[], pl21_dm_01_loop[], pl21_dm_02[], pl21_dm_02_loop[], pl21_dm_03[],
	pl21_dm_03_loop[], pl21_dm_04[], pl21_dm_04_loop[], pl21_dm_05[], pl21_dm_05_loop[], pl21_dm_06[],
	pl21_dm_06_loop[], pl21_dm_07[], pl21_dm_07_loop[], pl21_dm_08[], pl21_dm_08_loop[], pl21_dm_09[],
	pl21_dm_09_loop[], pl21_dm_34[], pl21_dm_19[], pl21_dm_19_loop[], pl21_dm_20[], pl21_dm_21[], pl21_dm_22[],
	pl21_dm_27[], pl21_dm_32[], pl21_dm_32_loop[], pl21_dm_33[], pl21_dm_33_loop[], pl21_nml_52[],
	pl21_dm_44[], pl21_dm_45[], pl21_dm_45_loop[], pl21_dm_23[], pl21_dm_46[], pl21_dm_36[], pl21_dm_37[],
	pl21_dm_38[], pl21_dm_39[], pl21_dm_40[], pl21_dm_41[], pl21_dm_42[], pl21_dm_24[], pl21_dm_24_loop[],
	pl21_dm_26[], pl21_dm_25[], pl21_dm_25_loop[], pl21_atck_00[], pl21_atck_00_loop[], pl21_atck_02[],
	pl21_atck_02_loop[], pl21_atck_03[], pl21_atck_03_loop[], pl21_atck_04[], pl21_atck_04_loop[],
	pl21_atck_05[], pl21_atck_05_loop[], pl21_atck_06[], pl21_atck_06_loop[], pl21_atck_08[],
	pl21_atck_08_loop[], pl21_atck_09[], pl21_atck_09_loop[], pl21_atck_34[], pl21_atck_34_loop[],
	pl21_atck_10[], pl21_atck_10_loop[], pl21_atck_36[], pl21_atck_36_loop[], pl21_atck_11[],
	pl21_atck_11_loop[], pl21_atck_12[], pl21_atck_12_loop[], pl21_atck_39[], pl21_atck_39_loop[],
	pl21_atck_13[], pl21_atck_13_loop[], pl21_atck_14[], pl21_atck_14_loop[], pl21_atck_42[],
	pl21_atck_42_loop[], pl21_atck_15[], pl21_atck_15_loop[], pl21_atck_16[], pl21_atck_16_loop[],
	pl21_atck_45[], pl21_atck_45_loop[], pl21_atck_17[], pl21_atck_17_loop[], pl21_atck_18[],
	pl21_atck_18_loop[], pl21_atck_48[], pl21_atck_48_loop[], pl21_atck_19[], pl21_atck_19_loop[],
	pl21_nml_32[], pl21_nml_34[], pl21_nml_33[], pl21_nml_35[], pl21_nml_54[], pl21_nml_55[], pl21_nml_56[],
	pl21_own_34[], pl21_dm_47[], pl21_dm_47_loop[], pl21_dm_48[], pl21_dm_48_loop[], pl21_own_00[],
	pl21_own_00_loop[], pl21_own_38[], pl21_own_38_loop[], pl21_unused_02[], pl21_unused_03[],
	pl21_unused_04[], pl21_own_10[], pl21_own_10_loop[], pl21_own_11[], pl21_own_11_loop[], pl21_own_12[],
	pl21_own_12_loop[], pl21_own_39[], pl21_own_40[], pl21_own_41[], pl21_unused_05[], pl21_unused_06[],
	pl21_own_07[], pl21_own_07_loop[], pl21_own_04[], pl21_own_04_loop[], pl21_own_05[], pl21_own_05_loop[],
	pl21_own_06[], pl21_own_06_loop[], pl21_own_01[], pl21_own_01_loop[], pl21_own_02[], pl21_own_02_loop[],
	pl21_own_13[], pl21_own_13_loop[], pl21_own_14[], pl21_own_14_loop[], pl21_own_15[], pl21_own_15_loop[],
	pl21_own_16[], pl21_own_16_loop[], pl21_own_17[], pl21_own_17_loop[], pl21_own_18[], pl21_own_18_loop[],
	pl21_own_19[], pl21_own_19_loop[], pl21_own_20[], pl21_own_20_loop[], pl21_own_49[], pl21_own_49_loop[],
	pl21_unused_07[], pl21_unused_08[], pl21_unused_09[], pl21_own_21[], pl21_own_21_loop[], pl21_own_22[],
	pl21_own_22_loop[], pl21_own_23[], pl21_own_23_loop[], pl21_own_03[], pl21_own_03_loop[], pl21_own_30[],
	pl21_own_30_loop[], pl21_own_31[], pl21_own_31_loop[], pl21_own_32[], pl21_own_32_loop[], pl21_own_33[],
	pl21_own_33_loop[], pl21_own_26[], pl21_own_26_loop[], pl21_ef_00[], pl21_ef_02[], pl21_ef_03[],
	pl21_ef_04[], pl21_shot_00[], pl21_shot_00_loop[], pl21_shot_01[], pl21_shot_01_loop[], pl21_shot_02[],
	pl21_shot_02_loop[], pl21_shot_06[], pl21_shot_06_loop[], pl21_shot_03[], pl21_shot_03_loop[],
	pl21_shot_04[], pl21_shot_04_loop[], pl21_shot_05[], pl21_shot_05_loop[], pl21_shot_07[], pl21_shot_08[],
	pl21_shot_09[], pl21_shot_10[];
extern const Sint32 *const pl21_unk_04[], *const pl21_nml_tbl[], *const pl21_atck_tbl[], *const pl21_own_tbl[],
	*const pl21_dm_tbl[], *const pl21_ef_tbl[], *const pl21_shot_tbl[];
extern const Sint32 *const *const pl21_grp_tbl[];
extern const void *const pl21_char_head[];

const void *const pl21_char_head[] = {
	pl21_grp_tbl, pl21_unk_04, pl21_shot_tbl, pl21_ef_tbl,
};

const Sint32 *const pl21_unk_04[] = {
	pl21_own_00, 0,
};

const Sint32 *const *const pl21_grp_tbl[] = {
	pl21_nml_tbl, pl21_dm_tbl, pl21_own_tbl, pl21_atck_tbl, pl21_nml_tbl, pl21_dm_tbl,
	pl21_own_tbl, pl21_atck_tbl, pl21_nml_tbl, pl21_dm_tbl, pl21_own_tbl, pl21_atck_tbl,
};

const Sint32 *const pl21_nml_tbl[] = {
	pl21_nml_00, pl21_nml_01, pl21_nml_02, pl21_nml_03, pl21_nml_04, pl21_nml_05,
	pl21_nml_06, pl21_nml_07, pl21_nml_08, pl21_nml_09, pl21_nml_10, pl21_nml_11,
	pl21_nml_12, pl21_nml_13, pl21_nml_14, pl21_nml_15, pl21_nml_16, pl21_nml_17,
	pl21_nml_18, pl21_nml_19, pl21_nml_20, pl21_nml_21, pl21_nml_22, pl21_nml_23,
	pl21_nml_24, pl21_nml_25, pl21_nml_26, pl21_nml_27, pl21_nml_28, pl21_nml_29,
	pl21_nml_30, pl21_nml_30, pl21_nml_32, pl21_nml_33, pl21_nml_34, pl21_nml_35,
	pl21_nml_36, pl21_nml_37, pl21_nml_38, pl21_nml_39, pl21_nml_40, pl21_nml_02,
	pl21_nml_42, pl21_nml_42, pl21_nml_44, pl21_nml_45, pl21_nml_46, pl21_nml_47,
	pl21_nml_48, pl21_nml_45, pl21_nml_38, pl21_nml_51, pl21_nml_52, pl21_nml_52,
	pl21_nml_54, pl21_nml_55, pl21_nml_56, pl21_nml_56, pl21_nml_38, pl21_nml_38,
	pl21_nml_00, pl21_nml_00, pl21_nml_00, pl21_nml_00, pl21_nml_64, 0,
};

const Sint32 *const pl21_atck_tbl[] = {
	pl21_atck_00, pl21_atck_00, pl21_atck_02, pl21_atck_03, pl21_atck_04, pl21_atck_05,
	pl21_atck_06, pl21_atck_06, pl21_atck_08, pl21_atck_09, pl21_atck_10, pl21_atck_11,
	pl21_atck_12, pl21_atck_13, pl21_atck_14, pl21_atck_15, pl21_atck_16, pl21_atck_17,
	pl21_atck_18, pl21_atck_19, pl21_atck_00, pl21_atck_00, pl21_atck_02, pl21_atck_02,
	pl21_atck_03, pl21_atck_03, pl21_atck_04, pl21_atck_04, pl21_atck_05, pl21_atck_05,
	pl21_atck_06, pl21_atck_06, pl21_atck_08, pl21_atck_09, pl21_atck_34, pl21_atck_10,
	pl21_atck_36, pl21_atck_11, pl21_atck_12, pl21_atck_39, pl21_atck_13, pl21_atck_14,
	pl21_atck_42, pl21_atck_15, pl21_atck_16, pl21_atck_45, pl21_atck_17, pl21_atck_18,
	pl21_atck_48, pl21_atck_19, 0,
};

const Sint32 *const pl21_own_tbl[] = {
	pl21_own_00, pl21_own_01, pl21_own_02, pl21_own_03, pl21_own_04, pl21_own_05,
	pl21_own_06, pl21_own_07, pl21_own_07, pl21_own_07, pl21_own_10, pl21_own_11,
	pl21_own_12, pl21_own_13, pl21_own_14, pl21_own_15, pl21_own_16, pl21_own_17,
	pl21_own_18, pl21_own_19, pl21_own_20, pl21_own_21, pl21_own_22, pl21_own_23,
	pl21_nml_00, pl21_nml_00, pl21_own_26, pl21_own_27, pl21_own_28, pl21_own_29,
	pl21_own_30, pl21_own_31, pl21_own_32, pl21_own_33, pl21_own_34, pl21_own_35,
	pl21_own_36, pl21_own_37, pl21_own_38, pl21_own_39, pl21_own_40, pl21_own_41,
	pl21_own_42, pl21_own_43, pl21_own_42, pl21_own_43, pl21_own_42, pl21_own_43,
	pl21_own_48, pl21_own_49, 0,
};

const Sint32 *const pl21_dm_tbl[] = {
	pl21_dm_00, pl21_dm_01, pl21_dm_02, pl21_dm_03, pl21_dm_04, pl21_dm_05,
	pl21_dm_06, pl21_dm_07, pl21_dm_08, pl21_dm_09, pl21_nml_21, pl21_nml_22,
	pl21_nml_23, pl21_nml_24, pl21_nml_25, pl21_nml_26, pl21_nml_27, pl21_nml_28,
	pl21_nml_29, pl21_dm_19, pl21_dm_20, pl21_dm_21, pl21_dm_22, pl21_dm_23,
	pl21_dm_24, pl21_dm_25, pl21_dm_26, pl21_dm_27, pl21_dm_19, pl21_dm_21,
	pl21_nml_30, pl21_nml_30, pl21_dm_32, pl21_dm_33, pl21_dm_34, pl21_nml_00,
	pl21_dm_36, pl21_dm_37, pl21_dm_38, pl21_dm_39, pl21_dm_40, pl21_dm_41,
	pl21_dm_42, pl21_nml_52, pl21_dm_44, pl21_dm_45, pl21_dm_46, pl21_dm_47,
	pl21_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 38: pl21_spd1, pl_dash_ism1; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl21_nml_38[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_00 ),
};

/* nml 0: pl21_win0, pl21_appear2, vs09_appear2, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl21_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,     0,     -1,   1,    0,   0,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     1,     -1,   1,    0,   0,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     2,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     3,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     4,     -1,   1,    0,   0,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     5,     -1,   1,    0,   0,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     6,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl21_nml_01[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl21_nml_02[] = {
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    11,     -1,   1,    0,   2,     0,   0,     0,  13,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   2,     0,   0,     0,  36,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    13,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    15,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl21_nml_03[] = {
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    15,     -1,   1,    0,   2,     0,   0,     0,  72,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   2,     0,   0,     0, 103,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    13,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    11,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl21_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl21_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl21_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    17,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    18,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     0,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl21_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    19,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    20,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    21,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl21_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl21_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl21_nml_18[] = {
	CG_FRAME(     8,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    23,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl21_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_51 ),
};

const Sint32 pl21_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_unused_00 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl21_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    23,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl21_nml_20[] = {
	CG_FRAME(     4,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    23,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_20_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl21_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,    60,     -1,  14,    0,   3,     0,   0,     0,  21,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    62,     -1,  14,    0,   3,     0,   0,     0,  21,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    63,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    64, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    65,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_37 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl21_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    38,     -1,   1,    0,   2,     0,   0,     1,  13,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl21_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   2,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl21_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    39,     -1,   1,    0,   2,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    38,     -1,   1,    0,   2,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    38,     -1,   1,    0,   2,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl21_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    46,     -1,   2,    0,   2,     0,   0,     2,   9,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl21_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    47,     -1,   2,    0,   2,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl21_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    47,     -1,   2,    0,   2,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    46,     -1,   2,    0,   2,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    46,     -1,   2,    0,   2,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_26_loop ),
};

const Sint32 pl21_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,    51,     -1,   3,    0,   2,     0,   0,     3,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    52,     -1,   3,    0,   2,     0,   0,     3,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl21_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,    52,     -1,   3,    0,   2,     0,   0,     3,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    51,     -1,   3,    0,   2,     0,   0,     3,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,   3,    0,   2,     0,   0,     3,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_29_loop ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl21_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_30_loop ),
};

/* nml 36: pl21_appear0 */
const Sint32 pl21_nml_36[] = {
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_36_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_36_loop ),
};

/* nml 64: vs09_appear0 */
const Sint32 pl21_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_64_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_64_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl21_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl21_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_00 ),
};

/* nml 44: pl21_win2 (44 + no) */
const Sint32 pl21_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,    77, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_44_loop ),
};

const Sint32 pl21_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,    66, 0x303b,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_45_loop ),
};

const Sint32 pl21_nml_46[] = {
	CG_FRAME(     8,          0,    0,    0,    72, 0x3014,   1,    0,   3,     0,   0,     0,   9,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_46_loop ),
};

const Sint32 pl21_nml_47[] = {
	CG_FRAME(     8,          0,    0,    0,    81, 0x303c,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_47_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_47_loop ),
};

const Sint32 pl21_nml_48[] = {
	CG_FRAME(     8,          0,    0,    0,    72, 0x3015,   1,    0,   3,     0,   0,     0,   9,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_nml_48_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_48_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl21_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl21_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   0,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl21_unused_01 ),
};

const Sint32 pl21_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,    77, 0x3011,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_42_loop[] = {
	CG_FRAME(     4,          0,    0,    1,    79,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_42_loop ),
};

const Sint32 pl21_own_43[] = {
	CG_FRAME(     4,          0,    0,    0,   130, 0x3007,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_43_loop[] = {
	CG_FRAME(     4,          0,    0,    1,    70,     -1,  68,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    71,     -1,  68,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_43_loop ),
};

/* own 27: pl21_sp60, pl21_nage2 */
const Sint32 pl21_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,    77, 0x3011,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,  19,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_27_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_27_loop ),
};

/* own 28: pl21_sp60, pl21_nage2 */
const Sint32 pl21_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   130, 0x3007,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   2,    0,  20,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    70,     -1,  68,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    71,     -1,  68,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_28_loop ),
};

/* own 29: pl21_sp30 */
const Sint32 pl21_own_29[] = {
	CG_FRAME(     4,          0,    0,    1,   151, 0x3006,   3,    0,  23,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    57,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    58,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_29_loop ),
};

const Sint32 pl21_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,    77, 0x3011,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,  29,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,   89,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_35_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_35_loop ),
};

const Sint32 pl21_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   130, 0x3007,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   2,    0,  30,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,  68,   90,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_36_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    71,     -1,  68,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    70,     -1,  68,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_36_loop ),
};

const Sint32 pl21_own_37[] = {
	CG_FRAME(     4,          0,    0,    1,   151, 0x3011,   3,    0,  22,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    57,     -1,   3,   91,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_37_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    58,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    57,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_37_loop ),
};

const Sint32 pl21_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,  31,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,   89,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_48_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_48_loop ),
};

const Sint32 pl21_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   208,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   209,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   210,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   211,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   212,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   213,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,     1,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,     2,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,     3,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   230,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   231,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   232,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   233,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   232,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   233,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   232,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   232,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   234,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   235,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   220,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   221,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   221,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_00 ),
};

const Sint32 pl21_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   205,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,  20,    0,   2,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
};

const Sint32 pl21_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_NEXT( pl21_dm_01_loop ),
};

const Sint32 pl21_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,  20,    0,   2,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
};

const Sint32 pl21_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_NEXT( pl21_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl21_dm_03[] = {
	CG_FRAME(     4,          0,    0,    0,   207,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   208,     -1,  21,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl21_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,  19,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_NEXT( pl21_dm_03_loop ),
};

const Sint32 pl21_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   209,     -1,  22,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,  23,    0,   2,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
};

const Sint32 pl21_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,  22,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_NEXT( pl21_dm_04_loop ),
};

const Sint32 pl21_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  23,    0,   2,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,  23,    0,   2,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl21_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,  22,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_NEXT( pl21_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl21_dm_06[] = {
	CG_FRAME(     4,          0,    0,    0,   211,     -1,  23,    0,   2,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   212,     -1,  24,    0,   2,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl21_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,  22,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_NEXT( pl21_dm_06_loop ),
};

const Sint32 pl21_dm_07[] = {
	CG_FRAME(     4,          0,    0,    0,   214,     -1,  25,    0,   2,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
};

const Sint32 pl21_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   214,     -1,  25,    0,   2,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_NEXT( pl21_dm_07_loop ),
};

const Sint32 pl21_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   214,     -1,  25,    0,   2,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   215,     -1,  26,    0,   2,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
};

const Sint32 pl21_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   214,     -1,  25,    0,   2,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_NEXT( pl21_dm_08_loop ),
};

const Sint32 pl21_dm_09[] = {
	CG_FRAME(     4,          0,    0,    0,   215,     -1,  26,    0,   2,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   216,     -1,  27,    0,   2,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

const Sint32 pl21_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   214,     -1,  28,    0,   2,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_NEXT( pl21_dm_09_loop ),
};

const Sint32 pl21_dm_34[] = {
	CG_FRAME(     4,          0,    0,    0,   212,     -1,  24,    0,   2,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,  21,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl21_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   230,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   231,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_NEXT( pl21_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl21_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   232,     -1,   6,    0,   2,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
	CG_NEXT( pl21_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl21_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   233,     -1,   6,    0,   2,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
	CG_NEXT( pl21_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl21_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   8,    0,   2,     0,   0,    -1,   0,     40,     0,     13,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl21_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   235,     -1,   8,    0,   2,     0,   0,    -1,   0,     40,     0,     13,    0,     0 ),
	CG_NEXT( pl21_dm_27 ),
};

const Sint32 pl21_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   213,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_32_loop ),
};

const Sint32 pl21_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl21_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   226,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl21_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl21_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,  13,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    38,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl21_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    48,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    49,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    50,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   3,    0,  28,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    54,     -1,   3,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    55,     -1,   3,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_45_loop ),
};

const Sint32 pl21_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   220,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   232,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl21_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   235,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl21_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl21_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl21_dm_38[] = {
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl21_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   226,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl21_dm_40[] = {
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl21_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   228,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl21_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   229,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl21_dm_42 ),
};

const Sint32 pl21_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   230,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    24,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    22,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,   7,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl21_dm_26[] = {
	CG_FRAME(    14,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl21_dm_25[] = {
	CG_FRAME(     8,          0,    0,    0,   102,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_25_loop ),
};

const Sint32 pl21_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   104, 0x1120,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   105,     -1,  32,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   104,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_00_loop ),
};

const Sint32 pl21_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   178, 0x1221,   1,    0,   4,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   109,     -1,  33,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   115,     -1,  33,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_02_loop ),
};

const Sint32 pl21_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,  14,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   111, 0x1221,  33,    0,   5,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   112,     -1,  34,    3,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   113,     -1,  34,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   114,     -1,  34,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_03_loop ),
};

const Sint32 pl21_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   1,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   118,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   119, 0x1123,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,  35,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,  33,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_04_loop ),
};

const Sint32 pl21_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  33,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118, 0x1123,  33,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,  70,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   121,     -1,  37,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,  37,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   119,     -1,  37,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,  33,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_05_loop ),
};

const Sint32 pl21_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  33,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   122,     -1,  38,    0,  15,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   123, 0x1224,  38,    0,   5,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   124,     -1,  38,    8,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   124,     -1,  38,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   125,     -1,  38,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,  38,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     1,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_06_loop ),
};

const Sint32 pl21_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   128, 0x1120,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   129,     -1,  39,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   128,     -1,  39,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_08_loop ),
};

const Sint32 pl21_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   130,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   131, 0x1221,   2,    0,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,  39,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   131,     -1,  39,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_09_loop ),
};

const Sint32 pl21_atck_34[] = {
	CG_FRAME(     5,          0,    0,    0,   134,     -1,   2,    0,   5,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   135, 0x1221,  40,    0,   0,     0,   0,     0,   9,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   135,     -1,  40,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   136,     -1,  41,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   136,     -1,  41,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   136,     -1,  41,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   135,     -1,  40,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   134,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_34_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_34_loop ),
};

const Sint32 pl21_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   138, 0x1123,  42,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,  43,   13,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,  43,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   137,     -1,  42,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_10_loop ),
};

const Sint32 pl21_atck_36[] = {
	CG_FRAME(     3,          0,    0,    0,   137,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138, 0x1224,  44,    0,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139,     -1,  45,   14,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   138,     -1,  46,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_36_loop ),
};

const Sint32 pl21_atck_11[] = {
	CG_FRAME(     5,          0,    0,    0,   140, 0x1224,  44,    0,   5,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   141,     -1,  47,   15,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   142,     -1,  48,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   143,     -1,  42,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,    19,     -1,   2,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_11_loop ),
};

/* atck 12: pl21_jatck_set */
const Sint32 pl21_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   144, 0x1120,  71,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   145,     -1,  49,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_12_loop ),
};

const Sint32 pl21_atck_39[] = {
	CG_FRAME(     2,          0,    0,    0,   144,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147, 0x1221,  71,    0,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   146,     -1,  50,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_39_loop ),
};

/* atck 13: pl21_jatck_set */
const Sint32 pl21_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   144,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   148, 0x1221,  71,    0,   5,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   149,     -1,  51,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_13_loop ),
};

/* atck 14: pl21_jatck_set */
const Sint32 pl21_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   151,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   152, 0x1123,  71,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   150,     -1,  52,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   152,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_14_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_14_loop ),
};

const Sint32 pl21_atck_42[] = {
	CG_FRAME(     3,          0,    0,    0,   151,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   152, 0x1224,  52,    0,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,  52,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   152,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_42_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_42_loop ),
};

/* atck 15: pl21_jatck_set */
const Sint32 pl21_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   151,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154, 0x1224,  71,    0,   5,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,  53,   21,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   154,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_15_loop ),
};

/* atck 16: pl21_jatck_set */
const Sint32 pl21_atck_16[] = {
	CG_FRAME(     3,          0,    0,    0,   144, 0x1120,  71,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   145,     -1,  49,   22,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_16_loop ),
};

const Sint32 pl21_atck_45[] = {
	CG_FRAME(     2,          0,    0,    0,   144,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147, 0x1221,  71,    0,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   146,     -1,  50,   23,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_45_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_45_loop ),
};

/* atck 17: pl21_jatck_set */
const Sint32 pl21_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   144,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,  71,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   148, 0x1221,  71,    0,   5,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   149,     -1,  51,   24,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   144,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_17_loop ),
};

/* atck 18: pl21_jatck_set */
const Sint32 pl21_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   151,     -1,  71,    0,   0,    16,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   152, 0x1123,  71,    0,   3,    16,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   150,     -1,  52,   25,   0,    16,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   152,     -1,  71,    0,   2,    16,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_18_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,    16,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_18_loop ),
};

const Sint32 pl21_atck_48[] = {
	CG_FRAME(     3,          0,    0,    0,   151,     -1,  71,    0,   0,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   152, 0x1224,  52,    0,   4,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   153,     -1,  52,   26,   0,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153,     -1,  52,   27,   0,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   152,     -1,  71,    0,   2,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_48_loop ),
};

/* atck 19: pl21_jatck_set */
const Sint32 pl21_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   151,     -1,  71,    0,   0,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154, 0x1224,  71,    0,   5,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,  53,   28,   0,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   154,     -1,  71,    0,   2,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,  71,    0,   2,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl21_atck_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    22,     -1,  71,    0,   2,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl21_atck_19_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl21_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    32,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    28,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    29,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    30,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl21_catch1 */
const Sint32 pl21_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,    31,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    32,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl21_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    37,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    33,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    35,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl21_catch1 */
const Sint32 pl21_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    37,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl21_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl21_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl21_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl21_nml_56[] = {
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   3,    0,   8,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,  69,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    98,     -1,   3,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* dm 47: dm_kuzure */
const Sint32 pl21_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   244,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   245, 0x1341,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   247,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   253,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   102,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl21_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   244,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   245, 0x1341,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   247,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl21_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   253,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl21_dm_48_loop ),
};

/* own 0: pl21_nage0 */
const Sint32 pl21_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   117,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   167, 0x300c,  18,    0,   2,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,  18,    0,  16,     0,   0,     0,  99,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   170,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   170,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
};

const Sint32 pl21_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   170,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_00_loop ),
};

const Sint32 pl21_own_38[] = {
	CG_FRAME(    15,          0,    0,    0,   200,     -1,  18,    0,   2,     0,   0,     0,   0,    208,    27,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   201,     -1,  18,    0,   2,     0,   0,     0,   0,    208,    28,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,  18,    0,   2,     0,   0,     0,   0,    208,    29,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   203,     -1,  18,    0,  35,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   204, 0x300d,  18,    0,   2,     0,   0,     0,   0,    208,    31,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   204,     -1,  18,    0,   2,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
};

const Sint32 pl21_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   204,     -1,  18,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_38_loop ),
};

const Sint32 pl21_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,   191,     -1,   1,    0,   2,     0,   0,     1,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   2,     0,   0,     1,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   1,    0,   2,     0,   0,     1,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   193,     -1,   1,    0,   2,     0,   0,     1,   0,    208,     0,      0,    0,     0 ),
	0x00002c9c,
};

const Sint32 pl21_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   2,    0,   2,     0,   0,     2,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   195,     -1,   2,    0,   2,     0,   0,     2,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   196,     -1,   2,    0,   2,     0,   0,     2,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   196,     -1,   2,    0,   2,     0,   0,     2,   0,    208,     0,      0,    0,     0 ),
	0x00002cf0,
};

const Sint32 pl21_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(    12,          0,    0,    0,   197,     -1,   3,    0,   2,     0,   0,     3,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   198,     -1,   3,    0,   2,     0,   0,     3,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   199,     -1,   3,    0,   2,     0,   0,     3,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   199,     -1,   3,    0,   2,     0,   0,     3,   0,    208,     0,      0,    0,     0 ),
	0x00002d44,
};

const Sint32 pl21_own_10[] = {
	CG_FRAME(     4,          0,    0,    1,   178,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   184,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   186, 0x301a,  71,   40,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_10_loop ),
};

const Sint32 pl21_own_11[] = {
	CG_FRAME(     5,          0,    0,    1,   178,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   184,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186, 0x301a,  71,   41,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188, 0x301a,  54,   42,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,  54,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_11_loop ),
};

const Sint32 pl21_own_12[] = {
	CG_FRAME(     6,          0,    0,    1,   178,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   184,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186, 0x301a,  71,   43,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   188, 0x301a,  54,   44,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184, 0x300a,  71,    0,  14,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,  54,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  54,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_12_loop ),
};

const Sint32 pl21_own_39[] = {
	CG_FRAME(    13,          0,    0,    0,   185,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   186, 0x301a,  71,   40,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_unused_00 ),
};

const Sint32 pl21_own_40[] = {
	CG_FRAME(     3,          0,    0,    0,   185,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186, 0x301a,  71,   41,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188, 0x301a,  54,   42,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,  54,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_unused_00 ),
};

const Sint32 pl21_own_41[] = {
	CG_FRAME(     7,          0,    0,    0,   185,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185, 0x1024,  71,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186, 0x301a,  71,   43,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   188, 0x301a,  54,   44,  11,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1024,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184, 0x300a,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  54,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,  54,   45,  15,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  54,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   184,     -1,  71,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_unused_00 ),
};

const Sint32 pl21_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   7,    0,  17,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   147,     -1,   7,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	0x000031c0,
};

const Sint32 pl21_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   127,     -1,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   127,     -1,  18,    0,  17,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,    56,     -1,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	0x00003200,
};

const Sint32 pl21_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   1,    0,   9,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173, 0x3018,   1,    0,   9,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   174,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   174, 0x3028,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   177,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_07_loop ),
};

const Sint32 pl21_own_04[] = {
	CG_FRAME(     5,          0,    0,    1,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x3019,   1,   31,  10,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,  56,   32,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  56,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_04_loop ),
};

const Sint32 pl21_own_05[] = {
	CG_FRAME(     5,          0,    0,    1,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x3019,   1,   34,  10,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,  56,   35,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   180,     -1,  56,   36,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_05_loop ),
};

const Sint32 pl21_own_06[] = {
	CG_FRAME(     5,          0,    0,    1,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x3019,   1,   37,  10,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,  56,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   180,     -1,  56,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_06_loop ),
};

const Sint32 pl21_own_01[] = {
	CG_FRAME(    16,          0,    0,    1,   117,     -1,  18,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,   6,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,   30,  15,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_01_loop ),
};

const Sint32 pl21_own_02[] = {
	CG_FRAME(    16,          0,    0,    1,   117,     -1,  18,    0,   6,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   104,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    19,     -1,  58,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,  42,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   142,     -1,  48,    0,   6,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,  48,   29,   7,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_02_loop ),
};

/* own 13: pl21_sp50 (13 + atck_level) */
const Sint32 pl21_own_13[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,  18,    0,  17,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   178, 0x301d,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179, 0x1021,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,  33,   46,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  59,   47,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   178, 0x1021,  33,    0,  10,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x301e,  33,   48,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   180,     -1,  59,   49,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_13_loop ),
};

const Sint32 pl21_own_14[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,  18,    0,  17,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   178, 0x301d,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179, 0x1021,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,  33,   50,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  59,   51,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   178, 0x1021,  33,    0,  10,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x301e,  33,   52,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   180,     -1,  59,   53,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    21,          0,    0,    0,   180,     -1,  59,   54,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_14_loop ),
};

const Sint32 pl21_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,  18,    0,  17,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   178, 0x301d,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179, 0x1021,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,  33,   55,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,  59,   56,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,  59,   57,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,  57,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   178, 0x1021,  33,    0,  10,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   179, 0x301e,  33,   58,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   180,     -1,  59,   59,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    21,          0,    0,    0,   180,     -1,  59,   60,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_15_loop ),
};

/* own 16: pl21_sp22, pl21_spa1 */
const Sint32 pl21_own_16[] = {
	CG_FRAME(     2,          0,    0,    2,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,     9,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_16_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    10,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_16_loop ),
};

/* own 17: pl21_sp40 */
const Sint32 pl21_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   171, 0x301b,  18,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   171,     -1,  18,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   1,    0,   9,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173, 0x301c,   1,    0,   9,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   174,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   174, 0x3029,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   177,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,  55,    0,  27,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_17_loop ),
};

/* own 18: pl21_sp80 */
const Sint32 pl21_own_18[] = {
	CG_FRAME(     6,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,    86,     -1,  61,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_18_loop ),
};

/* own 19: pl21_sp80 */
const Sint32 pl21_own_19[] = {
	CG_FRAME(     6,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,    88,     -1,  62,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    87,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  62,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_19_loop ),
};

/* own 20: pl21_sp81 */
const Sint32 pl21_own_20[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78, 0x3012,   1,    0,  25,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_20_loop ),
};

/* own 49: pl21_sp81 */
const Sint32 pl21_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78, 0x3010,   1,    0,  25,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_49_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_49_loop ),
};

const Sint32 pl21_unused_07[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,     0,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    20,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  18,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    85,     -1,  18,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,  63,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,     0,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    66,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    67,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    67,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	0x00003fb0,
};

const Sint32 pl21_unused_08[] = {	/* nothing reaches it */
	CG_FRAME(     6,          0,    0,    0,     9,     -1,  63,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    85,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    88,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    87,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    86,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    85,     -1,  61,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,  63,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,     0,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    66,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    67,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    67,     -1,  18,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	0x0000411c,
};

const Sint32 pl21_unused_09[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    2,    10,     -1,   2,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     1,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     0,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     2,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     3,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     2,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	0x000041ac,
};

/* own 21: pl21_sp70 (21 + atck_level) */
const Sint32 pl21_own_21[] = {
	CG_FRAME(     3,          0,    0,    0,    39,     -1,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    39, 0x301f,  18,    0,  33,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117, 0x3020,   1,    0,  13,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118, 0x1023,  33,    0,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,  35,   61,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118, 0x1020,  33,    0,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,  32,   62,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   111,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   112, 0x1021,  34,    0,   5,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,  34,   63,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   122,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   123, 0x1024,  38,    0,   5,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   124,     -1,  38,   64,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   179, 0x3021,   1,   65,  34,     0,   0,     0,   5,    232,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  56,   66,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   180,     -1,  56,   66,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_21_loop ),
};

const Sint32 pl21_own_22[] = {
	CG_FRAME(     3,          0,    0,    0,    39,     -1,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    39, 0x301f,  18,    0,  33,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   104, 0x3020,   1,    0,  13,     0,   0,     0, 103,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   104, 0x1020,   1,    0,  13,     0,   0,     0,   1,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   105,     -1,  32,   67,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178, 0x1021,  33,    0,   4,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   109,     -1,  33,   68,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118, 0x1023,  33,    0,   5,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,  37,   69,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,  37,   70,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,  37,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   123, 0x1024,  38,    0,   6,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   124,     -1,  38,   71,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   2,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   138, 0x1023,  42,    0,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,  64,   72,   0,     0,   0,     0, 208,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   138,     -1,  42,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   137,     -1,   2,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   179, 0x3021,   1,   73,  34,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  56,   74,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   180,     -1,  56,   74,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_22_loop ),
};

const Sint32 pl21_own_23[] = {
	CG_FRAME(     3,          0,    0,    0,    39,     -1,  18,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    39, 0x301f,  18,    0,  33,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110, 0x3020,   1,    0,  13,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   111,     -1,  33,    0,   0,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   112, 0x1021,  34,    0,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,  34,   75,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   117,     -1,  33,    0,   0,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118, 0x1023,  33,    0,   5,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,  37,   76,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,  37,   77,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,  37,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128, 0x1020,   2,    0,   4,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  39,   78,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128,     -1,   2,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   130,     -1,   2,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131, 0x1021,  39,    0,   5,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,  39,   79,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131,     -1,  39,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  33,    0,   0,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   122,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   123, 0x1024,  38,    0,   6,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   124,     -1,  38,   80,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   125,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,  38,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   127,     -1,   1,    0,   0,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,  42,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   142, 0x1024,  48,    0,   5,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   141, 0x301a,  48,   81,  11,     0,   0,     0, 208,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   140,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178, 0x1021,   1,    0,   4,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   109, 0x3009,  33,   82,  15,     0,   0,     0,   9,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113, 0x1021,  34,    0,   5,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   112, 0x301a,  34,   83,  11,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,  33,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   110,     -1,   1,    0,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   178, 0x1021,   1,    0,   6,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   179, 0x3021,   1,   84,  34,     0,   0,     0, 168,    232,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,  56,   85,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   180,     -1,  56,   86,   0,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   182,     -1,  57,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   183,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_23_loop ),
};

/* own 3: pl21_spb0 */
const Sint32 pl21_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   130, 0x3010,  30,    0,  18,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   131,     -1,  30,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_03_loop[] = {
	CG_FRAME(     4,          0,    0,    1,    70,     -1,  30,    0,   2,     0,   0,     0, 160,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    71,     -1,  30,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_03_loop ),
};

/* own 30: pl21_spb4 */
const Sint32 pl21_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_30_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  67,    0,   2,     0,   0,     0, 155,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    80,     -1,  67,    0,   2,     0,   0,     0, 145,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_30_loop ),
};

/* own 31: pl21_spb_f0 */
const Sint32 pl21_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   134, 0x3006,   1,    0,  20,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    57,     -1,   3,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_31_loop[] = {
	CG_FRAME(     4,          0,    0,    1,    58,     -1,   3,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    57,     -1,   3,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_31_loop ),
};

/* own 32: pl21_spb_f2 */
const Sint32 pl21_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,   1,    0,   2,     0,   0,     0, 154,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    73, 0x3014,   1,    0,  26,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_32_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    74,     -1,   1,    0,   2,     0,   0,     0, 145,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    73,     -1,   1,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_32_loop ),
};

/* own 33: pl21_spb3 */
const Sint32 pl21_own_33[] = {
	CG_FRAME(     6,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,    86,     -1,  62,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    87,     -1,  62,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    88,     -1,  62,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   2,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_33_loop ),
};

const Sint32 pl21_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,  18,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    1,    0,    72,     -1,  18,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,    73, 0x3014,  18,    0,  26,     0,   0,     0, 154,    232,     0,      0,    0,     0 ),
};

const Sint32 pl21_own_26_loop[] = {
	CG_FRAME(     4,          0,    1,    0,    74,     -1,  18,    0,   2,     0,   0,     0, 127,    232,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,    73,     -1,  18,    0,   2,     0,   0,     0,   0,    232,     0,      0,    0,     0 ),
	CG_NEXT( pl21_own_26_loop ),
};

const Sint32 *const pl21_ef_tbl[] = {
	pl21_ef_00, pl21_ef_00, pl21_ef_02, pl21_ef_03, pl21_ef_04, 0,
};

const Sint32 pl21_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   271,     -1 ),
};

const Sint32 pl21_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   272,     -1 ),
};

const Sint32 pl21_ef_03[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   266,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   269,     -1 ),
	CG_NEXT( pl21_ef_03 ),
};

const Sint32 pl21_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   270,     -1 ),
};

const Sint32 *const pl21_shot_tbl[] = {
	pl21_shot_00, pl21_shot_01, pl21_shot_02, pl21_shot_03, pl21_shot_04, pl21_shot_05,
	pl21_shot_06, pl21_shot_07, pl21_shot_08, pl21_shot_09, pl21_shot_10, 0,
};

const Sint32 pl21_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_00_loop ),
};

const Sint32 pl21_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_01_loop ),
};

const Sint32 pl21_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_02_loop ),
};

const Sint32 pl21_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_06_loop ),
};

const Sint32 pl21_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_03_loop ),
};

const Sint32 pl21_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_04_loop ),
};

const Sint32 pl21_shot_05[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl21_shot_05_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_05_loop ),
};

const Sint32 pl21_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_07 ),
};

const Sint32 pl21_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_08 ),
};

const Sint32 pl21_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_09 ),
};

const Sint32 pl21_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl21_shot_10 ),
};
