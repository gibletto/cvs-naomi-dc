/* Raiden (fighter 24): the animations, PL18_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl18_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl18_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl18.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl18_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl18_shot_NN, pl18_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl18_hit.c)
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

extern const Sint32 pl18_nml_00[], pl18_nml_01[], pl18_nml_02[], pl18_nml_03[], pl18_nml_04[], pl18_nml_05[],
	pl18_nml_06[], pl18_nml_06_loop[], pl18_nml_07[], pl18_nml_08[], pl18_nml_09[], pl18_nml_09_loop[],
	pl18_nml_10[], pl18_nml_11[], pl18_nml_12[], pl18_nml_12_loop[], pl18_nml_13[], pl18_nml_14[],
	pl18_nml_15[], pl18_nml_15_loop[], pl18_nml_16[], pl18_nml_16_loop[], pl18_nml_17[], pl18_nml_17_loop[],
	pl18_nml_18[], pl18_nml_51[], pl18_nml_21[], pl18_nml_22[], pl18_nml_23[], pl18_nml_23_loop[],
	pl18_nml_24[], pl18_nml_25[], pl18_nml_26[], pl18_nml_26_loop[], pl18_nml_32[], pl18_nml_34[],
	pl18_nml_37[], pl18_nml_38[], pl18_nml_33[], pl18_nml_35[], pl18_nml_30[], pl18_nml_30_loop[],
	pl18_nml_31[], pl18_nml_31_loop[], pl18_nml_36[], pl18_nml_36_loop[], pl18_nml_64[], pl18_nml_64_loop[],
	pl18_nml_65[], pl18_nml_65_loop[], pl18_nml_44[], pl18_nml_44_loop[], pl18_nml_45[], pl18_nml_45_loop[],
	pl18_nml_46[], pl18_nml_46_loop[], pl18_nml_39[], pl18_nml_39_loop[], pl18_nml_40[], pl18_nml_42[],
	pl18_nml_42_loop[], pl18_nml_27[], pl18_dm_00[], pl18_dm_01[], pl18_dm_01_loop[], pl18_dm_02[],
	pl18_dm_02_loop[], pl18_dm_03[], pl18_dm_03_loop[], pl18_dm_04[], pl18_dm_04_loop[], pl18_dm_05[],
	pl18_dm_05_loop[], pl18_dm_06[], pl18_dm_06_loop[], pl18_dm_07[], pl18_dm_07_loop[], pl18_dm_08[],
	pl18_dm_08_loop[], pl18_dm_09[], pl18_dm_09_loop[], pl18_dm_34[], pl18_dm_19[], pl18_dm_19_loop[],
	pl18_dm_20[], pl18_dm_20_loop[], pl18_dm_21[], pl18_dm_22[], pl18_dm_27[], pl18_dm_32[], pl18_dm_32_loop[],
	pl18_dm_33[], pl18_dm_33_loop[], pl18_nml_52[], pl18_dm_44[], pl18_dm_23[], pl18_dm_23_loop[],
	pl18_dm_46[], pl18_dm_36[], pl18_dm_37[], pl18_dm_39[], pl18_dm_41[], pl18_dm_42[], pl18_dm_24[],
	pl18_dm_24_loop[], pl18_dm_26[], pl18_dm_25[], pl18_dm_25_loop[], pl18_dm_47[], pl18_dm_47_loop[],
	pl18_dm_48[], pl18_dm_48_loop[], pl18_atck_00[], pl18_atck_02[], pl18_atck_03[], pl18_atck_04[],
	pl18_atck_05[], pl18_atck_06[], pl18_atck_07[], pl18_atck_08[], pl18_atck_09[], pl18_atck_10[],
	pl18_atck_11[], pl18_atck_12[], pl18_atck_16[], pl18_atck_13[], pl18_atck_17[], pl18_atck_14[],
	pl18_atck_18[], pl18_atck_15[], pl18_atck_19[], pl18_atck_20[], pl18_own_09[], pl18_own_09_loop[],
	pl18_own_10[], pl18_own_10_loop[], pl18_own_31[], pl18_own_32[], pl18_own_00[], pl18_own_00_loop[],
	pl18_own_01[], pl18_own_01_loop[], pl18_own_02[], pl18_own_02_loop[], pl18_own_03[], pl18_own_03_loop[],
	pl18_own_04[], pl18_own_04_loop[], pl18_nml_54[], pl18_nml_55[], pl18_nml_56[], pl18_own_19[],
	pl18_own_48[], pl18_own_07[], pl18_own_07_loop[], pl18_own_08[], pl18_own_08_loop[], pl18_own_11[],
	pl18_own_55[], pl18_own_56[], pl18_own_12[], pl18_own_30[], pl18_own_30_loop[], pl18_own_50[],
	pl18_own_50_loop[], pl18_own_51[], pl18_own_51_loop[], pl18_own_52[], pl18_own_52_loop[], pl18_own_53[],
	pl18_own_53_loop[], pl18_own_33[], pl18_own_33_loop[], pl18_own_57[], pl18_own_57_loop[], pl18_own_58[],
	pl18_own_58_loop[], pl18_own_59[], pl18_own_59_loop[], pl18_own_60[], pl18_own_60_loop[], pl18_own_14[],
	pl18_own_14_loop[], pl18_own_15[], pl18_own_15_loop[], pl18_own_16[], pl18_own_17[], pl18_own_18[],
	pl18_own_20[], pl18_own_21[], pl18_own_34[], pl18_own_35[], pl18_own_35_loop[], pl18_own_22[],
	pl18_own_23[], pl18_own_24[], pl18_own_25[], pl18_own_26[], pl18_own_26_loop[], pl18_own_40[],
	pl18_own_40_loop[], pl18_own_41[], pl18_own_27[], pl18_own_37[], pl18_own_49[], pl18_own_28[],
	pl18_own_38[], pl18_own_29[], pl18_own_36[], pl18_own_36_loop[], pl18_own_13[], pl18_own_13_loop[],
	pl18_own_43[], pl18_own_44[], pl18_own_45[], pl18_own_46[], pl18_own_47[], pl18_shot_00[],
	pl18_shot_00_loop[], pl18_shot_01[], pl18_shot_01_loop[], pl18_shot_02[], pl18_shot_02_loop[],
	pl18_ef_00[], pl18_ef_02[], pl18_ef_03[], pl18_ef_04[];
extern const Sint32 *const pl18_unk_04[], *const pl18_nml_tbl[], *const pl18_own_tbl[], *const pl18_atck_tbl[],
	*const pl18_dm_tbl[], *const pl18_shot_tbl[], *const pl18_ef_tbl[];
extern const Sint32 *const *const pl18_grp_tbl[];
extern const void *const pl18_char_head[];

const void *const pl18_char_head[] = {
	pl18_grp_tbl, pl18_unk_04, pl18_shot_tbl, pl18_ef_tbl,
};

const Sint32 *const pl18_unk_04[] = {
	pl18_nml_54, pl18_nml_56, pl18_own_07, pl18_own_08, pl18_own_25, pl18_own_43,
	pl18_own_44, pl18_own_45, pl18_own_46, pl18_own_47, pl18_own_36, pl18_own_55,
	0,
};

const Sint32 *const *const pl18_grp_tbl[] = {
	pl18_nml_tbl, pl18_dm_tbl, pl18_own_tbl, pl18_atck_tbl, pl18_nml_tbl, pl18_dm_tbl,
	pl18_own_tbl, pl18_atck_tbl, pl18_nml_tbl, pl18_dm_tbl, pl18_own_tbl, pl18_atck_tbl,
};

const Sint32 *const pl18_nml_tbl[] = {
	pl18_nml_00, pl18_nml_01, pl18_nml_02, pl18_nml_03, pl18_nml_04, pl18_nml_05,
	pl18_nml_06, pl18_nml_07, pl18_nml_08, pl18_nml_09, pl18_nml_10, pl18_nml_11,
	pl18_nml_12, pl18_nml_13, pl18_nml_14, pl18_nml_15, pl18_nml_16, pl18_nml_17,
	pl18_nml_18, pl18_nml_18, pl18_nml_18, pl18_nml_21, pl18_nml_22, pl18_nml_23,
	pl18_nml_24, pl18_nml_25, pl18_nml_26, pl18_nml_27, pl18_nml_27, pl18_nml_27,
	pl18_nml_30, pl18_nml_31, pl18_nml_32, pl18_nml_33, pl18_nml_34, pl18_nml_35,
	pl18_nml_36, pl18_nml_37, pl18_nml_38, pl18_nml_39, pl18_nml_40, pl18_nml_02,
	pl18_nml_42, pl18_nml_42, pl18_nml_44, pl18_nml_45, pl18_nml_46, pl18_nml_44,
	pl18_nml_45, pl18_nml_46, pl18_nml_27, pl18_nml_51, pl18_nml_52, pl18_nml_52,
	pl18_nml_54, pl18_nml_55, pl18_nml_56, pl18_nml_56, pl18_nml_27, pl18_nml_27,
	pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_64, pl18_nml_65,
	0,
};

const Sint32 *const pl18_own_tbl[] = {
	pl18_own_00, pl18_own_01, pl18_own_02, pl18_own_03, pl18_own_04, pl18_nml_54,
	pl18_nml_56, pl18_own_07, pl18_own_08, pl18_own_09, pl18_own_10, pl18_own_11,
	pl18_own_12, pl18_own_13, pl18_own_14, pl18_own_15, pl18_own_16, pl18_own_17,
	pl18_own_18, pl18_own_19, pl18_own_20, pl18_own_21, pl18_own_22, pl18_own_23,
	pl18_own_24, pl18_own_25, pl18_own_26, pl18_own_27, pl18_own_28, pl18_own_29,
	pl18_own_30, pl18_own_31, pl18_own_32, pl18_own_33, pl18_own_34, pl18_own_35,
	pl18_own_36, pl18_own_37, pl18_own_38, pl18_own_38, pl18_own_40, pl18_own_41,
	pl18_own_31, pl18_own_43, pl18_own_44, pl18_own_45, pl18_own_46, pl18_own_47,
	pl18_own_48, pl18_own_49, pl18_own_50, pl18_own_51, pl18_own_52, pl18_own_53,
	pl18_own_11, pl18_own_55, pl18_own_56, pl18_own_57, pl18_own_58, pl18_own_59,
	pl18_own_60, 0,
};

const Sint32 *const pl18_atck_tbl[] = {
	pl18_atck_00, pl18_atck_00, pl18_atck_02, pl18_atck_03, pl18_atck_04, pl18_atck_05,
	pl18_atck_06, pl18_atck_07, pl18_atck_08, pl18_atck_09, pl18_atck_10, pl18_atck_11,
	pl18_atck_12, pl18_atck_13, pl18_atck_14, pl18_atck_15, pl18_atck_16, pl18_atck_17,
	pl18_atck_18, pl18_atck_19, pl18_atck_20, pl18_nml_00, pl18_nml_00, pl18_nml_00,
	pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00, pl18_nml_00,
	pl18_nml_00, pl18_nml_00, 0,
};

const Sint32 *const pl18_dm_tbl[] = {
	pl18_dm_00, pl18_dm_01, pl18_dm_02, pl18_dm_03, pl18_dm_04, pl18_dm_05,
	pl18_dm_06, pl18_dm_07, pl18_dm_08, pl18_dm_09, pl18_nml_21, pl18_nml_22,
	pl18_nml_23, pl18_nml_24, pl18_nml_25, pl18_nml_26, pl18_nml_27, pl18_nml_27,
	pl18_nml_27, pl18_dm_19, pl18_dm_20, pl18_dm_21, pl18_dm_22, pl18_dm_23,
	pl18_dm_24, pl18_dm_25, pl18_dm_26, pl18_dm_27, pl18_dm_19, pl18_dm_21,
	pl18_nml_30, pl18_nml_31, pl18_dm_32, pl18_dm_33, pl18_dm_34, pl18_nml_00,
	pl18_dm_36, pl18_dm_37, pl18_dm_37, pl18_dm_39, pl18_dm_39, pl18_dm_41,
	pl18_dm_42, pl18_nml_52, pl18_dm_44, pl18_nml_00, pl18_dm_46, pl18_dm_47,
	pl18_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl18_win0, pl18_appear1, vs04_appear3, pl18_sp67, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl18_nml_00[] = {
	CG_FRAME(    12,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl18_nml_01[] = {
	CG_FRAME(    12,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   129,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   129,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   130,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   129,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   127,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl18_nml_02[] = {
	CG_FRAME(     7,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,  19,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl18_nml_03[] = {
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0, 118,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl18_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   126,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl18_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   155,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   126,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl18_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   158,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   159,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl18_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   160,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   161,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   162,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   126,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl18_nml_16[] = {
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_16_loop ),
};

/* nml 17: vs04_appear2, pl18_sp66, pl_mv031, pl_mv033 */
const Sint32 pl18_nml_17[] = {
	CG_FRAME(     1,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: vs04_appear1, pl_mv030,
   pl_mv039 */
const Sint32 pl18_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   148,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl18_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   148,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl18_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl18_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl18_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl18_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   170,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl18_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl18_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   171,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   170,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   170,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_26_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl18_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,  21,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl18_spd1 */
const Sint32 pl18_nml_34[] = {
	CG_FRAME(     5,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl18_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   175, 0x1336,  14,    0,   3,     0,   0,     0,  26,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   176,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   178, 0x1337,  14,    0,   3,     0,   0,     0,  26,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   180,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_37 ),
};

/* nml 38: pl18_spe1, pl_dash_ism1 */
const Sint32 pl18_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl18_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0, 115,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl18_spd1 */
const Sint32 pl18_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl18_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   198,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   199,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl18_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   196,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_31_loop ),
};

/* nml 36: pl18_appear0 */
const Sint32 pl18_nml_36[] = {
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221, 0xf000,   1,    0,   3,     0,   0,     0, 159,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 159,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 159,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 159,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_36_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_36_loop ),
};

/* nml 64: pl18_appear0 */
const Sint32 pl18_nml_64[] = {
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   217, 0xf002,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_64_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_64_loop ),
};

/* nml 65: vs04_appear0 */
const Sint32 pl18_nml_65[] = {
	CG_FRAME(     3,          0,    0,    0,   256,     -1,   0,    0,   0,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256, 0xf001,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   0,    0,   0,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_65_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_65_loop ),
};

const Sint32 pl18_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   232, 0x3013,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234, 0x1021,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_44_loop ),
};

const Sint32 pl18_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241, 0x3014,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_45_loop[] = {
	CG_FRAME(    22,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_45_loop ),
};

const Sint32 pl18_nml_46[] = {
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247, 0x3012,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_46_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl18_nml_39[] = {
	CG_FRAME(     6,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl18_nml_40[] = {
	CG_FRAME(     5,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl18_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl18_nml_42_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0, 145,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_42_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl18_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_00 ),
};

const Sint32 pl18_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   445,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   446,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   447,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   448,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   449,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   451,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   452,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   479,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   480,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   481,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   460,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_00 ),
};

const Sint32 pl18_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_01_loop ),
};

const Sint32 pl18_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl18_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   447,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl18_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_03_loop ),
};

const Sint32 pl18_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   448,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_04_loop ),
};

const Sint32 pl18_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   450,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl18_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   451,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl18_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl18_dm_06_loop ),
};

const Sint32 pl18_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_07_loop ),
};

const Sint32 pl18_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_08_loop ),
};

const Sint32 pl18_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   456,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl18_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   453,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl18_dm_09_loop ),
};

const Sint32 pl18_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl18_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl18_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl18_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl18_dm_20[] = {
	CG_FRAME(     2,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl18_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   469,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl18_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl18_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl18_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl18_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   459,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl18_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   163,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl18_dm_27 ),
};

const Sint32 pl18_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   452,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   452,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_32_loop ),
};

const Sint32 pl18_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   450,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl18_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl18_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl18_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl18_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   2,    0,   5,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   208,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   209,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   208,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   206,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_23_loop ),
};

const Sint32 pl18_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   471,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl18_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   463,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl18_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl18_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl18_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl18_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl18_dm_42 ),
};

const Sint32 pl18_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   474,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   148,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl18_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl18_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   155,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   155,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl18_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   446,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   483,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   485, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   487,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   496,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl18_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   446,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   483,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   485, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   487,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl18_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl18_dm_48_loop ),
};

const Sint32 pl18_atck_00[] = {
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   289, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  28,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   293,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  49,    5,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   271,     -1,  49,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   272,     -1,  49,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297, 0x1221,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  50,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  50,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   300,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  31,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   275, 0x1123,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,  31,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  31,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   275,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   275,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   302,     -1,  31,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303, 0x1123,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  32,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  32,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   303,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 6: pl18_sit_k00 */
const Sint32 pl18_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279, 0x1224,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   280,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  36,   62,   4,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  36,   62,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   155,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl18_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   308,     -1,  37,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   309, 0x1224,  37,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   310,     -1,  45,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   311,     -1,  45,    8,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   308,     -1,  37,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312, 0x1340,   1,    0,   3,     0,   0,     0, 168,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl18_sit_p00 */
const Sint32 pl18_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   170,     -1,  38,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313, 0x1120,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   314,     -1,  51,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   315,     -1,  51,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   316,     -1,  51,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   316,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl18_sit_p00 */
const Sint32 pl18_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   317,     -1,  38,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   318,     -1,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   319,     -1,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   320, 0x1221,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321,     -1,  51,   11,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,  51,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322,     -1,  51,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   323,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   324,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   324,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl18_sit_k00 */
const Sint32 pl18_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  38,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1123,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327,     -1,  39,   10,   0,     0,   0,     0, 211,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  39,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  39,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   162,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl18_sit_k00 */
const Sint32 pl18_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   325,     -1,  38,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330, 0x1224,  39,    0,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  40,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  40,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   328,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,  38,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,  38,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   162,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl18_jatck_set */
const Sint32 pl18_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334, 0x1120,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   335,     -1,  52,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   336,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 16: pl18_jatck_set */
const Sint32 pl18_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334, 0x1120,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   335,     -1,  52,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   336,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 13: pl18_jatck_set */
const Sint32 pl18_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340, 0x1221,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   343,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* atck 17: pl18_jatck_set */
const Sint32 pl18_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340, 0x1221,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,  41,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   343,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* atck 14: pl18_jatck_set */
const Sint32 pl18_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1123,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   347,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   148,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 18: pl18_jatck_set */
const Sint32 pl18_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1123,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   347,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   148,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 15: pl18_jatck_set */
const Sint32 pl18_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349, 0x1224,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   149,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   148,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 19: pl18_jatck_set */
const Sint32 pl18_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349, 0x1224,  41,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,  43,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   149,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   148,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 20: pl18_jatck_set */
const Sint32 pl18_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,   442, 0x1221,  44,    0,   0,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   443,     -1,  44,   30,   0,    24,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   442,     -1,  44,    0,   3,    16,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* own 9: pl18_sp30 (9 + atck_level) */
const Sint32 pl18_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   154, 0x3018,  53,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   356, 0x3019,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   357,     -1,  47,   21,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_09_loop ),
};

const Sint32 pl18_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   154, 0x3018,  53,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   354,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   356, 0x3019,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   357,     -1,  47,   63,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_10_loop ),
};

/* own 31: pl18_sp32 (31 + atck_level); own 42: spc_level0, spc_level1, spc_level2 */
const Sint32 pl18_own_31[] = {
	CG_FRAME(     8,          0,    0,    0,   358,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   359,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_32[] = {
	CG_FRAME(     8,          0,    0,    0,   358,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   359,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_00[] = {
	CG_FRAME(     1,          0,    0,    0,   361,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365, 0x301a,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x3028,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   367,     -1,  47,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   368,     -1,  47,    0,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   367,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   369,     -1,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_00_loop ),
};

const Sint32 pl18_own_01[] = {
	CG_FRAME(     1,          0,    0,    0,   361,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365, 0x301a,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x3028,  46,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    1,   368,     -1,  47,    0,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   367,     -1,  47,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   369,     -1,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_01_loop ),
};

/* own 2: pl18_sp10 (2 + atck_level) */
const Sint32 pl18_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   423,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x3029,  46,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x301a,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,   37,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   368,     -1,  47,   38,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    1,   368,     -1,  47,   39,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   369,     -1,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_02_loop ),
};

const Sint32 pl18_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   423,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x3029,  46,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x301a,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,   46,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   368,     -1,  47,   47,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   368,     -1,  47,   48,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    1,   368,     -1,  47,   49,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   369,     -1,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_03_loop ),
};

const Sint32 pl18_own_04[] = {
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    2,   423,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x3029,  46,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x301a,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,   50,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   368,     -1,  47,   51,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   368,     -1,  47,   52,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   368,     -1,  47,   53,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   368,     -1,  47,   54,   4,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   367,     -1,  47,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   369,     -1,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_04_loop ),
};

/* nml 54: pl_move20; own 5: pl18_sp60 */
const Sint32 pl18_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   184,     -1,  46,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,  46,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   186,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl18_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21; own 6: pl18_sp61, pl18_sp93 */
const Sint32 pl18_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   188,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301, 0x3021,  46,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 19: pl18_spa3 */
const Sint32 pl18_own_19[] = {
	CG_FRAME(     5,          0,    0,    0,   188,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301, 0x3021,  46,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 48: pl18_spa0 */
const Sint32 pl18_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   184,     -1,   9,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   185,     -1,   9,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   186,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 7: pl18_K_nage0 */
const Sint32 pl18_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0, 160,    208,    21,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432, 0x300f,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    24,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0, 160,    208,    23,      0,    0,     0 ),
};

const Sint32 pl18_own_07_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   433,     -1,   1,    0,   3,     0,   0,     0, 160,    208,    24,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_NEXT( pl18_own_07_loop ),
};

/* own 8: pl18_K_nage1 */
const Sint32 pl18_own_08[] = {
	CG_FRAME(     6,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    24,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_08_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_08_loop ),
};

/* own 54: pl18_spc0 (54 + atck_level) */
const Sint32 pl18_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   9,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   267,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x1021,  28,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  28,   72,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  28,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   297, 0x1021,  29,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   298,     -1,  30,   73,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,  30,   73,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   301,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   154, 0x3018,  10,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   356, 0x3019,  47,    0,   0,     0,   0,     0,  30,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   357,     -1,  47,   82,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   267,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x1021,  28,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  28,   88,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  28,   88,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   275, 0x1023,  31,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   276,     -1,  31,   75,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  31,   75,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   289, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   24,    0,   290,     -1,  28,   76,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   291,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   297, 0x1021,  29,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   298,     -1,  30,   90,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,  30,   90,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   301,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   154, 0x3018,  10,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   356, 0x3019,  47,    0,   0,     0,   0,     0,  30,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   357,     -1,  47,   83,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   267,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269, 0x1021,  28,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  28,   91,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  28,   91,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   274,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   275, 0x1023,  31,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   276,     -1,  31,   92,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,  31,   92,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   289, 0x1020,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   290,     -1,  28,   93,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   291,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   278,     -1,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   279, 0x1224,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   280,     -1,  34,   84,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   281,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   282,     -1,  36,   85,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  36,   85,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   284,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   297, 0x1021,  29,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   24,    0,   298,     -1,  30,   94,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,  30,   94,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   301,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   154, 0x3018,  10,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,  10,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   356, 0x3019,  47,    0,   0,     0,   0,     0,  30,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   357,     -1,  47,   77,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_12[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_12 ),
};

/* own 30: pl18_sp40, pl18_sp40_em */
const Sint32 pl18_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306, 0x301b,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   307,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_30_loop ),
};

/* own 50: pl18_sp41 (50 + atck_level) */
const Sint32 pl18_own_50[] = {
	CG_FRAME(     3,          0,    0,    0,   308, 0x133d,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  45,   64,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   311,     -1,  45,   64,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_50_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   311,     -1,  45,   64,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_50_loop ),
};

const Sint32 pl18_own_51[] = {
	CG_FRAME(     3,          0,    0,    0,   308, 0x133d,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  45,   65,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   311,     -1,  45,   65,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_51_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   311,     -1,  45,   65,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_51_loop ),
};

const Sint32 pl18_own_52[] = {
	CG_FRAME(     3,          0,    0,    0,   308, 0x133d,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  45,   66,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   311,     -1,  45,   66,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_52_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   311,     -1,  45,   66,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_52_loop ),
};

const Sint32 pl18_own_53[] = {
	CG_FRAME(     3,          0,    0,    0,   308, 0x133d,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  37,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  45,   67,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   311,     -1,  45,   67,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_53_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   311,     -1,  45,   67,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_53_loop ),
};

const Sint32 pl18_own_33[] = {
	CG_FRAME(     4,          0,    0,    1,   370,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   371, 0x1333,  48,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_33_loop ),
};

/* own 57: pl18_sp42 (57 + atck_level) */
const Sint32 pl18_own_57[] = {
	CG_FRAME(     6,          0,    0,    1,   370,     -1,  48,   78,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   371, 0x1333,  48,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_57_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_57_loop ),
};

const Sint32 pl18_own_58[] = {
	CG_FRAME(     6,          0,    0,    1,   370,     -1,  48,   79,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   371, 0x1333,  48,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_58_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_58_loop ),
};

const Sint32 pl18_own_59[] = {
	CG_FRAME(     6,          0,    0,    1,   370,     -1,  48,   80,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   371, 0x1333,  48,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_59_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_59_loop ),
};

const Sint32 pl18_own_60[] = {
	CG_FRAME(     6,          0,    0,    1,   370,     -1,  48,   81,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   371, 0x1333,  48,    0,   3,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_60_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_60_loop ),
};

const Sint32 pl18_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
};

const Sint32 pl18_own_14_loop[] = {
	CG_FRAME(     8,          0,    0,    1,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_NEXT( pl18_own_14_loop ),
};

const Sint32 pl18_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   388,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   390,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   391,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
};

const Sint32 pl18_own_15_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_NEXT( pl18_own_15_loop ),
};

const Sint32 pl18_own_16[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_16 ),
};

const Sint32 pl18_own_17[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_17 ),
};

const Sint32 pl18_own_18[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   384,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_18 ),
};

/* own 20: pl18_sp50 */
const Sint32 pl18_own_20[] = {
	CG_FRAME(     6,          0,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   172,     -1,   1,    0,   3,     0,   0,     0,  22,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 21: pl18_sp53, pl18_sp55 */
const Sint32 pl18_own_21[] = {
	CG_FRAME(    16,          0,    0,    1,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 34: pl18_sp51 */
const Sint32 pl18_own_34[] = {
	CG_FRAME(    12,          0,    0,    1,   413,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   414,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_35[] = {
	CG_FRAME(     4,          0,    0,    1,   415,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   416,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_35_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_35_loop ),
};

const Sint32 pl18_own_22[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   419,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_22 ),
};

const Sint32 pl18_own_23[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_23 ),
};

const Sint32 pl18_own_24[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_24 ),
};

/* own 25: pl18_nage0 */
const Sint32 pl18_own_25[] = {
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437, 0x300c,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   438, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
};

/* own 26: pl18_nage1 */
const Sint32 pl18_own_26[] = {
	CG_FRAME(     4,          0,    0,    1,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl18_own_26_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_26_loop ),
};

/* own 40: pl18_sp61 */
const Sint32 pl18_own_40[] = {
	CG_FRAME(     8,          0,    0,    1,   376, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
};

const Sint32 pl18_own_40_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_NEXT( pl18_own_40_loop ),
};

/* own 41: pl18_sp63, pl18_spa5 */
const Sint32 pl18_own_41[] = {
	CG_FRAME(    12,          0,    0,    0,   387,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   388,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389, 0x1024,   3,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   391, 0x3020,   3,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   391,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   392,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_nml_51 ),
};

/* own 27: pl18_sp70 */
const Sint32 pl18_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   394,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   394, 0x301d,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   395, 0x1021,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   396,     -1,  47,   27,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   397,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   398,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   398,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

/* own 37: pl18_sp70 */
const Sint32 pl18_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   393,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   394, 0x301d,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   394,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   395, 0x1021,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   396,     -1,  47,   26,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   397,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    2,   398,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   398,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

/* own 49: pl18_sp73 */
const Sint32 pl18_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 28: pl18_sp80 */
const Sint32 pl18_own_28[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   399,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   400,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x301e,  47,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   401, 0x1021,  47,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   402,     -1,  47,   70,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   402,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   403,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   368,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   367,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   402,     -1,  47,   71,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   403,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   368,     -1,  47,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   367,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 29: pl18_sp90 */
const Sint32 pl18_own_29[] = {
	CG_FRAME(     8,          0,    0,    1,   359,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    1,    1,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
};

/* own 36: pl18_sp93 */
const Sint32 pl18_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405, 0x300a,   1,    0,   3,     0,   0,     0,   0,    208,    28,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   408, 0x1334,   1,    0,   3,     0,   0,     0, 168,    208,    31,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   409,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_36_loop ),
};

/* own 13: pl18_sp20 */
const Sint32 pl18_own_13[] = {
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 157,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210, 0x3010,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212, 0x3010,   1,    0,   3,     0,   0,     0, 157,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl18_own_13_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl18_own_13_loop ),
};

/* own 43: pl18_spa3 (43 + atck_level) */
const Sint32 pl18_own_43[] = {
	CG_FRAME(    10,          0,    0,    1,   376, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
};

const Sint32 pl18_own_44[] = {
	CG_FRAME(    10,          0,    0,    1,   376, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
};

const Sint32 pl18_own_45[] = {
	CG_FRAME(    10,          0,    0,    1,   376, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   381, 0x1334,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
};

/* own 46: pl18_spa7 */
const Sint32 pl18_own_46[] = {
	CG_FRAME(     1,          0,    0,    1,   413, 0x301c,   1,    0,   3,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    34,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    36,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    38,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    39,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    40,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   415,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
};

/* own 47: pl18_spa8 */
const Sint32 pl18_own_47[] = {
	CG_FRAME(     1,          0,    0,    1,   416, 0x1334,   1,    0,   3,     0,   0,     0, 168,    208,    43,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   416, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    43,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   164,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   165,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 *const pl18_shot_tbl[] = {
	pl18_shot_00, pl18_shot_01, pl18_shot_02, pl18_shot_02, pl18_shot_02, 0,
};

const Sint32 pl18_shot_00[] = {
	CG_FRAME(     1,          0,    0,    1,     0,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     2,     -1,   0,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     3,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    26,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    27,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    28,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    29,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_00_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_00_loop ),
};

const Sint32 pl18_shot_01[] = {
	CG_FRAME(     3,          0,    0,    1,     0,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     2,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     3,     -1,   0,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     4,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     5,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     6,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     7,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     8,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,     9,     -1,   0,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    13,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    14,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    15,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    18,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    19,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    20,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    21,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    22,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    23,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    26,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    27,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    28,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_01_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_01_loop ),
};

const Sint32 pl18_shot_02[] = {
	CG_FRAME(     1,          0,    0,    1,    90,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    91,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    92,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    93,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    94,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    95,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    96,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    97,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    98,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    99,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   100,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   101,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   102,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   103,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   104,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   105,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   106,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   107,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   108,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   109,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   110,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   111,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   112,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   113,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   114,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   115,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   116,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   117,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   118,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl18_shot_02_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   119,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl18_shot_02_loop ),
};

const Sint32 *const pl18_ef_tbl[] = {
	pl18_ef_00, pl18_ef_00, pl18_ef_02, pl18_ef_03, pl18_ef_04, 0,
};

const Sint32 pl18_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   419,     -1 ),
};

const Sint32 pl18_ef_02[] = {
	CG_EF_FRAME(     5,          0,    0,    1,   420,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    1,   421,     -1 ),
};

const Sint32 pl18_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   421,     -1 ),
};

const Sint32 pl18_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   430,     -1 ),
};
