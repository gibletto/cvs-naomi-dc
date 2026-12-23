/* Orochi Iori (fighter 31): the animations, PL1F_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl1f_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1f_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1f.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1f_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1f_shot_NN, pl1f_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1f_hit.c)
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

extern const Sint32 pl1f_nml_00[], pl1f_nml_01[], pl1f_nml_02[], pl1f_nml_03[], pl1f_nml_04[], pl1f_nml_05[],
	pl1f_nml_06[], pl1f_nml_06_loop[], pl1f_nml_07[], pl1f_nml_08[], pl1f_nml_09[], pl1f_nml_09_loop[],
	pl1f_nml_10[], pl1f_nml_11[], pl1f_nml_12[], pl1f_nml_12_loop[], pl1f_nml_13[], pl1f_nml_14[],
	pl1f_nml_15[], pl1f_nml_15_loop[], pl1f_nml_16[], pl1f_nml_16_loop[], pl1f_nml_17[], pl1f_nml_17_loop[],
	pl1f_nml_18[], pl1f_nml_51[], pl1f_nml_32[], pl1f_nml_34[], pl1f_nml_37[], pl1f_nml_38[], pl1f_nml_33[],
	pl1f_nml_35[], pl1f_nml_21[], pl1f_nml_22[], pl1f_nml_23[], pl1f_nml_23_loop[], pl1f_nml_24[],
	pl1f_nml_25[], pl1f_nml_26[], pl1f_nml_26_loop[], pl1f_nml_30[], pl1f_nml_30_loop[], pl1f_nml_31[],
	pl1f_nml_31_loop[], pl1f_nml_36[], pl1f_nml_44[], pl1f_nml_44_loop[], pl1f_own_36[], pl1f_nml_42[],
	pl1f_nml_42_loop[], pl1f_dm_00[], pl1f_dm_01[], pl1f_dm_01_loop[], pl1f_dm_02[], pl1f_dm_02_loop[],
	pl1f_dm_03[], pl1f_dm_03_loop[], pl1f_dm_04[], pl1f_dm_04_loop[], pl1f_dm_05[], pl1f_dm_05_loop[],
	pl1f_dm_06[], pl1f_dm_06_loop[], pl1f_dm_07[], pl1f_dm_07_loop[], pl1f_dm_08[], pl1f_dm_08_loop[],
	pl1f_dm_09[], pl1f_dm_09_loop[], pl1f_dm_34[], pl1f_dm_19[], pl1f_dm_19_loop[], pl1f_dm_20[], pl1f_dm_21[],
	pl1f_dm_22[], pl1f_dm_27[], pl1f_dm_32[], pl1f_dm_32_loop[], pl1f_dm_33[], pl1f_dm_33_loop[], pl1f_dm_43[],
	pl1f_dm_44[], pl1f_nml_52[], pl1f_dm_23[], pl1f_dm_23_loop[], pl1f_dm_46[], pl1f_dm_36[], pl1f_dm_37[],
	pl1f_dm_39[], pl1f_dm_41[], pl1f_dm_42[], pl1f_dm_24[], pl1f_dm_26[], pl1f_dm_25[], pl1f_dm_25_loop[],
	pl1f_dm_47[], pl1f_dm_47_loop[], pl1f_dm_48[], pl1f_dm_48_loop[], pl1f_atck_00[], pl1f_atck_01[],
	pl1f_atck_04[], pl1f_atck_05[], pl1f_atck_02[], pl1f_atck_03[], pl1f_atck_06[], pl1f_atck_07[],
	pl1f_atck_08[], pl1f_atck_09[], pl1f_atck_10[], pl1f_atck_11[], pl1f_atck_12[], pl1f_atck_14[],
	pl1f_atck_13[], pl1f_atck_15[], pl1f_atck_15_loop[], pl1f_atck_20[], pl1f_atck_21[], pl1f_nml_39[],
	pl1f_nml_39_loop[], pl1f_nml_40[], pl1f_nml_27[], pl1f_own_00[], pl1f_own_00_loop[], pl1f_own_01[],
	pl1f_own_01_loop[], pl1f_own_02[], pl1f_own_44[], pl1f_own_44_loop[], pl1f_own_45[], pl1f_own_45_loop[],
	pl1f_own_46[], pl1f_own_46_loop[], pl1f_own_03[], pl1f_own_03_loop[], pl1f_own_40[], pl1f_own_40_loop[],
	pl1f_own_41[], pl1f_own_41_loop[], pl1f_own_08[], pl1f_own_50[], pl1f_own_09[], pl1f_own_10[],
	pl1f_own_10_loop[], pl1f_own_37[], pl1f_own_11[], pl1f_own_12[], pl1f_own_13[], pl1f_own_15[],
	pl1f_own_16[], pl1f_own_17[], pl1f_own_18[], pl1f_own_19[], pl1f_own_20[], pl1f_own_21[], pl1f_own_22[],
	pl1f_own_23[], pl1f_own_24[], pl1f_own_26[], pl1f_own_26_loop[], pl1f_own_28[], pl1f_own_30[],
	pl1f_own_32[], pl1f_own_34[], pl1f_own_05[], pl1f_nml_54[], pl1f_nml_55[], pl1f_nml_56[], pl1f_shot_00[],
	pl1f_shot_01[], pl1f_shot_02[], pl1f_shot_03[], pl1f_shot_04[], pl1f_shot_05[], pl1f_ef_00[], pl1f_ef_02[],
	pl1f_ef_03[], pl1f_ef_04[], pl1f_ef_05[], pl1f_ef_06[], pl1f_ef_07[], pl1f_ef_08[], pl1f_ef_09[],
	pl1f_ef_10[], pl1f_ef_11[], pl1f_ef_12[], pl1f_ef_13[];
extern const Sint32 *const pl1f_unk_04[], *const pl1f_nml_tbl[], *const pl1f_own_tbl[], *const pl1f_atck_tbl[],
	*const pl1f_dm_tbl[], *const pl1f_shot_tbl[], *const pl1f_ef_tbl[];
extern const Sint32 *const *const pl1f_grp_tbl[];
extern const void *const pl1f_char_head[];

const void *const pl1f_char_head[] = {
	pl1f_grp_tbl, pl1f_unk_04, pl1f_shot_tbl, pl1f_ef_tbl,
};

const Sint32 *const pl1f_unk_04[] = {
	pl1f_own_05, pl1f_own_05, pl1f_own_09, pl1f_own_34, pl1f_own_34, pl1f_own_10,
	pl1f_own_11, pl1f_own_12, pl1f_own_13, pl1f_own_12, pl1f_own_15, pl1f_own_16,
	pl1f_own_17, pl1f_own_37, pl1f_own_37, pl1f_own_37, 0,
};

const Sint32 *const *const pl1f_grp_tbl[] = {
	pl1f_nml_tbl, pl1f_dm_tbl, pl1f_own_tbl, pl1f_atck_tbl, pl1f_nml_tbl, pl1f_dm_tbl,
	pl1f_own_tbl, pl1f_atck_tbl, pl1f_nml_tbl, pl1f_dm_tbl, pl1f_own_tbl, pl1f_atck_tbl,
};

const Sint32 *const pl1f_nml_tbl[] = {
	pl1f_nml_00, pl1f_nml_01, pl1f_nml_02, pl1f_nml_03, pl1f_nml_04, pl1f_nml_05,
	pl1f_nml_06, pl1f_nml_07, pl1f_nml_08, pl1f_nml_09, pl1f_nml_10, pl1f_nml_11,
	pl1f_nml_12, pl1f_nml_13, pl1f_nml_14, pl1f_nml_15, pl1f_nml_16, pl1f_nml_17,
	pl1f_nml_18, pl1f_nml_18, pl1f_nml_18, pl1f_nml_21, pl1f_nml_22, pl1f_nml_23,
	pl1f_nml_24, pl1f_nml_25, pl1f_nml_26, pl1f_nml_27, pl1f_nml_27, pl1f_nml_27,
	pl1f_nml_30, pl1f_nml_31, pl1f_nml_32, pl1f_nml_33, pl1f_nml_34, pl1f_nml_35,
	pl1f_nml_36, pl1f_nml_37, pl1f_nml_38, pl1f_nml_39, pl1f_nml_40, pl1f_nml_02,
	pl1f_nml_42, pl1f_nml_42, pl1f_nml_44, pl1f_nml_44, pl1f_nml_44, pl1f_nml_44,
	pl1f_nml_44, pl1f_nml_44, pl1f_nml_27, pl1f_nml_51, pl1f_nml_52, pl1f_nml_52,
	pl1f_nml_54, pl1f_nml_55, pl1f_nml_56, pl1f_nml_56, pl1f_nml_27, pl1f_nml_27,
	pl1f_nml_00, pl1f_nml_00, pl1f_nml_00, pl1f_nml_00, 0,
};

const Sint32 *const pl1f_own_tbl[] = {
	pl1f_own_00, pl1f_own_01, pl1f_own_02, pl1f_own_03, pl1f_own_03, pl1f_own_05,
	pl1f_own_05, pl1f_nml_54, pl1f_own_08, pl1f_own_09, pl1f_own_10, pl1f_own_11,
	pl1f_own_12, pl1f_own_13, pl1f_own_12, pl1f_own_15, pl1f_own_16, pl1f_own_17,
	pl1f_own_18, pl1f_own_19, pl1f_own_20, pl1f_own_21, pl1f_own_22, pl1f_own_23,
	pl1f_own_24, pl1f_own_24, pl1f_own_26, pl1f_own_26, pl1f_own_28, pl1f_own_28,
	pl1f_own_30, pl1f_own_30, pl1f_own_32, pl1f_own_32, pl1f_own_34, pl1f_own_34,
	pl1f_own_36, pl1f_own_37, pl1f_own_37, pl1f_own_37, pl1f_own_40, pl1f_own_41,
	pl1f_own_41, pl1f_own_41, pl1f_own_44, pl1f_own_45, pl1f_own_46, pl1f_own_02,
	pl1f_own_02, pl1f_own_02, pl1f_own_50, pl1f_own_32, pl1f_own_50, 0,
};

const Sint32 *const pl1f_atck_tbl[] = {
	pl1f_atck_00, pl1f_atck_01, pl1f_atck_02, pl1f_atck_03, pl1f_atck_04, pl1f_atck_05,
	pl1f_atck_06, pl1f_atck_07, pl1f_atck_08, pl1f_atck_09, pl1f_atck_10, pl1f_atck_11,
	pl1f_atck_12, pl1f_atck_13, pl1f_atck_14, pl1f_atck_15, pl1f_atck_12, pl1f_atck_13,
	pl1f_atck_14, pl1f_atck_15, pl1f_atck_20, pl1f_atck_21, pl1f_nml_00, pl1f_nml_00,
	pl1f_nml_00, pl1f_nml_00, pl1f_nml_00, pl1f_nml_00, pl1f_nml_00, pl1f_nml_00,
	pl1f_nml_00, pl1f_nml_00, 0,
};

const Sint32 *const pl1f_dm_tbl[] = {
	pl1f_dm_00, pl1f_dm_01, pl1f_dm_02, pl1f_dm_03, pl1f_dm_04, pl1f_dm_05,
	pl1f_dm_06, pl1f_dm_07, pl1f_dm_08, pl1f_dm_09, pl1f_nml_21, pl1f_nml_22,
	pl1f_nml_23, pl1f_nml_24, pl1f_nml_25, pl1f_nml_26, pl1f_nml_27, pl1f_nml_27,
	pl1f_nml_27, pl1f_dm_19, pl1f_dm_20, pl1f_dm_21, pl1f_dm_22, pl1f_dm_23,
	pl1f_dm_24, pl1f_dm_25, pl1f_dm_26, pl1f_dm_27, pl1f_dm_19, pl1f_dm_21,
	pl1f_nml_30, pl1f_nml_31, pl1f_dm_32, pl1f_dm_33, pl1f_dm_34, pl1f_nml_00,
	pl1f_dm_36, pl1f_dm_37, pl1f_dm_37, pl1f_dm_39, pl1f_dm_39, pl1f_dm_41,
	pl1f_dm_42, pl1f_dm_43, pl1f_dm_44, pl1f_nml_00, pl1f_dm_46, pl1f_dm_47,
	pl1f_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1f_win0, pl1f_appear2, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl1f_nml_00[] = {
	CG_FRAME(     9,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   1,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1f_nml_01[] = {
	CG_FRAME(    12,          0,    0,    0,   215,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   216,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   217,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   218,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   2,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1f_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,  14,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,  12,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1f_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0, 113,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0, 108,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1f_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   215,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   341,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1f_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   335,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   215,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1f_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   350,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   351,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   196,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1f_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   359,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   360,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   215,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1f_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl1f_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1f_nml_18[] = {
	CG_FRAME(     7,          0,    0,    0,   318,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   319,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   320,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   321,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1f_nml_51[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   329,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1f_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   478,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,  32,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl1f_dash1, pl1f_catch1, pl1f_catch2 */
const Sint32 pl1f_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1f_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   400,     -1,  14,    0,   3,     0,   0,     0,  22,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   403,     -1,  14,    0,   3,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   405,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_37 ),
};

/* nml 38: pl1f_run1, pl1f_spd1, pl_dash_ism1 */
const Sint32 pl1f_nml_38[] = {
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1f_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0, 122,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl1f_dash2, pl1f_catch1, pl1f_catch2 */
const Sint32 pl1f_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1f_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1f_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     1, 148,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     1, 156,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1f_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1f_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   371,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1f_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   372,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1f_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   372,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   371,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   371,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1f_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   478,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  12,    0,   3,     0,   0,     0,  30,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl1f_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   503,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  13,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   509,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   510,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   503,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_31_loop ),
};

/* nml 36: pl1f_appear0 */
const Sint32 pl1f_nml_36[] = {
	CG_FRAME(    16,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0, 150,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0, 150,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0, 150,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   619,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   620,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_44[] = {
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_44_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0, 151,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_44_loop ),
};

/* own 36: pl1f_sp20 */
const Sint32 pl1f_own_36[] = {
	CG_FRAME(     7,          0,    0,    0,   351, 0x3010,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   559,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0, 151,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0, 151,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   563,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1f_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    9,     0 ),
	CG_FRAME(     8,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   10,     0 ),
	CG_FRAME(     8,          0,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   11,     0 ),
	CG_FRAME(     8,          0,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   12,     0 ),
	CG_FRAME(     8,          0,    0,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   13,     0 ),
	CG_FRAME(     8,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   590, 0x1333,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   591,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   592, 0x1333,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   593,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_42_loop ),
};

const Sint32 pl1f_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,  1363,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,  1364,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,  1365,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,  1366,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,  1375,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,  1376,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,  1377,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,  1378,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,  1379,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,  1457,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,  1456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,  1455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,  1454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,  1414,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,  1415,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,  1416,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,  1417,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,  1418,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,  1419,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,  1420,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,  1421,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,  1422,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,  1423,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,  1424,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,  1398,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,  1399,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,  1400,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,  1400,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,  1400,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,  1392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_00 ),
};

const Sint32 pl1f_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,  1363,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1364,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1f_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1363,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_01_loop ),
};

const Sint32 pl1f_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,  1364,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1365,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1364,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1f_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1363,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1f_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,  1365,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1366,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1365,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1364,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1f_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1363,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_03_loop ),
};

const Sint32 pl1f_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,  1375,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1376,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1f_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1375,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1f_dm_04_loop ),
};

const Sint32 pl1f_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,  1376,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1377,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1376,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1f_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1375,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1f_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1f_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,  1377,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1378,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1377,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1376,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1f_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1375,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1f_dm_06_loop ),
};

const Sint32 pl1f_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,  1388,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1389,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1f_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1388,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1f_dm_07_loop ),
};

const Sint32 pl1f_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,  1389,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1390,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1389,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1f_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1388,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1f_dm_08_loop ),
};

const Sint32 pl1f_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,  1390,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1391,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1390,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1389,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1f_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1388,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1f_dm_09_loop ),
};

const Sint32 pl1f_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,  1377,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1f_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,  1415,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1f_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1416,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1f_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1f_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1419,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1f_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1f_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1420,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1f_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1f_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,  1421,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1422,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1423,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1f_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,  1424,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1f_dm_27 ),
};

const Sint32 pl1f_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,  1379,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1379,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_32_loop ),
};

const Sint32 pl1f_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,  1377,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1457,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1456,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1455,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1454,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1457,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1456,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1455,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1454,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1416,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1f_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1417,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1f_dm_33_loop ),
};

/* dm 43: pl_dm10 */
const Sint32 pl1f_dm_43[] = {
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   525,     -1,   1,    0,   3,     0,   0,     0,  24,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1f_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   2,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   540,     -1,   2,    0,   3,     0,   0,     0,  14,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   536,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   537,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   538,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   539,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl1f_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   5,     0,   0,     0,  23,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   525,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,  1398,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1399,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1400,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_23_loop ),
};

const Sint32 pl1f_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,  1392,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1422,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1423,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1f_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,  1414,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1f_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,  1415,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1f_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,  1416,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1f_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,  1417,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1f_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1418,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1f_dm_42 ),
};

const Sint32 pl1f_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,  1415,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1416,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1431,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1432,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1433,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   327,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1f_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,  1442,     -1,   1,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1442,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1443,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,  1444,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,  1445,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1f_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   863,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   865,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   342,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1f_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,  1363,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1469,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1470,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1471,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1472,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1474,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1420,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1421, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1422,     -1,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1423,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1424,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   863,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   865,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   342,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1f_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,  1363,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1469,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1470,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1471,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1472,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1474,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1420,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1421, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1422,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1423,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1f_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1424,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_dm_48_loop ),
};

const Sint32 pl1f_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   638, 0x1120,  66,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   639,     -1,  66,    1,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   640,     -1,  66,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   638,     -1,  66,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   712, 0x1120,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   713,     -1,  67,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   714,     -1,  67,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   715,     -1,  67,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   716,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   673, 0x1123,  32,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   674,     -1,  33,    3,   4,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   675,     -1,  33,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   753,     -1,  34,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   754, 0x1123,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   755,     -1,  34,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,  34,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   757,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   758,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   656, 0x1221,  29,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   657,     -1,  29,    5,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   658,     -1,  68,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   659,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   660,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   661,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   662,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 3: pl1f_nml_p00 */
const Sint32 pl1f_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735, 0x1221,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   736,     -1,  30,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   737,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   738,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   739,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   740,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   694,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   695, 0x1224,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   696,     -1,  51,   31,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   698,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   700,     -1,  52,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   701,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   772,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   773,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   774, 0x1224,  35,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   775,     -1,  36,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   776,     -1,  36,    9,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,  35,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   351,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl1f_sit_p00 */
const Sint32 pl1f_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   790, 0x1120,  65,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   791,     -1,  70,   10,   4,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   792,     -1,  70,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   793,     -1,  65,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   360,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl1f_sit_p00 */
const Sint32 pl1f_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   810,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   811, 0x1221,  37,    0,   0,     0,   0,     0, 162,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   812,     -1,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   813,     -1,  38,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   814,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   815,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   816,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   817,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl1f_sit_k00 */
const Sint32 pl1f_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   828, 0x1123,  40,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   829,     -1,  40,   12,   4,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   830,     -1,  40,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   831,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   832,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   360,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl1f_sit_k00 */
const Sint32 pl1f_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   855,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   856,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   857, 0x1224,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   858,     -1,  41,   13,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   859,     -1,  41,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   860,     -1,  42,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   861, 0x1333,  43,    0,   3,     0,   0,     0, 168,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   862,     -1,  43,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   863,     -1,  43,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   864,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   865,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   360,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1f_jatck_set; atck 16: pl1f_jatck_set */
const Sint32 pl1f_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   874, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   875,     -1,  71,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   876,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   877,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   876,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   877,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   876,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   874,     -1,  71,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

/* atck 14: pl1f_jatck_set; atck 18: pl1f_jatck_set */
const Sint32 pl1f_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   901, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   902,     -1,  45,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   903,     -1,  45,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   904,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   327,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

/* atck 13: pl1f_jatck_set; atck 17: pl1f_jatck_set */
const Sint32 pl1f_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   887,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   888,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   889, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   890,     -1,  44,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   891,     -1,  44,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   892,     -1,  44,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   327,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

/* atck 15: pl1f_jatck_set; atck 19: pl1f_jatck_set */
const Sint32 pl1f_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   919,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   920,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   921, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   922,     -1,  45,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   923,     -1,  45,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1f_atck_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   924,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   925,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_atck_15_loop ),
};

/* atck 20: pl1f_jatck_set */
const Sint32 pl1f_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,  1351, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1352,     -1,  46,   30,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,  1353,     -1,  46,   30,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1354,     -1,  46,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   327,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_51 ),
};

const Sint32 pl1f_atck_21[] = {
	CG_FRAME(     2,          0,    8,    0,  1328,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,  1329,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,  1330,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,  1331,     -1,  47,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,  1332,     -1,  47,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,  1333,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1334,     -1,  48,    0,   0,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1335,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1336, 0x1024,  49,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1337, 0x300a,  50,   29,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1338,     -1,  50,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1339,     -1,  50,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1340,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1341,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,  1342,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    8,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1f_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1f_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1f_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1f_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_nml_00 ),
};

const Sint32 pl1f_own_00[] = {
	CG_FRAME(     2,          0,    0,    1,   952, 0x3019,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   953, 0x1021,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    1,   954,     -1,  72,   22,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   955, 0x3028,  53,   23,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   956,     -1,  53,   24,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   961,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   963,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_00_loop ),
};

const Sint32 pl1f_own_01[] = {
	CG_FRAME(     2,          0,    0,    1,   952, 0x3019,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   953, 0x1021,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   954,     -1,   9,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   955, 0x3028,  54,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   956,     -1,  54,   27,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   961,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   963,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_01_loop ),
};

/* own 2: pl1f_sp03; own 47: pl1f_sp75 (47 + atck_level) */
const Sint32 pl1f_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   964, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 44: pl1f_sp70 (44 + atck_level) */
const Sint32 pl1f_own_44[] = {
	CG_FRAME(     3,          0,    0,    0,   952, 0x300f,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   953,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   953, 0x301b,  54,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   954, 0x1021,  54,   57,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955, 0x133a,  54,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   956,     -1,  55,   58,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   961, 0x1340,  55,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   952, 0x301c,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   953, 0x1021,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  54,   59,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,   -1,   955, 0x133a,  54,   60,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   956, 0x3028,  55,   60,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   961,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   963,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_44_loop ),
};

const Sint32 pl1f_own_45[] = {
	CG_FRAME(     3,          0,    0,    0,   952, 0x300f,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   953,     -1,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   953, 0x301b,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   954, 0x1021,  54,   61,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955, 0x133a,  54,   62,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   956,     -1,  55,   63,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   961, 0x1340,  55,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   952, 0x301c,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   953, 0x1021,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  54,   64,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,   -1,   955, 0x133a,  54,   65,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   956, 0x3028,  55,   66,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   961,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   963,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_45_loop ),
};

const Sint32 pl1f_own_46[] = {
	CG_FRAME(     3,          0,    0,    0,   952, 0x300f,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   953,     -1,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   953, 0x301b,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   954, 0x1021,  54,   67,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955, 0x133a,  54,   68,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   956,     -1,  55,   68,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   961, 0x1340,  55,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   952,     -1,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   953, 0x301b,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   954, 0x1021,  54,   69,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955, 0x133a,  54,   70,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   956,     -1,  55,   70,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   961, 0x1340,  55,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   952, 0x301c,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   953, 0x1021,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   954,     -1,  54,   71,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,   -1,   955, 0x133a,  54,   72,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   956, 0x3028,  55,   73,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   957,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   958,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   959,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   960,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   961,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   963,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_46_loop ),
};

const Sint32 pl1f_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   983, 0x3018,  57,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   984,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   985, 0x3029,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    1,   986,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   987,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   988,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   989,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   990,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     5,          0,    0,    0,   991,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_03_loop ),
};

const Sint32 pl1f_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,  1261,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1262,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,  1263,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    0,  1264,     -1,   9,    0,   0,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1263,     -1,   9,    0,   0,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1264,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1263,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_40_loop ),
};

const Sint32 pl1f_own_41[] = {
	CG_FRAME(     5,          0,    0,    0,   983,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   984,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   985,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   986,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   987,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   988,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   989,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   990,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   991,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_41_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_41_loop ),
};

/* own 8: pl1f_sp30 */
const Sint32 pl1f_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,  1137,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,  1138,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,  1154,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 50: pl1f_sp64 (50 + atck_level) */
const Sint32 pl1f_own_50[] = {
	CG_FRAME(    10,          0,    0,    0,  1155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   716,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 9: pl1f_sp31 */
const Sint32 pl1f_own_09[] = {
	CG_FRAME(     5,          0,    0,    0,  1139,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1140,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,  1141,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1142,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1143,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1144,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1145,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1146,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1147,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1148,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1149,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1150,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1151,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1152,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,  1153,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1153,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 10: pl1f_sp60 */
const Sint32 pl1f_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,  1185, 0x3022,   9,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,  1186,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1185,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,  1185,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_10_loop ),
};

/* own 37: pl1f_sp62 (37 + atck_level) */
const Sint32 pl1f_own_37[] = {
	CG_FRAME(     4,          0,    0,    0,   479, 0x1056,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  56,    0,   0,     0,   0,     0,  28,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  56,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   482,     -1,  56,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 11: pl1f_sp63 */
const Sint32 pl1f_own_11[] = {
	CG_FRAME(     8,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 12: pl1f_sp63 (12 + atck_level) */
const Sint32 pl1f_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   638, 0x3023,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   639, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   640,     -1,   1,   46,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   638,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712, 0x1020,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   713,     -1,  28,   47,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714,     -1,  28,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   715,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   656, 0x1021,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  29,   48,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   660,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   661,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   662,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   985,     -1,   1,   49,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   986, 0x1021,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   987,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   988,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   989,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   990,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   991,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  30,   50,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   737,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   738,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   739,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   985,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   986, 0x1021,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   987,     -1,   1,   51,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   988,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   989,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   990,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   991,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  30,   52,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   737,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   738,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   739,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   739,     -1,  31,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   638, 0x3023,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   639, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   640,     -1,   1,   46,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   638,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   712, 0x1020,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   713,     -1,  28,   47,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   715,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   716,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   656, 0x1021,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  29,   48,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   660,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   661,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   662,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   985,     -1,   1,   49,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   986, 0x1021,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   987,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   988,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   989,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   990,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   991,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  30,   50,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   737,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   738,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   739,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   985,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   986, 0x1021,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   987,     -1,   1,   51,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   988,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   989,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   990,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   991,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   735, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   736,     -1,  30,   52,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   737,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   738,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   739,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1085,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1086, 0x1021,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,  1087,     -1,   1,   53,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,  1087,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 15: pl1f_sp64 (15 + atck_level) */
const Sint32 pl1f_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,  1187, 0x3024,   0,    0,   0,     0,   0,     0, 156,    112,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1188,     -1,   0,    0,   0,     0,   0,     0, 147,    112,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,  1189, 0x102d,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1190,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1191,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1192,     -1,   0,    0,   0,     0,   0,     0, 154,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1193,     -1,   0,    0,   0,     0,   0,     0, 147,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1194,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1195,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    27,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,  1196, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1197, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1198,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   351, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_16[] = {
	CG_FRAME(     5,          0,    0,    0,  1088,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1089, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,  1090, 0x102d,  14,    0,   0,     0,   0,     0,   0,    112,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1091,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1092, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1093,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,  1094, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1092, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1093,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,  1094, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1092, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,  1093, 0x3024,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,  1094, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1092,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,  1093, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1094,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,  1095, 0x1053,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1096,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_17[] = {
	CG_FRAME(     6,          0,    0,    0,  1187,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1188,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,  1189, 0x102d,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1190, 0x300b,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1228, 0x1330,   0,    0,   0,     0,   0,     0,   0,    112,    28,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,  1229,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,  1230,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    30,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,  1231,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    31,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1232,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1233,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1234,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1235,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1236,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,  1237, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1238,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1239,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,  1237, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1238,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1239,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,  1237, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1238,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1239,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,  1237, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1238,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1239, 0x3024,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1240,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1241,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1242,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1243,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,  1244, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1245,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,  1246, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,  1246, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1247,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,  1248,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,  1249,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,  1250,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1251,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1252,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,  1252,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 18: pl1f_sp40 (18 + atck_level) */
const Sint32 pl1f_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,  1034, 0x3008,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1035, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1036, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1037,     -1,  61,   33,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1038,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1039,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,  1040,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1041,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,  1034, 0x3008,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1035, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1036, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1037,     -1,  61,   34,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1038,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1039,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,  1040,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1041,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 20: pl1f_sp412 (20 + atck_level) */
const Sint32 pl1f_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,  1034, 0x3009,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1035, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1042, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1043,     -1,  61,   35,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1044,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1045,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,  1046,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1047,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,  1034, 0x3009,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1035, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1042, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,  1043,     -1,  61,   36,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1044,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1045,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,  1046,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1047,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 22: pl1f_sp422 (22 + atck_level) */
const Sint32 pl1f_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,  1048, 0x300a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,  1049, 0x133a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1050, 0x1021,  63,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,  1051,     -1,  64,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,  1048, 0x300a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,  1049, 0x133a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1050, 0x1021,  63,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,  1051,     -1,  64,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 24: pl1f_sp432 (24 + atck_level) */
const Sint32 pl1f_own_24[] = {
	CG_FRAME(     6,          0,    0,    0,  1052, 0x1340,   2,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1053,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1054,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 26: pl1f_sp50 (26 + atck_level) */
const Sint32 pl1f_own_26[] = {
	CG_FRAME(     3,          0,    0,    1,  1034, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1f_own_26_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  14,    0,   0,     0,   0,     0,  22,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401, 0x1336,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   403,     -1,  14,    0,   0,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404, 0x1337,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   405,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_own_26_loop ),
};

/* own 28: pl1f_sp52 (28 + atck_level) */
const Sint32 pl1f_own_28[] = {
	CG_FRAME(    10,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 30: pl1f_sp52 (30 + atck_level) */
const Sint32 pl1f_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,  1085,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1086, 0x1021,  14,    0,   0,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1087,     -1,  14,   39,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1088,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1087,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1086,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1096,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 32: pl1f_sp54 (32 + atck_level) */
const Sint32 pl1f_own_32[] = {
	CG_FRAME(     5,          0,    0,    0,  1088,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1089, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1090,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1091,     -1,  14,   40,   0,     0,   0,     0, 158,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1097,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1097,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1098,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1099,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1095,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1096,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 34: pl1f_sp54 (34 + atck_level) */
const Sint32 pl1f_own_34[] = {
	CG_FRAME(     5,          0,    0,    0,  1088,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1089, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1090, 0x102d,  14,    0,   0,     0,   0,     0,   0,    112,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1091,     -1,  14,    0,   0,     0,   0,     0, 158,    112,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1092, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1093, 0x301c,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,  1094, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,  1092, 0x1053,  14,    0,   0,     0,   0,     0, 158,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,  1093, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1094,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1095,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1096,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 5: pl1f_nage0 */
const Sint32 pl1f_own_05[] = {
	CG_FRAME(     5,          0,    0,    0,  1287,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1288,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1289,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1290,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,  1291, 0x300c,   1,    0,   3,     0,   0,     0,   0,    112,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,  1292,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1294,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1295,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,  1296,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1f_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1f_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl1f_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 *const pl1f_shot_tbl[] = {
	pl1f_shot_00, pl1f_shot_01, pl1f_shot_02, pl1f_shot_03, pl1f_shot_04, pl1f_shot_05,
	0,
};

const Sint32 pl1f_shot_00[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_shot_00 ),
};

const Sint32 pl1f_shot_01[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_shot_01 ),
};

const Sint32 pl1f_shot_02[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_shot_02 ),
};

const Sint32 pl1f_shot_03[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_shot_03 ),
};

const Sint32 pl1f_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     3,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     4,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     5,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     6,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     7,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl1f_shot_05[] = {
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1f_shot_05 ),
};

const Sint32 *const pl1f_ef_tbl[] = {
	pl1f_ef_00, pl1f_ef_00, pl1f_ef_02, pl1f_ef_03, pl1f_ef_04, pl1f_ef_05,
	pl1f_ef_06, pl1f_ef_07, pl1f_ef_08, pl1f_ef_09, pl1f_ef_10, pl1f_ef_11,
	pl1f_ef_12, pl1f_ef_13, 0,
};

const Sint32 pl1f_ef_00[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1f_ef_02[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1f_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1f_ef_04[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   117,     -1 ),
};

const Sint32 pl1f_ef_05[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   133,     -1 ),
	CG_NEXT( pl1f_ef_05 ),
};

const Sint32 pl1f_ef_06[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    98,     -1 ),
	CG_NEXT( pl1f_ef_06 ),
};

const Sint32 pl1f_ef_07[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   148,     -1 ),
};

const Sint32 pl1f_ef_08[] = {
	CG_EF_FRAME(     5,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1f_ef_09[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1f_ef_10[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   171,     -1 ),
};

const Sint32 pl1f_ef_11[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   172,     -1 ),
};

const Sint32 pl1f_ef_12[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   173,     -1 ),
};

const Sint32 pl1f_ef_13[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   174,     -1 ),
};
