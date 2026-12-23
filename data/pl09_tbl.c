/* Sagat (fighter 09): the animations, PL09_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl09_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl09_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl09.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl09_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl09_shot_NN, pl09_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl09_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl09_hit.c)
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

extern const Sint32 pl09_nml_00[], pl09_nml_01[], pl09_nml_04[], pl09_nml_05[], pl09_nml_06[],
	pl09_nml_06_loop[], pl09_nml_07[], pl09_nml_08[], pl09_nml_09[], pl09_nml_09_loop[], pl09_nml_02[],
	pl09_nml_03[], pl09_nml_10[], pl09_nml_11[], pl09_nml_12[], pl09_nml_12_loop[], pl09_nml_13[],
	pl09_nml_14[], pl09_nml_15[], pl09_nml_15_loop[], pl09_nml_16[], pl09_nml_16_loop[], pl09_nml_17[],
	pl09_nml_17_loop[], pl09_nml_18[], pl09_nml_51[], pl09_nml_19[], pl09_nml_19_loop[], pl09_nml_20[],
	pl09_nml_20_loop[], pl09_nml_21[], pl09_nml_22[], pl09_nml_23[], pl09_nml_23_loop[], pl09_nml_24[],
	pl09_nml_25[], pl09_nml_26[], pl09_nml_26_loop[], pl09_nml_27[], pl09_nml_28[], pl09_nml_29[],
	pl09_nml_29_loop[], pl09_nml_30[], pl09_nml_30_loop[], pl09_dm_31[], pl09_nml_31[], pl09_nml_36[],
	pl09_nml_36_loop[], pl09_nml_98[], pl09_nml_99[], pl09_nml_64[], pl09_nml_64_loop[], pl09_nml_32[],
	pl09_nml_34[], pl09_nml_37[], pl09_nml_33[], pl09_nml_35[], pl09_nml_54[], pl09_nml_55[], pl09_nml_56[],
	pl09_nml_58[], pl09_own_30[], pl09_nml_44[], pl09_nml_44_loop[], pl09_nml_45[], pl09_nml_45_loop[],
	pl09_nml_46[], pl09_nml_46_loop[], pl09_nml_96[], pl09_nml_96_loop[], pl09_nml_78[], pl09_nml_79[],
	pl09_nml_79_loop[], pl09_nml_80[], pl09_nml_80_loop[], pl09_nml_39[], pl09_nml_39_loop[], pl09_nml_40[],
	pl09_atck_00[], pl09_atck_02[], pl09_atck_24[], pl09_atck_25[], pl09_atck_03[], pl09_atck_04[],
	pl09_atck_07[], pl09_own_31[], pl09_atck_06[], pl09_atck_08[], pl09_atck_34[], pl09_atck_09[],
	pl09_atck_10[], pl09_atck_20[], pl09_atck_11[], pl09_atck_12[], pl09_atck_40[], pl09_atck_13[],
	pl09_atck_14[], pl09_atck_43[], pl09_atck_15[], pl09_atck_16[], pl09_atck_46[], pl09_atck_17[],
	pl09_atck_18[], pl09_atck_49[], pl09_atck_19[], pl09_own_00[], pl09_own_00_loop[], pl09_own_01[],
	pl09_own_01_loop[], pl09_own_50[], pl09_own_51[], pl09_own_02[], pl09_own_03[], pl09_own_58[],
	pl09_own_59[], pl09_own_05[], pl09_own_06[], pl09_own_60[], pl09_own_61[], pl09_own_08[], pl09_unused_00[],
	pl09_own_09[], pl09_own_11[], pl09_own_14[], pl09_unused_01[], pl09_own_15[], pl09_own_17[], pl09_own_18[],
	pl09_own_47[], pl09_own_47_loop[], pl09_unused_02[], pl09_own_48[], pl09_own_48_loop[], pl09_own_21[],
	pl09_own_22[], pl09_own_23[], pl09_own_54[], pl09_unused_03[], pl09_own_55[], pl09_own_57[], pl09_own_20[],
	pl09_own_32[], pl09_own_33[], pl09_own_34[], pl09_own_35[], pl09_own_36[], pl09_own_38[], pl09_own_39[],
	pl09_own_40[], pl09_own_41[], pl09_own_52[], pl09_own_52_loop[], pl09_own_53[], pl09_own_53_loop[],
	pl09_own_19[], pl09_own_26[], pl09_dm_00[], pl09_dm_01[], pl09_dm_01_loop[], pl09_dm_02[],
	pl09_dm_02_loop[], pl09_dm_03[], pl09_dm_03_loop[], pl09_dm_04[], pl09_dm_04_loop[], pl09_dm_05[],
	pl09_dm_05_loop[], pl09_dm_06[], pl09_dm_06_loop[], pl09_dm_07[], pl09_dm_07_loop[], pl09_dm_08[],
	pl09_dm_08_loop[], pl09_dm_09[], pl09_dm_09_loop[], pl09_dm_34[], pl09_dm_19[], pl09_dm_19_loop[],
	pl09_dm_20[], pl09_dm_21[], pl09_dm_22[], pl09_dm_27[], pl09_dm_32[], pl09_dm_33[], pl09_dm_33_loop[],
	pl09_nml_52[], pl09_dm_44[], pl09_dm_45[], pl09_dm_45_loop[], pl09_dm_23[], pl09_dm_23_loop[],
	pl09_dm_46[], pl09_dm_36[], pl09_dm_37[], pl09_dm_39[], pl09_dm_41[], pl09_dm_42[], pl09_dm_24[],
	pl09_dm_24_loop[], pl09_dm_25[], pl09_dm_25_loop[], pl09_dm_26[], pl09_dm_47[], pl09_dm_47_loop[],
	pl09_dm_48[], pl09_dm_48_loop[], pl09_nml_82[], pl09_nml_82_loop[], pl09_nml_83[], pl09_nml_65[],
	pl09_nml_65_loop[], pl09_nml_42[], pl09_nml_101[], pl09_nml_77[], pl09_nml_77_loop[], pl09_nml_81[],
	pl09_nml_81_loop[], pl09_own_42[], pl09_own_42_loop[], pl09_own_43[], pl09_own_43_loop[], pl09_own_44[],
	pl09_own_44_loop[], pl09_unused_04[], pl09_own_45[], pl09_own_45_loop[], pl09_nml_85[], pl09_ef_00[],
	pl09_unused_05[], pl09_ef_13[], pl09_ef_14[], pl09_ef_15[], pl09_ef_16[], pl09_ef_16_loop[], pl09_ef_17[],
	pl09_shot_00[], pl09_shot_00_loop[], pl09_shot_01[], pl09_shot_01_loop[], pl09_shot_02[],
	pl09_shot_02_loop[], pl09_shot_03[], pl09_shot_03_loop[], pl09_shot_04[], pl09_shot_04_loop[],
	pl09_shot_05[], pl09_shot_05_loop[], pl09_shot_06[], pl09_shot_06_loop[], pl09_shot_07[],
	pl09_shot_07_loop[], pl09_shot_08[], pl09_shot_08_loop[], pl09_shot_09[], pl09_shot_09_loop[];
extern const Sint32 *const pl09_unk_04[], *const pl09_nml_tbl[], *const pl09_atck_tbl[], *const pl09_own_tbl[],
	*const pl09_dm_tbl[], *const pl09_shot_tbl[], *const pl09_ef_tbl[];
extern const Sint32 *const *const pl09_grp_tbl[];
extern const void *const pl09_char_head[];

const void *const pl09_char_head[] = {
	pl09_grp_tbl, pl09_unk_04, pl09_shot_tbl, pl09_ef_tbl,
};

const Sint32 *const pl09_unk_04[] = {
	pl09_own_00, pl09_own_01, pl09_nml_54, pl09_nml_56, pl09_nml_58, pl09_own_30,
	pl09_own_50, pl09_own_51, 0,
};

const Sint32 *const *const pl09_grp_tbl[] = {
	pl09_nml_tbl, pl09_dm_tbl, pl09_own_tbl, pl09_atck_tbl, pl09_nml_tbl, pl09_dm_tbl,
	pl09_own_tbl, pl09_atck_tbl, pl09_nml_tbl, pl09_dm_tbl, pl09_own_tbl, pl09_atck_tbl,
};

const Sint32 *const pl09_nml_tbl[] = {
	pl09_nml_00, pl09_nml_01, pl09_nml_02, pl09_nml_03, pl09_nml_04, pl09_nml_05,
	pl09_nml_06, pl09_nml_07, pl09_nml_08, pl09_nml_09, pl09_nml_10, pl09_nml_11,
	pl09_nml_12, pl09_nml_13, pl09_nml_14, pl09_nml_15, pl09_nml_16, pl09_nml_17,
	pl09_nml_18, pl09_nml_19, pl09_nml_20, pl09_nml_21, pl09_nml_22, pl09_nml_23,
	pl09_nml_24, pl09_nml_25, pl09_nml_26, pl09_nml_27, pl09_nml_28, pl09_nml_29,
	pl09_nml_30, pl09_nml_31, pl09_nml_32, pl09_nml_33, pl09_nml_34, pl09_nml_35,
	pl09_nml_36, pl09_nml_37, pl09_nml_34, pl09_nml_39, pl09_nml_40, pl09_nml_02,
	pl09_nml_42, pl09_nml_42, pl09_nml_44, pl09_nml_45, pl09_nml_46, pl09_nml_45,
	pl09_nml_44, pl09_nml_44, pl09_nml_00, pl09_nml_51, pl09_nml_52, pl09_nml_52,
	pl09_nml_54, pl09_nml_55, pl09_nml_56, pl09_nml_56, pl09_nml_58, pl09_nml_58,
	pl09_nml_00, pl09_nml_00, pl09_nml_00, pl09_nml_00, pl09_nml_64, pl09_nml_65,
	pl09_nml_30, pl09_nml_51, pl09_nml_36, pl09_nml_44, pl09_nml_45, pl09_nml_46,
	pl09_nml_45, pl09_nml_44, pl09_nml_42, pl09_nml_42, pl09_nml_00, pl09_nml_77,
	pl09_nml_78, pl09_nml_79, pl09_nml_80, pl09_nml_81, pl09_nml_82, pl09_nml_83,
	pl09_nml_65, pl09_nml_85, pl09_nml_85, pl09_nml_85, pl09_nml_85, pl09_nml_85,
	pl09_nml_85, pl09_nml_85, pl09_nml_85, pl09_nml_85, pl09_nml_85, pl09_nml_85,
	pl09_nml_96, pl09_nml_85, pl09_nml_98, pl09_nml_99, pl09_nml_00, pl09_nml_101,
	0,
};

const Sint32 *const pl09_atck_tbl[] = {
	pl09_atck_00, pl09_atck_00, pl09_atck_02, pl09_atck_03, pl09_atck_04, pl09_atck_04,
	pl09_atck_06, pl09_atck_07, pl09_atck_08, pl09_atck_09, pl09_atck_10, pl09_atck_11,
	pl09_atck_12, pl09_atck_13, pl09_atck_14, pl09_atck_15, pl09_atck_16, pl09_atck_17,
	pl09_atck_18, pl09_atck_19, pl09_atck_20, pl09_atck_00, pl09_atck_00, pl09_atck_02,
	pl09_atck_24, pl09_atck_25, pl09_atck_03, pl09_atck_04, pl09_atck_04, pl09_atck_07,
	pl09_atck_07, pl09_atck_06, pl09_atck_06, pl09_atck_08, pl09_atck_34, pl09_atck_09,
	pl09_atck_10, pl09_atck_20, pl09_atck_11, pl09_atck_12, pl09_atck_40, pl09_atck_13,
	pl09_atck_14, pl09_atck_43, pl09_atck_15, pl09_atck_16, pl09_atck_46, pl09_atck_17,
	pl09_atck_18, pl09_atck_49, pl09_atck_19, 0,
};

const Sint32 *const pl09_own_tbl[] = {
	pl09_own_00, pl09_own_01, pl09_own_02, pl09_own_03, pl09_own_03, pl09_own_05,
	pl09_own_06, pl09_own_06, pl09_own_08, pl09_own_09, pl09_own_09, pl09_own_11,
	pl09_own_11, pl09_own_11, pl09_own_14, pl09_own_15, pl09_own_15, pl09_own_17,
	pl09_own_18, pl09_own_19, pl09_own_20, pl09_own_21, pl09_own_22, pl09_own_23,
	pl09_nml_00, pl09_nml_64, pl09_own_26, pl09_nml_54, pl09_nml_56, pl09_nml_58,
	pl09_own_30, pl09_own_31, pl09_own_32, pl09_own_33, pl09_own_34, pl09_own_35,
	pl09_own_36, pl09_own_36, pl09_own_38, pl09_own_39, pl09_own_40, pl09_own_41,
	pl09_own_42, pl09_own_43, pl09_own_44, pl09_own_45, pl09_own_45, pl09_own_47,
	pl09_own_48, pl09_own_48, pl09_own_50, pl09_own_51, pl09_own_52, pl09_own_53,
	pl09_own_54, pl09_own_55, pl09_own_55, pl09_own_57, pl09_own_58, pl09_own_59,
	pl09_own_60, pl09_own_61, 0,
};

const Sint32 *const pl09_dm_tbl[] = {
	pl09_dm_00, pl09_dm_01, pl09_dm_02, pl09_dm_03, pl09_dm_04, pl09_dm_05,
	pl09_dm_06, pl09_dm_07, pl09_dm_08, pl09_dm_09, pl09_nml_21, pl09_nml_22,
	pl09_nml_23, pl09_nml_24, pl09_nml_25, pl09_nml_26, pl09_nml_27, pl09_nml_28,
	pl09_nml_29, pl09_dm_19, pl09_dm_20, pl09_dm_21, pl09_dm_22, pl09_dm_23,
	pl09_dm_24, pl09_dm_25, pl09_dm_26, pl09_dm_27, pl09_dm_19, pl09_dm_21,
	pl09_nml_30, pl09_dm_31, pl09_dm_32, pl09_dm_33, pl09_dm_34, pl09_nml_00,
	pl09_dm_36, pl09_dm_37, pl09_dm_37, pl09_dm_39, pl09_dm_39, pl09_dm_41,
	pl09_dm_42, pl09_nml_52, pl09_dm_44, pl09_dm_45, pl09_dm_46, pl09_dm_47,
	pl09_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl09_win0, pl09_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl09_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl09_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl09_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    67,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    66,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl09_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    66,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_09_loop ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl09_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   9,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,  48,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl09_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,  72,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0, 111,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_03 ),
};

/* nml 10: pl_turn_set */
const Sint32 pl09_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    77,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl09_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    80,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    81,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    67,     -1,   2,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl09_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl09_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl09_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl09_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl09_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl09_nml_20[] = {
	CG_FRAME(     7,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,     86,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl09_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     1,   0,     38,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl09_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     1,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl09_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     1,   0,     38,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     1,   0,     38,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     1,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl09_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   2,    0,   3,     0,   0,     2,   0,     38,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl09_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    90,     -1,   2,    0,   3,     0,   0,     2,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl09_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    90,     -1,   2,    0,   3,     0,   0,     2,   0,     38,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   2,    0,   3,     0,   0,     2,   0,     38,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     2,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_26_loop ),
};

const Sint32 pl09_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   185,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   186,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl09_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   185,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    73,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     3,   0,     38,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_29_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl09_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   127,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   128,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   129,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   130,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   131,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,  12,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   133,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl09_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   130,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   127,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_31 ),
};

/* nml 31: pl_dm46 */
const Sint32 pl09_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   130,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   127,     -1,   5,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_31 ),
};

/* nml 36: pl09_appear0 */
const Sint32 pl09_nml_36[] = {
	CG_FRAME(     1,          0,    0,    0,   145,     -1,   0,    0,  21,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   145,     -1,   0,    0,  21,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   146, 0xf000,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   0,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   149,     -1,   0,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   149,     -1,   0,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   147,     -1,   0,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   149,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   150,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   151,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    61,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_36_loop ),
};

const Sint32 pl09_nml_98[] = {
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   191,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   192,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   204,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_99[] = {
	CG_FRAME(     8,          0,    0,    0,   296,     -1,   0,    0,   3,     0,   0,     0, 146,     62,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   297,     -1,   0,    0,   3,     0,   0,     0, 154,     62,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   298,     -1,   0,    0,  21,     0,   0,     0,   0,     62,     2,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    1,   299,     -1,   0,    0,   3,     0,   0,     0, 160,     62,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    61,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    65,     -1,   0,    0,  10,     0,   0,     0,   0,     62,     2,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,   -1,   264,     -1,   0,    0,   2,     0,   0,     0, 160,     62,     2,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   265,     -1,   0,  138,  25,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   270,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

/* nml 64: pl09_appear0; own 25: pl09_sp40 */
const Sint32 pl09_nml_64[] = {
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   159, 0x3010,   1,    0,  28,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,  28,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,  28,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_64_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_64_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl09_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl09_catch1; nml 38: pl09_roll1, pl_dash_ism1 */
const Sint32 pl09_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,    93,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    94,     -1,  14,    0,   3,     0,   0,     0, 111,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl09_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,    96,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    97,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    98, 0x1336,  14,    0,   3,     0,   0,     0,   2,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    99,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   101, 0x1337,  14,    0,   3,     0,   0,     0,   2,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl09_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   102,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl09_catch1 */
const Sint32 pl09_nml_35[] = {
	CG_FRAME(     1,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl09_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0, 157,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl09_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0, 157,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl09_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   110,     -1,  85,    0,  27,     0,   0,     0, 158,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   111,     -1,  85,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   112,     -1,  85,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   113,     -1,  85,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   114,     -1,  85,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   114,     -1,  85,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl09_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   3,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   115,     -1,  86,    0,  27,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,  86,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,  86,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,  86,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,  86,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   120,     -1,  86,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_44[] = {
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   158,     -1,   1,    0,  21,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   158,     -1,   1,    0,  21,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   158,     -1,   1,    0,  21,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_44_loop ),
};

const Sint32 pl09_nml_45[] = {
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0, 155,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   155,     -1,   1,    0,  20,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_45_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_45_loop ),
};

const Sint32 pl09_nml_46[] = {
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   164,     -1,   1,    0,  20,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_46_loop ),
};

const Sint32 pl09_nml_96[] = {
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_96_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_96_loop ),
};

const Sint32 pl09_nml_78[] = {
	CG_FRAME(    12,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_78 ),
};

const Sint32 pl09_nml_79[] = {
	CG_FRAME(    16,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_79_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_79_loop ),
};

const Sint32 pl09_nml_80[] = {
	CG_FRAME(     8,          0,    0,    0,    78,     -1,   0,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,    78,     -1,   0,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    77,     -1,   0,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   158,     -1,   0,    0,  21,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_80_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   159,     -1,   0,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_80_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl09_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl09_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_00 ),
};

const Sint32 pl09_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   190, 0x1120,  72,    0,   4,     0,   0,     0, 123,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,  72,    1,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   192,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  72,    0,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1221,  72,    0,   5,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   233,     -1,  82,    2,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   234,     -1,  82,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,  82,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,  72,    0,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,  72,    0,   5,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210, 0x1120,  65,    0,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,  65,    3,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,  65,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_25[] = {
	CG_FRAME(     2,          0,    0,    0,   194,     -1,  83,    0,  33,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,  92,    0,   6,     0,   0,     0, 123,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196, 0x1221,  92,    4,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197,     -1,  93,    5,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   198,     -1,  93,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   199,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   200,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   200,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   208,     -1,  72,    0,  31,     0,   0,     0, 123,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209, 0x1221,  72,    0,   6,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,  65,    6,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   209,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0, 154,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1123,   1,    0,   4,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  72,    7,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   204,     -1,  66,    8,   0,     0,   0,     0, 210,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_07[] = {
	CG_FRAME(     2,          0,    0,    1,   201,     -1,  72,    0,   0,     0,   0,     0, 155,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   202, 0x1224,  72,    0,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   238,     -1,  74,   54,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   239,     -1,  56,    9,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   238,     -1,  74,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_31[] = {
	CG_FRAME(     6,          0,    0,    0,   238,     -1,  72,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   201,     -1,  72,    0,  32,     0,   0,     0, 154,    110,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205, 0x1224,  72,    0,   6,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206,     -1,  69,   10,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   207,     -1,  70,   11,   0,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   206,     -1,  69,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   212, 0x1120,   2,    0,   4,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   213,     -1,  57,   12,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   212,     -1,  57,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_34[] = {
	CG_FRAME(     5,          0,    0,    0,   212, 0x1120,   2,    0,   5,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,  57,   13,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,  57,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_09[] = {
	CG_FRAME(     5,          0,    0,    0,   215, 0x1221,   2,    0,   6,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   216,     -1,  43,   14,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   217, 0x1123,   2,    0,   4,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,  24,   15,   0,     0,   0,     0, 209,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,    81,     -1,  27,    0,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219,     -1,  81,    0,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220, 0x1224,  67,    0,   5,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   221,     -1,  68,   16,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,  67,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,    81,     -1,  27,    0,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  81,    0,   0,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220, 0x1224,  67,    0,   6,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   221,     -1,  68,   17,   0,     0,   0,     0, 210,    134,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   220,     -1,  67,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
};

/* atck 12: pl09_jatck_set */
const Sint32 pl09_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   222, 0x1120,  29,    0,   4,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   223,     -1,  33,   18,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_40[] = {
	CG_FRAME(     4,          0,    0,    0,   222, 0x1120,  31,    0,   5,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,  34,   19,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  34,    0,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,  31,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  31,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 13: pl09_jatck_set */
const Sint32 pl09_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   222,     -1,  29,    0,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224, 0x1221,  29,    0,   6,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,  35,   20,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 14: pl09_jatck_set */
const Sint32 pl09_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   226, 0x1123,  29,    0,   4,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   227,     -1,  40,   21,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_43[] = {
	CG_FRAME(     6,          0,    0,    0,   241, 0x1123,  31,    0,   5,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   242,     -1,  36,   22,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  31,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 15: pl09_jatck_set */
const Sint32 pl09_atck_15[] = {
	CG_FRAME(     5,          0,    0,    0,   228, 0x1224,  29,    0,   6,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   230,     -1,  37,   23,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 16: pl09_jatck_set */
const Sint32 pl09_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   222, 0x1120,  29,    0,   4,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   223,     -1,  33,   24,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_46[] = {
	CG_FRAME(     4,          0,    0,    0,   222, 0x1120,  31,    0,   5,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,  34,   25,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  34,    0,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,  31,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    73,     -1,  31,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 17: pl09_jatck_set */
const Sint32 pl09_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   222,     -1,  29,    0,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224, 0x1221,  29,    0,   6,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,  35,   26,   0,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 18: pl09_jatck_set */
const Sint32 pl09_atck_18[] = {
	CG_FRAME(     5,          0,    0,    0,   226, 0x1123,  29,    0,   4,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   227,     -1,  40,   27,   0,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

const Sint32 pl09_atck_49[] = {
	CG_FRAME(     8,          0,    0,    0,   241, 0x1123,  31,    0,   5,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   242,     -1,  39,   28,   0,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  31,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* atck 19: pl09_jatck_set */
const Sint32 pl09_atck_19[] = {
	CG_FRAME(     5,          0,    0,    0,   228, 0x1224,  29,    0,   6,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   230,     -1,  37,   29,   0,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  29,    0,   3,    16,   0,     0,   0,    158,     0,      0,    0,     0 ),
};

/* own 0: pl09_nage10 */
const Sint32 pl09_own_00[] = {
	CG_FRAME(     8,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0, 146,    182,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0, 154,    182,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   298,     -1,   1,    0,  21,     0,   0,     0,   0,    182,     2,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   299, 0x3010,   1,    0,   3,     0,   0,     0,   0,    182,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     3,      0,    0,     0 ),
};

const Sint32 pl09_own_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   301, 0x300d,   1,    0,  17,     0,   0,     0, 154,    182,     4,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    2,   301,     -1,   1,    0,  17,     0,   0,     0, 154,    182,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   303,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     6,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0, 146,    182,     3,      0,    0,     0 ),
	CG_NEXT( pl09_own_00_loop ),
};

/* own 1: pl09_nage12 */
const Sint32 pl09_own_01[] = {
	CG_FRAME(     6,          0,    0,    0,   303,     -1,   1,    0,  18,     0,   0,     0, 154,    182,     6,      0,    0,     0 ),
	CG_FRAME(    25,          0,    0,    0,   300,     -1,   1,    0,  18,     0,   0,     0, 154,    182,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   302, 0x300d,   1,    0,  18,     0,   0,     0, 154,    182,     5,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_01_loop ),
};

/* own 50: pl09_nage00 */
const Sint32 pl09_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   258,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     9,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293, 0x300c,   1,    0,   3,     0,   0,     0,   0,    182,    10,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   293,     -1,   1,    0,  17,     0,   0,     0,   0,    182,    11,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_51[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   3,    0,   3,     0,   0,     0,   0,    182,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   3,    0,   3,     0,   0,     0,   0,    182,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   3,    0,   3,     0,   0,     0,   0,    182,    15,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,    -1,     -1,   3,    0,  17,     0,   0,     0,   0,    182,    16,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 2: pl09_sp10 (2 + atck_level) */
const Sint32 pl09_own_02[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   248, 0x3018,   1,    0,   1,     0,   0,     0, 126,    182,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    2,   249,     -1,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_03[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   248, 0x3018,   1,    0,   1,     0,   0,     0, 126,    182,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    37,          0,    0,    2,   249,     -1,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 58: pl09_sp10 (58 + atck_level) */
const Sint32 pl09_own_58[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   248, 0x3018,   1,    0,   1,     0,   0,     0, 126,    182,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,    2,   249,     -1,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_59[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    1,   248, 0x3018,   1,    0,   1,     0,   0,     0, 126,    182,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   249, 0x3029,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,    2,   249,     -1,  58,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,  83,    0,   3,     0,   0,     0,   0,    110,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 5: pl09_sp10 (5 + atck_level) */
const Sint32 pl09_own_05[] = {
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   2,    0,   1,     0,   0,     0, 160,    182,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    1,   251, 0x3018,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252, 0x3029,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    37,          0,    0,    2,   252,     -1,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   214,     -1,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_06[] = {
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   2,    0,   1,     0,   0,     0, 160,    182,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    1,   251, 0x3018,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252, 0x3029,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,    2,   252,     -1,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   214,     -1,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 60: pl09_sp10 (60 + atck_level) */
const Sint32 pl09_own_60[] = {
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   2,    0,   1,     0,   0,     0, 160,    182,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    1,   251, 0x3018,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252, 0x3029,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    2,   252,     -1,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   214,     -1,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_61[] = {
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   2,    0,   1,     0,   0,     0, 160,    182,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    1,   251, 0x3018,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   252, 0x3029,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    2,   252,     -1,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   214,     -1,   2,    0,   3,     0,   0,     0,   0,    134,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   214,     -1,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 8: pl09_sp30 (8 + atck_level) */
const Sint32 pl09_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,    65, 0x301a,  55,    0,  12,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    66, 0x3028,  55,    0,  12,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259, 0x1024,  26,   30,   2,     0,   0,     0, 115,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,  31,   31,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   260,     -1,  31,   31,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  31,   32,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   262,     -1,  31,   32,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,    65, 0x301a,  55,    0,  12,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   259, 0x3028,  26,    0,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1024,  26,    0,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  26,    0,   2,     0,   0,     0, 115,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   260,     -1,  31,    0,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,  31,   33,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  31,   34,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   262,     -1,  31,   35,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,    65, 0x301a,  55,    0,  12,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    66, 0x3028,  55,    0,  12,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259, 0x1024,  26,   36,   2,     0,   0,     0, 115,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,  31,   37,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   260,     -1,  31,   37,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  31,   38,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   262,     -1,  31,   38,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 11: pl09_sp32 */
const Sint32 pl09_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,    74,     -1,  31,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,  31,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    72,     -1,  29,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_14[] = {
	CG_FRAME(     4,          0,    0,    1,    65,     -1,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,    0,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x301b,  17,    0,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x1024,  17,   39,   2,     0,   0,     0, 126,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254,     -1,  60,  145,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  61,   40,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  62,   40,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    1,    65,     -1,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,   41,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   253, 0x301b,  90,   41,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254, 0x1024,  60,   42,   2,     0,   0,     0, 126,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  61,   43,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  62,   44,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  62,   45,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_15[] = {
	CG_FRAME(     4,          0,    0,    1,    65,     -1,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,   46,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   253, 0x301b,  90,   46,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254, 0x1024,  60,   47,   2,     0,   0,     0, 126,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  61,   48,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,   49,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,   50,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,   51,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,   52,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_17[] = {
	CG_FRAME(     2,          0,    0,    0,   258,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 18: pl09_sp04, pl09_sp58 */
const Sint32 pl09_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 47: pl09_sp00 (47 + atck_level) */
const Sint32 pl09_own_47[] = {
	CG_FRAME(     1,          0,    0,    0,    66, 0x301b,  16,    0,  10,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   250, 0x1021,  16,    0,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   264, 0x3028,  94,  137,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   265,     -1,  87,  138,  25,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_47_loop ),
};

const Sint32 pl09_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     3,          0,    0,    0,    65,     -1,  16,    0,  10,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263, 0x301b,  16,    0,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   264, 0x1024,  16,  139,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   264, 0x3028,  89,  139,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   265,     -1,  87,  140,  25,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	0x00003424,
};

const Sint32 pl09_own_48[] = {
	CG_FRAME(     1,          0,    0,    0,    66, 0x301b,  16,    0,  10,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   250, 0x1021,  16,    0,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   264, 0x3028,  16,  141,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    19,          0,    0,    0,   265,     -1,  87,  142,  25,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,  88,    0,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   3,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,  88,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_48_loop ),
};

/* own 21: pl09_sp60 (21 + atck_level) */
const Sint32 pl09_own_21[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    1,    0,    65,     -1,  16,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271, 0x301f,  81,    0,  16,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x3028,  67,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   273,     -1,  68,   81,   2,     0,   0,     0, 209,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  81,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  23,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1024,   1,    0,   2,     0,   0,     0, 126,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  77,   82,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  77,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   280,     -1,  77,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   281,     -1,  22,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282, 0x133d,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   16,   282, 0x1024,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   17,   283,     -1,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   83,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   84,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   85,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   86,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   18,   284,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   19,   285,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   22,   286,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    7,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    7,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_22[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    1,    0,    65,     -1,  16,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   271, 0x301f,  81,    0,  16,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x3028,  67,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   273, 0x1024,  68,   87,   2,     0,   0,     0, 209,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  81,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  23,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1024,   1,    0,   2,     0,   0,     0, 126,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  77,   88,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  77,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  22,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288, 0x1024,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  78,   89,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,   1,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   280,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   281,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   282, 0x133d,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   16,   282, 0x1024,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   17,   283,     -1,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   90,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   91,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   92,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   93,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   18,   284,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   19,   285,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   22,   286,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    7,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_23[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    1,    0,    65,     -1,  16,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   271, 0x301f,  81,    0,  16,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x3028,  67,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   273, 0x1024,  68,   94,   2,     0,   0,     0, 209,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  81,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  23,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278, 0x1024,   1,    0,   2,     0,   0,     0, 126,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  77,   95,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  77,    0,   2,     0,   0,     0, 127,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288, 0x1024,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  78,   96,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   280,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   281,     -1,   1,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    4,   282, 0x133d,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   16,   282, 0x1024,  63,    0,  24,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   17,   283, 0x1050,  63,    0,   2,     0,   0,     0,   0,    206,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   97,   2,     0,   0,     0,   0,    206,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   98,   2,     0,   0,     0,   0,    206,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,   99,   2,     0,   0,     0,   0,    206,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,   18,   284,     -1,  64,  100,   2,     0,   0,     0,   0,    206,     0,      0,   15,     0 ),
	CG_FRAME(     3,          0,    0,   18,   284,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,   15,     0 ),
	CG_FRAME(     3,          0,    0,   19,   285,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,   16,     0 ),
	CG_FRAME(     3,          0,    0,   22,   286,     -1,  63,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    7,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 54: pl09_sp65 (54 + atck_level) */
const Sint32 pl09_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     3,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,    65,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,  55,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 57: pl09_sp70 */
const Sint32 pl09_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  17,    0,   1,     0,   0,     0, 115,    182,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   251, 0x301c,  17,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252, 0x301d,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    43,          0,    0,    2,   252, 0x3029,  59,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    67,     -1,   2,    0,   1,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

/* own 20: pl09_sp70 */
const Sint32 pl09_own_20[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,  29,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   248, 0x301c,  16,    0,   1,     0,   0,     0, 126,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249, 0x3029,  76,    0,   1,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    2,   249, 0x301d,  76,    0,   1,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 32: pl09_sp50 (32 + atck_level) */
const Sint32 pl09_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   290,     -1,  16,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,  26,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,  26,   57,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   260, 0x1024,  31,   58,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   260, 0x301e,  31,   58,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   261, 0x3028,  31,   59,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   262,     -1,  31,   60,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   290,     -1,  16,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,  26,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,  26,  109,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   260, 0x1024,  31,  110,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   260, 0x301e,  31,  110,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   261, 0x3028,  31,  111,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   262,     -1,  31,  112,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  16,    0,   2,     0,   0,     0, 115,    206,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    1,    0,   290, 0x301c,  16,    0,  14,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   290,     -1,  16,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,  26,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,  26,  113,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   260, 0x1024,  31,  114,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   260, 0x301e,  31,  114,  15,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   261, 0x3028,  31,  115,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   262,     -1,  31,  116,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 35: pl09_sp54 (35 + atck_level) */
const Sint32 pl09_own_35[] = {
	CG_FRAME(     2,          0,    0,    3,    74,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    73,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,    72,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    4,    72,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_36[] = {
	CG_FRAME(     2,          0,    0,    3,    74,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    73,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,    72,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    4,    72,     -1,  31,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 38: pl09_sp55 (38 + atck_level) */
const Sint32 pl09_own_38[] = {
	CG_FRAME(     4,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    5,   253, 0x1024,  75,   61,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    5,   254,     -1,  60,   62,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    6,   255,     -1,  61,   63,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_39[] = {
	CG_FRAME(     4,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    5,   253, 0x1024,  75,   64,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    5,   254,     -1,  60,   65,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   66,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   67,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   68,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   69,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   255,     -1,  61,   70,   2,     0,   0,     0,   0,    206,    61,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_40[] = {
	CG_FRAME(     2,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    5,   253, 0x1024,  75,   71,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   254,     -1,  60,   72,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    6,   255,     -1,  61,   73,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   256,     -1,  71,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,  30,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

/* own 41: pl09_sp58 */
const Sint32 pl09_own_41[] = {
	CG_FRAME(     3,          0,    0,    0,    72,     -1,  29,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   253,     -1,  75,   74,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   254,     -1,  60,   75,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   76,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   77,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   78,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   79,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   255,     -1,  61,   80,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_52[] = {
	CG_FRAME(     3,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    5,   264,     -1,  89,   71,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   264,     -1,  89,   72,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    6,   265,     -1,  87,   73,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   266,     -1,  88,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   267,     -1,   3,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   268,     -1,  88,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   269,     -1,  88,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_52_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,  88,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_52_loop ),
};

const Sint32 pl09_own_53[] = {
	CG_FRAME(     3,          0,    0,    0,   270,     -1,  88,    0,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,    65, 0x3028,  55,    0,  23,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   264,     -1,  89,   74,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    5,   264,     -1,  89,   75,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   265,     -1,  87,   76,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   265,     -1,  87,   77,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   265,     -1,  87,   78,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   265,     -1,  87,   79,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   265,     -1,  87,   80,   2,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    6,   266,     -1,  88,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    6,   267,     -1,   3,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    6,   268,     -1,  88,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   269,     -1,  88,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_53_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,  88,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_53_loop ),
};

const Sint32 pl09_own_19[] = {
	CG_FRAME(    16,          0,    0,    0,   243,     -1,   1,    0,   8,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,  41,    0,   0,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   245,     -1,  41,    0,   7,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   246,     -1,  21,   53,  19,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246,     -1,  21,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   245,     -1,  41,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   244,     -1,  41,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_26[] = {
	CG_FRAME(    16,          0,    0,    1,   243,     -1,   1,    0,   8,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   253, 0x3028,  75,  102,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254,     -1,  60,  103,  10,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  104,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  105,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  106,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  107,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  108,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   305,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   306,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   307,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   308,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   309,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   310,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   311,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   312,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   339,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   341,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   340,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   321,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   322,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   323,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   324,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   325,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   326,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   327,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   328,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   329,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   330,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   330,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   319,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   320,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   320,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   317,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   318,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   318,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_00 ),
};

const Sint32 pl09_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  91,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  45,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl09_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   304,     -1,  91,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_01_loop ),
};

const Sint32 pl09_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  45,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  46,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305, 0x3028,  45,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl09_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   304,     -1,  91,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl09_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  46,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   307,     -1,  48,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   306,     -1,  46,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  45,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl09_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   304,     -1,  91,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_03_loop ),
};

const Sint32 pl09_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl09_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl09_dm_04_loop ),
};

const Sint32 pl09_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,  50,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl09_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl09_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl09_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  50,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   311,     -1,  51,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,  50,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   309,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl09_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl09_dm_06_loop ),
};

const Sint32 pl09_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,     14,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  52,    0,   3,     0,   0,     0,   0,     14,     0,      9,    0,     0 ),
};

const Sint32 pl09_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,     14,     0,      8,    0,     0 ),
	CG_NEXT( pl09_dm_07_loop ),
};

const Sint32 pl09_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   314,     -1,  52,    0,   3,     0,   0,     0,   0,     14,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   315,     -1,  53,    0,   3,     0,   0,     0,   0,     14,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  52,    0,   3,     0,   0,     0,   0,     14,     0,      9,    0,     0 ),
};

const Sint32 pl09_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,     14,     0,      8,    0,     0 ),
	CG_NEXT( pl09_dm_08_loop ),
};

const Sint32 pl09_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  53,    0,   3,     0,   0,     0,   0,     14,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   316,     -1,  53,    0,   3,     0,   0,     0,   0,     14,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,  53,    0,   3,     0,   0,     0,   0,     14,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,     14,     0,      9,    0,     0 ),
};

const Sint32 pl09_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,     14,     0,      8,    0,     0 ),
	CG_NEXT( pl09_dm_09_loop ),
};

const Sint32 pl09_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   310,     -1,  51,    0,   3,     0,   0,     0,   0,     14,     0,      6,    0,     0 ),
};

const Sint32 pl09_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   322,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     14,    0,     0 ),
};

const Sint32 pl09_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   323,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     15,    0,     0 ),
	CG_NEXT( pl09_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl09_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   326,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,     12,    0,     0 ),
	CG_NEXT( pl09_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl09_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   327,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,     12,    0,     0 ),
	CG_NEXT( pl09_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl09_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1,   8,    0,   3,     0,   0,    -1,   0,     14,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,   8,    0,   3,     0,   0,    -1,   0,     14,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl09_dm_27[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,   330,     -1,   8,    0,   3,     0,   0,    -1, 160,     14,     0,     12,    0,     0 ),
};

const Sint32 pl09_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   312,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   310,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl09_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   324,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl09_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl09_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl09_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    90, 0x3028,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   140,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   187,     -1,   3,    0,  26,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   188,     -1,   3,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   189,     -1,   3,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_45_loop ),
};

const Sint32 pl09_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   319,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   320,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_23_loop ),
};

const Sint32 pl09_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   317,     -1,   8,    0,   3,     0,   0,    -1, 160,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   318,     -1,   8,    0,   3,     0,   0,    -1,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl09_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   321,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     13,    0,     0 ),
};

const Sint32 pl09_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   322,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     14,    0,     0 ),
};

const Sint32 pl09_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   323,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     15,    0,     0 ),
};

const Sint32 pl09_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   324,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     16,    0,     0 ),
};

const Sint32 pl09_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   325,     -1,   4,    0,   3,     0,   0,     0,   0,     14,     0,     17,    0,     0 ),
	CG_NEXT( pl09_dm_42 ),
};

const Sint32 pl09_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   322,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   7,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_24_loop ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl09_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    65,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    65,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_25_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl09_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0, 160,     14,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0, 160,     14,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_26 ),
};

/* dm 47: dm_kuzure */
const Sint32 pl09_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   6,    0,   3,     0,   0,     0, 147,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   344,     -1,   6,    0,   3,     0,   0,     0, 154,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   6,    0,   3,     0,   0,     0, 158,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   346,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   347,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   348,     -1,   6,    0,   3,     0,   0,     0, 127,     14,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350, 0x1333,   6,    0,   3,     0,   0,     0, 168,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   352,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   353,     -1,   6,    0,   3,     0,   0,    -1,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0, 146,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   6,    0,   3,     0,   0,     0, 147,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0, 147,     14,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    65,     -1,   6,    0,   3,     0,   0,     0, 154,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    65,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl09_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   6,    0,   3,     0,   0,     0, 147,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   344,     -1,   6,    0,   3,     0,   0,     0, 154,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,   6,    0,   3,     0,   0,     0, 158,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   346,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   347,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   348,     -1,   6,    0,   3,     0,   0,     0, 127,     14,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350, 0x1333,   6,    0,   3,     0,   0,     0, 168,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   352,     -1,   6,    0,   3,     0,   0,     0,   0,     14,     0,      0,    0,     0 ),
};

const Sint32 pl09_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   353,     -1,   6,    0,   3,     0,   0,    -1, 160,     14,     0,      0,    0,     0 ),
	CG_NEXT( pl09_dm_48_loop ),
};

const Sint32 pl09_nml_82[] = {
	CG_FRAME(    10,          0,    0,    0,   178,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   179,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   180,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   181,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    61,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_82_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    61,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_82_loop ),
};

const Sint32 pl09_nml_83[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   184,     -1,   0,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_83 ),
};

/* nml 65: pl09_appear0 */
const Sint32 pl09_nml_65[] = {
	CG_FRAME(    10,          0,    0,    0,   168,     -1,   1,    0,  21,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(    16,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(    10,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
};

const Sint32 pl09_nml_65_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    2,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,   17,     0 ),
	CG_NEXT( pl09_nml_65_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl09_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0, 146,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0, 154,     62,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_101[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0, 160,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_101 ),
};

const Sint32 pl09_nml_77[] = {
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,  30,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_77_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_77_loop ),
};

const Sint32 pl09_nml_81[] = {
	CG_FRAME(     4,          0,    0,    0,    74,     -1,   3,    0,  30,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
};

const Sint32 pl09_nml_81_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_81_loop ),
};

const Sint32 pl09_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(    16,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
};

const Sint32 pl09_own_42_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_NEXT( pl09_own_42_loop ),
};

const Sint32 pl09_own_43[] = {
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,  21,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(    10,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
};

const Sint32 pl09_own_43_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    2,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    206,     0,      0,   17,     0 ),
	CG_NEXT( pl09_own_43_loop ),
};

const Sint32 pl09_own_44[] = {
	CG_FRAME(     4,          0,    0,    1,    65, 0x3019,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,  144,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   253,     -1,  90,  144,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254,     -1,  60,  117,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  61,  118,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  62,  118,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_44_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_44_loop ),
};

const Sint32 pl09_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    1,    65, 0x3019,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,  119,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   253,     -1,  90,  119,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254,     -1,  60,  120,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  61,  121,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  62,  122,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  62,  123,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	0x00005994,
};

const Sint32 pl09_own_45[] = {
	CG_FRAME(     4,          0,    0,    1,    65, 0x3019,  17,    0,  11,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   253, 0x3028,  17,  124,  23,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   253,     -1,  90,  124,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   254,     -1,  60,  125,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  61,  126,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  127,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  128,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  129,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  62,  130,   2,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   256,     -1,  71,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   257,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
};

const Sint32 pl09_own_45_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,  30,    0,   3,     0,   0,     0,   0,    182,     0,      0,    0,     0 ),
	CG_NEXT( pl09_own_45_loop ),
};

const Sint32 pl09_nml_85[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     62,     0,      0,    0,     0 ),
	CG_NEXT( pl09_nml_85 ),
};

const Sint32 *const pl09_shot_tbl[] = {
	pl09_shot_00, pl09_shot_01, pl09_shot_02, pl09_shot_03, pl09_shot_04, pl09_shot_05,
	pl09_shot_06, pl09_shot_07, pl09_shot_08, pl09_shot_09, 0,
};

const Sint32 *const pl09_ef_tbl[] = {
	pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00,
	pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00, pl09_ef_00,
	pl09_ef_00, pl09_ef_13, pl09_ef_14, pl09_ef_15, pl09_ef_16, pl09_ef_17,
	0,
};

const Sint32 pl09_ef_00[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0, 255,    255,     1,    128,    0,     0 ),
};

const Sint32 pl09_unused_05[] = {	/* nothing reaches it */
	0xffffffff,
	0x00005b38,
	0x00000001,
	0xffff0001,
	0x00008001,
	0xffffffff,
	0x00005b4c,
	0x00000001,
	0xffff0002,
	0x00000001,
	0xffffffff,
	0x00000001,
	0xffff0003,
	0x00008001,
	0xffffffff,
	0x00005b60,
	0x00000001,
	0xffff0004,
	0x00008001,
	0xffffffff,
	0x00005b84,
	0x00000001,
	0xffff0005,
	0x00008001,
	0xffffffff,
	0x00005b98,
	0x00000001,
	0xffff0006,
	0x00008001,
	0xffffffff,
	0x00005bac,
	0x00000001,
	0xffff0007,
	0x00008001,
	0xffffffff,
	0x00005bc0,
	0x00000001,
	0xffff0008,
	0x00008001,
	0xffffffff,
	0x00005bd4,
	0x00000001,
	0xffff0009,
	0x00000001,
	0xffffffff,
	0x00000001,
	0xffff000a,
	0x00008001,
	0xffffffff,
	0x00005be8,
	0x00000001,
	0xffff000b,
	0x00008001,
	0xffffffff,
	0x00005c0c,
	0x00000001,
	0xffff000c,
	0x00008001,
	0xffffffff,
	0x00005c20,
	0x00000001,
	0xffff000d,
	0x00008001,
	0xffffffff,
	0x00005c34,
};

const Sint32 pl09_ef_13[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl09_ef_13 ),
};

const Sint32 pl09_ef_14[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl09_ef_14 ),
};

const Sint32 pl09_ef_15[] = {
	CG_EF_FRAME(     1,          0,    0,    1,    36,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    38,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    39,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    40,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    41,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    42,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    43,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    44,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    45,     -1 ),
	CG_NEXT( pl09_ef_15 ),
};

const Sint32 pl09_ef_16[] = {
	CG_EF_FRAME(     1,          0,    0,    2,    46,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    47,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    48,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    49,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    2,    52,     -1 ),
};

const Sint32 pl09_ef_16_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    2,    -1,     -1 ),
	CG_NEXT( pl09_ef_16_loop ),
};

const Sint32 pl09_ef_17[] = {
	CG_EF_FRAME(     7,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl09_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_00_loop ),
};

const Sint32 pl09_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_01_loop ),
};

const Sint32 pl09_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_02_loop ),
};

const Sint32 pl09_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_03_loop ),
};

const Sint32 pl09_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  2050, 0x0000,   0,    0,   0,     0, 255,    -1, 255,    255,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_04_loop ),
};

const Sint32 pl09_shot_05[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_05_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_05_loop ),
};

const Sint32 pl09_shot_06[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_06_loop ),
};

const Sint32 pl09_shot_07[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_07_loop ),
};

const Sint32 pl09_shot_08[] = {
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_08_loop ),
};

const Sint32 pl09_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl09_shot_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl09_shot_09_loop ),
};
