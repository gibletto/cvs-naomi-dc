/* Benimaru (fighter 27): the animations, PL1B_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl1b_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1b_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1b.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1b_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1b_shot_NN, pl1b_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl1b_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1b_hit.c)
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

extern const Sint32 pl1b_nml_00[], pl1b_nml_01[], pl1b_nml_02[], pl1b_nml_03[], pl1b_nml_04[], pl1b_nml_05[],
	pl1b_nml_06[], pl1b_nml_06_loop[], pl1b_nml_07[], pl1b_nml_08[], pl1b_nml_09[], pl1b_nml_09_loop[],
	pl1b_nml_10[], pl1b_nml_11[], pl1b_nml_12[], pl1b_nml_12_loop[], pl1b_nml_13[], pl1b_nml_14[],
	pl1b_nml_15[], pl1b_nml_15_loop[], pl1b_nml_16[], pl1b_nml_16_loop[], pl1b_nml_17[], pl1b_nml_17_loop[],
	pl1b_nml_18[], pl1b_nml_51[], pl1b_nml_19[], pl1b_nml_19_loop[], pl1b_nml_32[], pl1b_nml_32_loop[],
	pl1b_nml_37[], pl1b_nml_34[], pl1b_nml_38[], pl1b_nml_33[], pl1b_nml_33_loop[], pl1b_nml_35[],
	pl1b_nml_21[], pl1b_nml_22[], pl1b_nml_23[], pl1b_nml_23_loop[], pl1b_nml_24[], pl1b_nml_25[],
	pl1b_nml_26[], pl1b_nml_26_loop[], pl1b_nml_30[], pl1b_nml_30_loop[], pl1b_dm_31[], pl1b_dm_31_loop[],
	pl1b_nml_39[], pl1b_nml_39_loop[], pl1b_nml_40[], pl1b_nml_36[], pl1b_nml_64[], pl1b_nml_65[],
	pl1b_nml_44[], pl1b_nml_45[], pl1b_nml_45_loop[], pl1b_nml_46[], pl1b_nml_46_loop[], pl1b_nml_42[],
	pl1b_nml_42_loop[], pl1b_nml_66[], pl1b_nml_67[], pl1b_nml_68[], pl1b_nml_69[], pl1b_nml_70[],
	pl1b_nml_71[], pl1b_nml_72[], pl1b_nml_73[], pl1b_nml_74[], pl1b_nml_75[], pl1b_nml_76[], pl1b_nml_77[],
	pl1b_nml_78[], pl1b_nml_79[], pl1b_nml_80[], pl1b_nml_81[], pl1b_nml_82[], pl1b_nml_83[], pl1b_nml_84[],
	pl1b_nml_85[], pl1b_nml_86[], pl1b_nml_87[], pl1b_nml_88[], pl1b_nml_89[], pl1b_nml_90[], pl1b_nml_91[],
	pl1b_dm_00[], pl1b_dm_01[], pl1b_dm_01_loop[], pl1b_dm_02[], pl1b_dm_02_loop[], pl1b_dm_03[],
	pl1b_dm_03_loop[], pl1b_dm_04[], pl1b_dm_04_loop[], pl1b_dm_05[], pl1b_dm_05_loop[], pl1b_dm_06[],
	pl1b_dm_06_loop[], pl1b_dm_07[], pl1b_dm_07_loop[], pl1b_dm_08[], pl1b_dm_08_loop[], pl1b_dm_09[],
	pl1b_dm_09_loop[], pl1b_dm_34[], pl1b_dm_19[], pl1b_dm_19_loop[], pl1b_dm_20[], pl1b_dm_21[], pl1b_dm_22[],
	pl1b_dm_27[], pl1b_dm_32[], pl1b_dm_32_loop[], pl1b_dm_33[], pl1b_dm_33_loop[], pl1b_nml_52[],
	pl1b_dm_44[], pl1b_dm_23[], pl1b_dm_23_loop[], pl1b_dm_46[], pl1b_dm_36[], pl1b_dm_37[], pl1b_dm_39[],
	pl1b_dm_41[], pl1b_dm_42[], pl1b_dm_24[], pl1b_dm_24_loop[], pl1b_dm_26[], pl1b_dm_25[], pl1b_dm_25_loop[],
	pl1b_dm_47[], pl1b_dm_47_loop[], pl1b_dm_48[], pl1b_dm_48_loop[], pl1b_atck_00[], pl1b_atck_01[],
	pl1b_atck_04[], pl1b_atck_05[], pl1b_atck_02[], pl1b_atck_03[], pl1b_atck_06[], pl1b_atck_07[],
	pl1b_atck_08[], pl1b_atck_09[], pl1b_atck_10[], pl1b_atck_11[], pl1b_atck_12[], pl1b_unused_00[],
	pl1b_atck_13[], pl1b_atck_14[], pl1b_atck_14_loop[], pl1b_atck_15[], pl1b_atck_15_loop[], pl1b_atck_20[],
	pl1b_atck_20_loop[], pl1b_atck_21[], pl1b_atck_21_loop[], pl1b_atck_22[], pl1b_own_00[], pl1b_own_01[],
	pl1b_own_55[], pl1b_own_56[], pl1b_own_57[], pl1b_own_02[], pl1b_own_03[], pl1b_own_04[], pl1b_own_05[],
	pl1b_own_06[], pl1b_own_06_loop[], pl1b_own_09[], pl1b_own_10[], pl1b_own_10_loop[], pl1b_own_13[],
	pl1b_own_14[], pl1b_own_14_loop[], pl1b_own_15[], pl1b_own_15_loop[], pl1b_own_16[], pl1b_own_16_loop[],
	pl1b_own_17[], pl1b_own_17_loop[], pl1b_own_50[], pl1b_own_50_loop[], pl1b_own_51[], pl1b_own_51_loop[],
	pl1b_own_52[], pl1b_own_52_loop[], pl1b_own_53[], pl1b_own_53_loop[], pl1b_own_20[], pl1b_own_20_loop[],
	pl1b_own_21[], pl1b_own_21_loop[], pl1b_nml_58[], pl1b_own_49[], pl1b_own_54[], pl1b_own_54_loop[],
	pl1b_nml_54[], pl1b_nml_55[], pl1b_nml_56[], pl1b_nml_57[], pl1b_own_25[], pl1b_own_25_loop[],
	pl1b_own_18[], pl1b_own_19[], pl1b_own_26[], pl1b_own_26_loop[], pl1b_own_27[], pl1b_own_28[],
	pl1b_own_28_loop[], pl1b_own_29[], pl1b_own_29_loop[], pl1b_own_30[], pl1b_own_30_loop[], pl1b_own_31[],
	pl1b_own_31_loop[], pl1b_own_32[], pl1b_own_32_loop[], pl1b_own_33[], pl1b_own_33_loop[], pl1b_own_34[],
	pl1b_own_34_loop[], pl1b_own_36[], pl1b_own_36_loop[], pl1b_own_47[], pl1b_own_38[], pl1b_own_40[],
	pl1b_own_40_loop[], pl1b_own_40_loop_loop[], pl1b_own_41[], pl1b_own_41_loop[], pl1b_own_44[],
	pl1b_own_44_loop[], pl1b_nml_27[], pl1b_shot_00[], pl1b_shot_01[], pl1b_shot_02[], pl1b_shot_03[],
	pl1b_shot_04[], pl1b_shot_05[], pl1b_shot_06[], pl1b_shot_07[], pl1b_unused_01[], pl1b_ef_00[],
	pl1b_nml_92[], pl1b_ef_02[], pl1b_ef_03[], pl1b_ef_04[], pl1b_ef_05[], pl1b_ef_06[], pl1b_ef_07[],
	pl1b_ef_08[], pl1b_ef_09[], pl1b_ef_10[], pl1b_ef_11[], pl1b_ef_12[], pl1b_ef_13[], pl1b_ef_14[],
	pl1b_ef_15[], pl1b_ef_16[], pl1b_ef_17[], pl1b_ef_18[], pl1b_ef_19[], pl1b_ef_20[], pl1b_ef_21[],
	pl1b_ef_22[], pl1b_ef_23[], pl1b_ef_24[], pl1b_ef_25[], pl1b_ef_26[], pl1b_ef_27[], pl1b_ef_28[],
	pl1b_ef_29[], pl1b_ef_30[], pl1b_ef_31[], pl1b_ef_32[], pl1b_ef_33[], pl1b_ef_34[], pl1b_ef_35[],
	pl1b_ef_36[], pl1b_ef_37[], pl1b_ef_38[], pl1b_ef_39[], pl1b_ef_40[], pl1b_ef_41[], pl1b_ef_42[],
	pl1b_ef_43[], pl1b_ef_44[], pl1b_ef_45[], pl1b_ef_46[], pl1b_ef_47[], pl1b_ef_48[], pl1b_ef_49[],
	pl1b_ef_50[], pl1b_ef_51[], pl1b_ef_52[], pl1b_ef_53[];
extern const Sint32 *const pl1b_unk_04[], *const pl1b_nml_tbl[], *const pl1b_own_tbl[], *const pl1b_atck_tbl[],
	*const pl1b_dm_tbl[], *const pl1b_shot_tbl[], *const pl1b_ef_tbl[];
extern const Sint32 *const *const pl1b_grp_tbl[];
extern const void *const pl1b_char_head[];

const void *const pl1b_char_head[] = {
	pl1b_grp_tbl, pl1b_unk_04, pl1b_shot_tbl, pl1b_ef_tbl,
};

const Sint32 *const pl1b_unk_04[] = {
	pl1b_nml_00, pl1b_own_20, pl1b_own_21, pl1b_nml_58, pl1b_own_49, pl1b_own_34,
	pl1b_own_38, pl1b_own_41, pl1b_own_26, 0,
};

const Sint32 *const *const pl1b_grp_tbl[] = {
	pl1b_nml_tbl, pl1b_dm_tbl, pl1b_own_tbl, pl1b_atck_tbl, pl1b_nml_tbl, pl1b_dm_tbl,
	pl1b_own_tbl, pl1b_atck_tbl, pl1b_nml_tbl, pl1b_dm_tbl, pl1b_own_tbl, pl1b_atck_tbl,
};

const Sint32 *const pl1b_nml_tbl[] = {
	pl1b_nml_00, pl1b_nml_01, pl1b_nml_02, pl1b_nml_03, pl1b_nml_04, pl1b_nml_05,
	pl1b_nml_06, pl1b_nml_07, pl1b_nml_08, pl1b_nml_09, pl1b_nml_10, pl1b_nml_11,
	pl1b_nml_12, pl1b_nml_13, pl1b_nml_14, pl1b_nml_15, pl1b_nml_16, pl1b_nml_17,
	pl1b_nml_18, pl1b_nml_19, pl1b_nml_18, pl1b_nml_21, pl1b_nml_22, pl1b_nml_23,
	pl1b_nml_24, pl1b_nml_25, pl1b_nml_26, pl1b_nml_27, pl1b_nml_27, pl1b_nml_27,
	pl1b_nml_30, pl1b_nml_27, pl1b_nml_32, pl1b_nml_33, pl1b_nml_34, pl1b_nml_35,
	pl1b_nml_36, pl1b_nml_37, pl1b_nml_38, pl1b_nml_39, pl1b_nml_40, pl1b_nml_02,
	pl1b_nml_42, pl1b_nml_42, pl1b_nml_44, pl1b_nml_45, pl1b_nml_46, pl1b_nml_44,
	pl1b_nml_45, pl1b_nml_46, pl1b_nml_27, pl1b_nml_51, pl1b_nml_52, pl1b_nml_52,
	pl1b_nml_54, pl1b_nml_55, pl1b_nml_56, pl1b_nml_57, pl1b_nml_58, pl1b_nml_58,
	pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_64, pl1b_nml_65,
	pl1b_nml_66, pl1b_nml_67, pl1b_nml_68, pl1b_nml_69, pl1b_nml_70, pl1b_nml_71,
	pl1b_nml_72, pl1b_nml_73, pl1b_nml_74, pl1b_nml_75, pl1b_nml_76, pl1b_nml_77,
	pl1b_nml_78, pl1b_nml_79, pl1b_nml_80, pl1b_nml_81, pl1b_nml_82, pl1b_nml_83,
	pl1b_nml_84, pl1b_nml_85, pl1b_nml_86, pl1b_nml_87, pl1b_nml_88, pl1b_nml_89,
	pl1b_nml_90, pl1b_nml_91, pl1b_nml_92, 0,
};

const Sint32 *const pl1b_own_tbl[] = {
	pl1b_own_00, pl1b_own_01, pl1b_own_02, pl1b_own_03, pl1b_own_04, pl1b_own_05,
	pl1b_own_06, pl1b_own_06, pl1b_own_06, pl1b_own_09, pl1b_own_10, pl1b_own_10,
	pl1b_own_10, pl1b_own_13, pl1b_own_14, pl1b_own_15, pl1b_own_16, pl1b_own_17,
	pl1b_own_18, pl1b_own_19, pl1b_own_20, pl1b_own_21, pl1b_nml_58, pl1b_nml_54,
	pl1b_nml_55, pl1b_own_25, pl1b_own_26, pl1b_own_27, pl1b_own_28, pl1b_own_29,
	pl1b_own_30, pl1b_own_31, pl1b_own_32, pl1b_own_33, pl1b_own_34, pl1b_own_34,
	pl1b_own_36, pl1b_own_36, pl1b_own_38, pl1b_own_38, pl1b_own_40, pl1b_own_41,
	pl1b_own_41, pl1b_own_41, pl1b_own_44, pl1b_own_44, pl1b_own_44, pl1b_own_47,
	pl1b_own_47, pl1b_own_49, pl1b_own_50, pl1b_own_51, pl1b_own_52, pl1b_own_53,
	pl1b_own_54, pl1b_own_55, pl1b_own_56, pl1b_own_57, 0,
};

const Sint32 *const pl1b_atck_tbl[] = {
	pl1b_atck_00, pl1b_atck_01, pl1b_atck_02, pl1b_atck_03, pl1b_atck_04, pl1b_atck_05,
	pl1b_atck_06, pl1b_atck_07, pl1b_atck_08, pl1b_atck_09, pl1b_atck_10, pl1b_atck_11,
	pl1b_atck_12, pl1b_atck_13, pl1b_atck_14, pl1b_atck_15, pl1b_atck_12, pl1b_atck_13,
	pl1b_atck_14, pl1b_atck_15, pl1b_atck_20, pl1b_atck_21, pl1b_atck_22, pl1b_nml_00,
	pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00, pl1b_nml_00,
	pl1b_nml_00, pl1b_nml_00, 0,
};

const Sint32 *const pl1b_dm_tbl[] = {
	pl1b_dm_00, pl1b_dm_01, pl1b_dm_02, pl1b_dm_03, pl1b_dm_04, pl1b_dm_05,
	pl1b_dm_06, pl1b_dm_07, pl1b_dm_08, pl1b_dm_09, pl1b_nml_21, pl1b_nml_22,
	pl1b_nml_23, pl1b_nml_24, pl1b_nml_25, pl1b_nml_26, pl1b_nml_27, pl1b_nml_27,
	pl1b_nml_27, pl1b_dm_19, pl1b_dm_20, pl1b_dm_21, pl1b_dm_22, pl1b_dm_23,
	pl1b_dm_24, pl1b_dm_25, pl1b_dm_26, pl1b_dm_27, pl1b_dm_19, pl1b_dm_21,
	pl1b_nml_30, pl1b_dm_31, pl1b_dm_32, pl1b_dm_33, pl1b_dm_34, pl1b_nml_00,
	pl1b_dm_36, pl1b_dm_37, pl1b_dm_37, pl1b_dm_39, pl1b_dm_39, pl1b_dm_41,
	pl1b_dm_42, pl1b_nml_52, pl1b_dm_44, pl1b_nml_00, pl1b_dm_46, pl1b_dm_47,
	pl1b_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1b_win0, pl1b_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl1b_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1b_nml_01[] = {
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    77,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1b_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,  15,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1b_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0, 107,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0, 161,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1b_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   110,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1b_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   109,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1b_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   114,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1b_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   116,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   117,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1b_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl1b_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1b_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    90,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    91,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    93,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    94,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1b_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1b_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    99,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   102,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   104,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   105,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_19_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1b_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   145,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,  16,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,  16,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_32_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_32_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1b_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   139,     -1,  14,    0,   3,     0,   0,     0,  26,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   140, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   142,     -1,  14,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   143, 0x1337,  14,    0,   3,     0,   0,     0,  26,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   144,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_37 ),
};

/* nml 34: pl1b_throw2 */
const Sint32 pl1b_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl1b_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1b_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   147,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,  96,    112,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_33_loop ),
};

/* nml 35: pl1b_throw2 */
const Sint32 pl1b_nml_35[] = {
	CG_FRAME(     1,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1b_nml_21[] = {
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     1, 147,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1b_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1b_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     1, 161,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1b_nml_24[] = {
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1b_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1b_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   131,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   130,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1b_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_30_loop ),
};

/* dm 31: pl_dm51 */
const Sint32 pl1b_dm_31[] = {
	CG_FRAME(     4,          0,    0,    1,   176,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   177,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   178,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   179,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   180,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   181,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   182,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   183,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   184,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   110,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1b_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1b_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 36: pl1b_appear0 */
const Sint32 pl1b_nml_36[] = {
	CG_FRAME(     2,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    0,   220, 0xf001,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: pl1b_appear0 */
const Sint32 pl1b_nml_64[] = {
	CG_FRAME(    40,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   279,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

/* nml 65: pl1b_appear0 */
const Sint32 pl1b_nml_65[] = {
	CG_FRAME(    40,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310, 0xf002,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

const Sint32 pl1b_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   231, 0x3012,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236, 0x302a,   1,    0,   3,     0,   1,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    28,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   241, 0x3013,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_45_loop[] = {
	CG_FRAME(    18,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_45_loop ),
};

const Sint32 pl1b_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   265, 0x3014,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_46_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_46_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1b_nml_42[] = {
	CG_FRAME(     7,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_42_loop ),
};

const Sint32 pl1b_nml_66[] = {
	CG_FRAME(     4,          0,    0,    0,   628,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   630,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   632,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   633,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_66 ),
};

const Sint32 pl1b_nml_67[] = {
	CG_FRAME(     4,          0,    0,    0,   634,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   635,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   639,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_67 ),
};

const Sint32 pl1b_nml_68[] = {
	CG_FRAME(     4,          0,    0,    0,   640,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   645,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_68 ),
};

const Sint32 pl1b_nml_69[] = {
	CG_FRAME(     4,          0,    0,    0,   646,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   647,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   648,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   649,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   651,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_69 ),
};

const Sint32 pl1b_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   652,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   654,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   655,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   656,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   657,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_70 ),
};

const Sint32 pl1b_nml_71[] = {
	CG_FRAME(     4,          0,    0,    0,   658,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_71 ),
};

const Sint32 pl1b_nml_72[] = {
	CG_FRAME(     4,          0,    0,    0,   792,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   799,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   794,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   795,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   796,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   797,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_72 ),
};

const Sint32 pl1b_nml_73[] = {
	CG_FRAME(     4,          0,    0,    0,   804,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   811,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   806,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   807,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   808,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   809,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_73 ),
};

const Sint32 pl1b_nml_74[] = {
	CG_FRAME(     4,          0,    0,    0,   816,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   823,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   818,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   819,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   820,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   821,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_74 ),
};

const Sint32 pl1b_nml_75[] = {
	CG_FRAME(     4,          0,    0,    0,   828,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   835,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   830,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   831,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   832,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   833,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_75 ),
};

const Sint32 pl1b_nml_76[] = {
	CG_FRAME(     4,          0,    0,    0,   840,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   847,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   842,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   843,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   844,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   845,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_76 ),
};

const Sint32 pl1b_nml_77[] = {
	CG_FRAME(     4,          0,    0,    0,   852,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   859,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   854,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   855,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   856,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   857,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_77 ),
};

const Sint32 pl1b_nml_78[] = {
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   673,     -1,   2,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_79[] = {
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   682,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   681,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   674,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_nml_80[] = {
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   686,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_80 ),
};

const Sint32 pl1b_nml_81[] = {
	CG_FRAME(     4,          0,    0,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   691,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   692,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   693,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   694,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   695,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_81 ),
};

const Sint32 pl1b_nml_82[] = {
	CG_FRAME(     4,          0,    0,    0,   696,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   701,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_82 ),
};

const Sint32 pl1b_nml_83[] = {
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   703,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   704,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   707,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_83 ),
};

const Sint32 pl1b_nml_84[] = {
	CG_FRAME(     4,          0,    0,    0,   708,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   709,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   710,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   712,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   713,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_84 ),
};

const Sint32 pl1b_nml_85[] = {
	CG_FRAME(     4,          0,    0,    0,   714,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   715,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   716,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   719,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_85 ),
};

const Sint32 pl1b_nml_86[] = {
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   722,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   723,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   725,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   726,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_86 ),
};

const Sint32 pl1b_nml_87[] = {
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   738,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_87 ),
};

const Sint32 pl1b_nml_88[] = {
	CG_FRAME(     4,          0,    0,    0,   744,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   745,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_88 ),
};

const Sint32 pl1b_nml_89[] = {
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   762,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_89 ),
};

const Sint32 pl1b_nml_90[] = {
	CG_FRAME(     4,          0,    0,    0,   768,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   769,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   770,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   772,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   773,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   774,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_90 ),
};

const Sint32 pl1b_nml_91[] = {
	CG_FRAME(     4,          0,    0,    0,   780,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   781,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   782,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   783,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   784,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   785,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   786,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_91 ),
};

const Sint32 pl1b_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   864,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   865,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   866,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   867,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   868,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   869,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   870,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   871,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   872,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   902,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   901,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   900,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   899,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   882,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   883,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   884,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   885,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   886,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   887,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   888,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   889,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   890,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   891,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   892,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   879,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   880,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   881,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   877,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   878,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   878,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_00 ),
};

const Sint32 pl1b_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   864,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   865,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   864,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_01_loop ),
};

const Sint32 pl1b_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   865,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   866,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   865,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   864,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1b_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   866,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   867,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   866,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   865,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1b_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   864,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_03_loop ),
};

const Sint32 pl1b_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   868,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   869,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   868,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_04_loop ),
};

const Sint32 pl1b_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   869,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   870,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   869,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   868,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1b_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   870,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   871,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   870,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   869,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1b_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   868,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1b_dm_06_loop ),
};

const Sint32 pl1b_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   873,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   874,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   873,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_07_loop ),
};

const Sint32 pl1b_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   874,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   875,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   874,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   873,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_08_loop ),
};

const Sint32 pl1b_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   875,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   876,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   875,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   874,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1b_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   873,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_09_loop ),
};

const Sint32 pl1b_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   870,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1b_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   883,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1b_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   884,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1b_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1b_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   887,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1b_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1b_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   888,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   889,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1b_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   890,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   891,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1b_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   892,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1b_dm_27 ),
};

const Sint32 pl1b_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   872,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   872,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_32_loop ),
};

const Sint32 pl1b_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   870,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   902,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   901,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   900,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   899,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   902,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   901,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   900,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   899,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   884,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1b_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   885,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1b_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl1b_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1b_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   132,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   190,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   191,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   192,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   194,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   879,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   880,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   881,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_23_loop ),
};

const Sint32 pl1b_dm_46[] = {
	CG_FRAME(     5,          0,    0,    0,   877,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   878,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   890,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   891,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   892,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1b_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   882,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1b_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   883,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1b_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   884,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1b_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   885,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1b_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   886,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1b_dm_42 ),
};

const Sint32 pl1b_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   883,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   884,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   885,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   886,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   893,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   894,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    93,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1b_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   895,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   896,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   897,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   898,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   897,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   896,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1b_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   120,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   123,     -1,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   124,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   125,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   110,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   110,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1b_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   903,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   904,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   898,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   897,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   896,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   895,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   905,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   906,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   887, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   888,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   889,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   890,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   891,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   892,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   120,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   123,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   124,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   125,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   110,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   110,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1b_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   903,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   904,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   898,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   897,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   896,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   895,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   905,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   906,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   887, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   888,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   889,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   890,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   891,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1b_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   892,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_dm_48_loop ),
};

const Sint32 pl1b_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   347, 0x1120,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   348,     -1,  30,    1,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   349,     -1,  30,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   350,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   350,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   371, 0x1120,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   372,     -1,  30,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   373,     -1,  30,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   374,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   374,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   360, 0x1123,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,  67,    3,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,  67,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   364,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   384, 0x1123,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  33,    4,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,  33,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   389,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   352,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353, 0x1221,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,  31,    5,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   357,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   377, 0x1221,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  31,    6,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  31,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   380,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   381,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   381,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1224,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  30,    7,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  30,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,  30,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  30,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   365,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_07[] = {
	CG_FRAME(     3,          0,    0,    1,   390,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392, 0x1224,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   394,     -1,  35,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   395,     -1,  35,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   396, 0x1340,   1,    0,   3,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   397,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl1b_sit_p00 */
const Sint32 pl1b_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   399, 0x1120,  36,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   400,     -1,  36,    9,   4,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   401,     -1,  36,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   402,     -1,  36,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    75,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl1b_sit_p00 */
const Sint32 pl1b_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  36,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,  36,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405, 0x1221,  37,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  38,   11,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  38,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   409,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   410,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl1b_sit_k00 */
const Sint32 pl1b_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   411, 0x1123,  39,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   412,     -1,  39,   10,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   413,     -1,  39,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   414,     -1,  39,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   415,     -1,  39,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl1b_sit_k00 */
const Sint32 pl1b_atck_11[] = {
	CG_FRAME(     1,          0,    0,    0,   416,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   417,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418, 0x1224,  40,    0,   0,     0,   0,     0, 160,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  41,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   420,     -1,  41,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   421,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   424,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   425,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1b_jatck_set; atck 16: pl1b_jatck_set */
const Sint32 pl1b_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   426, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,   3,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   428,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   426,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1b_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     3,          0,    0,    0,   431, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   432,     -1,   3,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   3,   36,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   435,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   436,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* atck 13: pl1b_jatck_set; atck 17: pl1b_jatck_set */
const Sint32 pl1b_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   442, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443,     -1,  42,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,  42,   36,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   445,     -1,  42,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  42,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,  42,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    96,     -1,  42,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* atck 14: pl1b_jatck_set; atck 18: pl1b_jatck_set */
const Sint32 pl1b_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   437, 0x1123,  43,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,  43,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   439,     -1,  43,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   440,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   441,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_14_loop ),
};

/* atck 15: pl1b_jatck_set; atck 19: pl1b_jatck_set */
const Sint32 pl1b_atck_15[] = {
	CG_FRAME(     6,          0,    0,    0,   448, 0x1224,  44,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  45,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   450,     -1,  45,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   451,     -1,  44,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   452,     -1,  44,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_15_loop ),
};

/* atck 20: pl1b_jatck_set */
const Sint32 pl1b_atck_20[] = {
	CG_FRAME(     5,          0,    0,    1,   606, 0x300a,  46,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   607, 0x1024,  46,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_20_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   608,     -1,  47,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  47,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,  47,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,  47,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_20_loop ),
};

/* atck 21: pl1b_jatck01 */
const Sint32 pl1b_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   612, 0x1340,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   613,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_atck_21_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   614,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_atck_21_loop ),
};

const Sint32 pl1b_atck_22[] = {
	CG_FRAME(     2,          0,    4,    0,   615,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   616, 0x1336,  48,    0,   0,     0,   0,     0,  16,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    1,   617,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    1,   618,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   619, 0x1337,  49,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   619, 0x1024,  49,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   620, 0x300a,  49,   51,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   621,     -1,  50,   38,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   622,     -1,  50,   38,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   623,     -1,  50,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   624,     -1,  50,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   625,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   627,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454, 0x3018,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455, 0x3028,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,  53,    0,   0,     0,   3,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   457,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   458,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    2,   459,     -1,  54,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  53,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_01[] = {
	CG_FRAME(     3,          0,    0,    0,   453,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454, 0x3018,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455, 0x3028,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  53,    0,   0,     0,   3,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   457,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   458,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   459,     -1,  54,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  53,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 55: pl1b_sp00 */
const Sint32 pl1b_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_56[] = {
	CG_FRAME(    10,          0,    0,    1,   454, 0x302a,  52,    0,   0,     0,   1,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   454,     -1,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_56 ),
};

const Sint32 pl1b_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   455, 0x3018,  52,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456, 0x3028,  53,    0,   0,     0,   3,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   457,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   458,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   459,     -1,  54,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   460,     -1,  54,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   462,     -1,  53,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   474,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475, 0x3018,  55,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476, 0x3028,  55,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   477,     -1,  56,    0,   0,     0,   3,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   478,     -1,  57,    0,   0,     0,   2,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   479,     -1,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    2,   480,     -1,  57,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,  57,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,  58,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   474,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475, 0x3018,  55,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476, 0x3028,  55,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  56,    0,   0,     0,   3,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   478,     -1,  57,    0,   0,     0,   2,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   479,     -1,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    2,   480,     -1,  57,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481,     -1,  57,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   482,     -1,  58,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_04[] = {
	CG_FRAME(     2,          0,    0,    0,   463,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465, 0x301c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466, 0x3029,  59,   25,   4,     0,   0,     0, 160,    208,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   467,     -1,  59,    0,   5,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  60,    0,   5,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  60,    0,   5,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   470,     -1,  60,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,  60,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,  60,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_05[] = {
	CG_FRAME(     2,          0,    0,    0,   463,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465, 0x301c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466, 0x3029,  59,   26,   4,     0,   0,     0, 160,    208,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   467,     -1,  59,    0,   5,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  60,    0,   5,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,  60,    0,   5,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     8,          0,    0,    0,   470,     -1,  60,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,  60,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,  60,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 6: pl1b_sp30 (6 + atck_level) */
const Sint32 pl1b_own_06[] = {
	CG_FRAME(     2,          0,    0,    0,   453, 0x300f,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   9,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   523,     -1,   9,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   455, 0x301e,  52,    0,   0,     0,   1,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   456,     -1,  53,    0,   0,     0,   3,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   457,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458, 0x302b,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_06_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   524,     -1,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458, 0x302b,  54,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_06_loop ),
};

/* own 9: pl1b_sp33 */
const Sint32 pl1b_own_09[] = {
	CG_FRAME(    15,          0,    0,    2,   458,     -1,  54,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  54,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  54,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  53,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  53,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   462,     -1,  53,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 10: pl1b_sp40 (10 + atck_level) */
const Sint32 pl1b_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   474, 0x300f,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   9,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   525,     -1,   9,    0,   0,     0,   1,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476, 0x301e,  55,    0,   0,     0,   1,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   477,     -1,  56,    0,   0,     0,   3,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   478,     -1,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479, 0x302b,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_10_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   526,     -1,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   479, 0x302b,  57,    0,   0,     0,   2,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_10_loop ),
};

/* own 13: pl1b_sp43 */
const Sint32 pl1b_own_13[] = {
	CG_FRAME(    15,          0,    0,    2,   479,     -1,  57,    0,   0,     0, 255,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  57,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  57,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,  58,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 14: pl1b_sp60 (14 + atck_level) */
const Sint32 pl1b_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   486, 0x1336,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   488, 0x1024,  62,   42,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  63,   43,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   491, 0x1024,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_14_loop ),
};

const Sint32 pl1b_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   486, 0x1336,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   488, 0x1024,  62,   44,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  63,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   491, 0x1024,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_15_loop ),
};

/* own 16: pl1b_sp61 (16 + atck_level) */
const Sint32 pl1b_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  62,   64,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  64,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   492,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   493,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494, 0x1340,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_16_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_16_loop ),
};

const Sint32 pl1b_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  62,   65,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  64,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   492,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   493,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494, 0x1340,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_17_loop ),
};

/* own 50: pl1b_sp60 (50 + atck_level) */
const Sint32 pl1b_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   486, 0x1336,  61,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   488, 0x1024,  62,   69,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  63,   70,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   491, 0x1024,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_50_loop ),
};

const Sint32 pl1b_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   486, 0x1336,  61,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_51_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   488, 0x1024,  62,   71,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  63,   72,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   491, 0x1024,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488, 0x1024,  62,   83,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  63,   84,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   491, 0x1024,  64,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_51_loop ),
};

/* own 52: pl1b_sp61 (52 + atck_level) */
const Sint32 pl1b_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  62,   73,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  64,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   492,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   493,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494, 0x1340,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_52_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_52_loop ),
};

const Sint32 pl1b_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   488,     -1,  62,   74,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  64,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -32,    0,   492,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   493,     -1,  65,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494, 0x1340,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_53_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_53_loop ),
};

/* own 20: pl1b_nage0 */
const Sint32 pl1b_own_20[] = {
	CG_FRAME(     8,          0,    0,    0,   568,     -1,   9,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366, 0x300c,   9,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   367, 0x1004,   9,    0,   3,     0,   0,     0, 162,    208,     3,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   368,     -1,   9,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   369,     -1,   9,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_20_loop ),
};

/* own 21: pl1b_nage0 */
const Sint32 pl1b_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   570,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   571,     -1,   9,    0,   0,     3,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   572,     -1,   9,    0,   0,     4,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   573,     -1,   9,    0,   0,     5,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   574, 0x300b,   9,    0,   0,     6,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   575,     -1,   9,    0,   0,     7,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    1,   576,     -1,   9,    0,   0,     8,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   577, 0x1004,   9,    0,   0,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   578,     -1,   9,    0,   0,     0,   0,     0,   0,    208,    38,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   579,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   580,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   581,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_21_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; own 22: pl1b_jnage0 */
const Sint32 pl1b_nml_58[] = {
	CG_FRAME(     3,          0,    0,    0,   588, 0x300a,   3,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   589,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   592,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   593,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594,     -1,   3,    0,   3,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    21,      0,    0,     0 ),
};

/* own 49: pl1b_jnage3 */
const Sint32 pl1b_own_49[] = {
	CG_FRAME(    16,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   597,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   599,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   601,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 54: pl1b_jnage6 */
const Sint32 pl1b_own_54[] = {
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_54_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_54_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl1b_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1b_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21 */
const Sint32 pl1b_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 57: pl_move21 */
const Sint32 pl1b_nml_57[] = {
	CG_FRAME(     2,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_25_loop ),
};

/* own 18: pl1b_sp50 */
const Sint32 pl1b_own_18[] = {
	CG_FRAME(     8,          0,    0,    0,   205, 0x3011,   1,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 19: pl1b_sp50 */
const Sint32 pl1b_own_19[] = {
	CG_FRAME(     6,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   334, 0x300e,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 26: pl1b_sp70 */
const Sint32 pl1b_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   527, 0x3020,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   527,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   528,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    1,    0,   529,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530, 0x133d,  28,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_26_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   531, 0x302b,  28,   35,   0,     0,   0,     0,   0,    112,     7,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   532,     -1,  28,   35,   0,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_NEXT( pl1b_own_26_loop ),
};

/* own 27: pl1b_sp73 */
const Sint32 pl1b_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   531,     -1,  29,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   532,     -1,  29,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_27 ),
};

/* own 28: pl1b_sp73, pl1b_sp74 */
const Sint32 pl1b_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   533,     -1,  66,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,  66,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  66,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  66,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   537,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_28_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   537,     -1,  66,    0,   3,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_28_loop ),
};

/* own 29: pl1b_sp75 */
const Sint32 pl1b_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   0,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   540,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_29_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   541,     -1,   0,    0,   3,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_29_loop ),
};

/* own 30: pl1b_sp75 */
const Sint32 pl1b_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  66,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   545,     -1,  66,    0,   3,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_30_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   545,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_30_loop ),
};

/* own 31: pl1b_sp76 */
const Sint32 pl1b_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_31_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_31_loop ),
};

/* own 32: pl1b_sp80 (32 + atck_level) */
const Sint32 pl1b_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497, 0x301b,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   498, 0x133d,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   499,     -1,   1,   46,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   501,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   502,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   503,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_32_loop ),
};

const Sint32 pl1b_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497, 0x301b,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    1,   498, 0x133d,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   499,     -1,   1,   47,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   501,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   502,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   503,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_33_loop ),
};

const Sint32 pl1b_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   507,     -1,   1,    0,   0,    47,   0,     0,   0,    112,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   1,    0,   0,    48,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509, 0x301d,   1,    0,   0,    49,   0,     0,   0,    112,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,   1,    0,   0,    50,   0,     0,   0,    112,    28,      0,    0,     0 ),
};

const Sint32 pl1b_own_34_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   511,     -1,   1,    0,   0,    51,   0,     0, 162,    112,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,   1,    0,   0,    52,   0,     0,   0,    112,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   511,     -1,   1,    0,   0,    51,   0,     0, 162,    112,    29,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   512,     -1,   1,    0,   0,    52,   0,     0,   0,    112,    30,      0,    0,     0 ),
	CG_NEXT( pl1b_own_34_loop ),
};

/* own 36: pl1b_sp92 (36 + atck_level) */
const Sint32 pl1b_own_36[] = {
	CG_FRAME(     1,          0,    0,    0,   513,     -1,   1,    0,   3,    53,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_36_loop ),
};

/* own 47: pl1b_sp91 (47 + atck_level) */
const Sint32 pl1b_own_47[] = {
	CG_FRAME(     6,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   566,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 38: pl1b_spa0 (38 + atck_level) */
const Sint32 pl1b_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50, FRAME_LOOP,    0,    1,   547,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_40_loop ),
};

const Sint32 pl1b_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   546,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   548,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_40_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   549,     -1,   1,    0,   0,     0,   0,     0, 160,    112,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552, 0x301f,   1,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    35,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    36,      0,    0,     0 ),
};

const Sint32 pl1b_own_40_loop_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    39,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    112,    40,      0,    0,     0 ),
	CG_NEXT( pl1b_own_40_loop_loop ),
};

/* own 41: pl1b_spa3 (41 + atck_level) */
const Sint32 pl1b_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   557,     -1,   9,    0,   3,     0,   0,     0,   0,    112,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,   9,    0,   3,     0,   0,     0,   0,    112,    42,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   559,     -1,   9,    0,   3,     0,   0,     0, 160,    112,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   560, 0x302d,   9,    0,   3,     0,   0,     0,   0,    112,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   9,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_41_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_41_loop ),
};

/* own 44: pl1b_spa2 (44 + atck_level) */
const Sint32 pl1b_own_44[] = {
	CG_FRAME(     6,          0,    0,    0,   513,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1b_own_44_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_own_44_loop ),
};

/* nml 31: pl_dm46; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1b_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_00 ),
};

const Sint32 *const pl1b_shot_tbl[] = {
	pl1b_shot_00, pl1b_shot_01, pl1b_shot_02, pl1b_shot_03, pl1b_shot_04, pl1b_shot_05,
	pl1b_shot_06, pl1b_shot_07, 0,
};

const Sint32 pl1b_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_01[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_02[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_04[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_05[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_06[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    7,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    8,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_shot_07[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1b_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 *const pl1b_ef_tbl[] = {
	pl1b_ef_00, pl1b_ef_00, pl1b_ef_02, pl1b_ef_03, pl1b_ef_04, pl1b_ef_05,
	pl1b_ef_06, pl1b_ef_07, pl1b_ef_08, pl1b_ef_09, pl1b_ef_10, pl1b_ef_11,
	pl1b_ef_12, pl1b_ef_13, pl1b_ef_14, pl1b_ef_15, pl1b_ef_16, pl1b_ef_17,
	pl1b_ef_18, pl1b_ef_19, pl1b_ef_20, pl1b_ef_21, pl1b_ef_22, pl1b_ef_23,
	pl1b_ef_24, pl1b_ef_25, pl1b_ef_26, pl1b_ef_27, pl1b_ef_28, pl1b_ef_29,
	pl1b_ef_30, pl1b_ef_31, pl1b_ef_32, pl1b_ef_33, pl1b_ef_34, pl1b_ef_35,
	pl1b_ef_36, pl1b_ef_37, pl1b_ef_38, pl1b_ef_39, pl1b_ef_40, pl1b_ef_41,
	pl1b_ef_42, pl1b_ef_43, pl1b_ef_44, pl1b_ef_45, pl1b_ef_46, pl1b_ef_47,
	pl1b_ef_48, pl1b_ef_49, pl1b_ef_50, pl1b_ef_51, pl1b_ef_52, pl1b_ef_53,
	0,
};

const Sint32 pl1b_ef_00[] = {
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   2,    0,   0,     0,   6,     1, 255,    255,     2,      0,    0,     0 ),
	0xffff0107,
	0x00008002,
	0xffff0108,
	0x00005f84,
};

const Sint32 pl1b_nml_92[] = {
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1b_nml_92 ),
};

const Sint32 pl1b_ef_02[] = {
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   1,    0,   0,     0,   5,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -1,   -1,     1, 0x0000,   7,    0, 255,   255,   1,     0,   0,      0,     8,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    0,   0,     0,  10,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(    11,          0,   -1,   -1,     1, 0x0000,  12,    0, 255,   255,   1,  -128,   0,      0,    13,      0,  255,   255 ),
	0x00005ffc,
};

const Sint32 pl1b_ef_03[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   582,     -1 ),
};

const Sint32 pl1b_ef_04[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   583,     -1 ),
};

const Sint32 pl1b_ef_05[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   584,     -1 ),
};

const Sint32 pl1b_ef_06[] = {
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   585,     -1 ),
};

const Sint32 pl1b_ef_07[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   586,     -1 ),
};

const Sint32 pl1b_ef_08[] = {
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   587,     -1 ),
};

const Sint32 pl1b_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl1b_ef_10[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    21,     -1 ),
	CG_NEXT( pl1b_ef_10 ),
};

const Sint32 pl1b_ef_11[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    31,     -1 ),
};

const Sint32 pl1b_ef_12[] = {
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
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    45,     -1 ),
};

const Sint32 pl1b_ef_13[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl1b_ef_14[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    51,     -1 ),
};

const Sint32 pl1b_ef_15[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl1b_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl1b_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl1b_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl1b_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl1b_ef_20[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    21,     -1 ),
};

const Sint32 pl1b_ef_21[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   628,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   629,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   630,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   631,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   632,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   633,     -1 ),
	CG_NEXT( pl1b_ef_21 ),
};

const Sint32 pl1b_ef_22[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   634,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   635,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   636,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   637,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   638,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   639,     -1 ),
	CG_NEXT( pl1b_ef_22 ),
};

const Sint32 pl1b_ef_23[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   640,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   641,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   642,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   643,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   644,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   645,     -1 ),
	CG_NEXT( pl1b_ef_23 ),
};

const Sint32 pl1b_ef_24[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   646,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   647,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   648,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   649,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   650,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   651,     -1 ),
	CG_NEXT( pl1b_ef_24 ),
};

const Sint32 pl1b_ef_25[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   652,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   653,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   654,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   655,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   656,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   657,     -1 ),
	CG_NEXT( pl1b_ef_25 ),
};

const Sint32 pl1b_ef_26[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   658,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   659,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   660,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   661,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   662,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   663,     -1 ),
	CG_NEXT( pl1b_ef_26 ),
};

const Sint32 pl1b_ef_27[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   792,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   799,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   794,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   795,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   796,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   797,     -1 ),
	CG_NEXT( pl1b_ef_27 ),
};

const Sint32 pl1b_ef_28[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   804,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   811,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   806,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   807,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   808,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   809,     -1 ),
	CG_NEXT( pl1b_ef_28 ),
};

const Sint32 pl1b_ef_29[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   816,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   823,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   818,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   819,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   820,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   821,     -1 ),
	CG_NEXT( pl1b_ef_29 ),
};

const Sint32 pl1b_ef_30[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   828,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   835,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   830,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   831,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   832,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   833,     -1 ),
	CG_NEXT( pl1b_ef_30 ),
};

const Sint32 pl1b_ef_31[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   840,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   847,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   842,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   843,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   844,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   845,     -1 ),
	CG_NEXT( pl1b_ef_31 ),
};

const Sint32 pl1b_ef_32[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   852,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   859,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   854,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   855,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   856,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   857,     -1 ),
	CG_NEXT( pl1b_ef_32 ),
};

const Sint32 pl1b_ef_33[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   666,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   667,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   668,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   671,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   672,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   673,     -1 ),
};

const Sint32 pl1b_ef_34[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   683,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   682,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   681,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   680,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   679,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   678,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   677,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   676,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   675,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   674,     -1 ),
};

const Sint32 pl1b_ef_35[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   684,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   685,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   686,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   687,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   688,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   689,     -1 ),
	CG_NEXT( pl1b_ef_35 ),
};

const Sint32 pl1b_ef_36[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   690,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   691,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   692,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   693,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   694,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   695,     -1 ),
	CG_NEXT( pl1b_ef_36 ),
};

const Sint32 pl1b_ef_37[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   696,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   697,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   698,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   699,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   700,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   701,     -1 ),
	CG_NEXT( pl1b_ef_37 ),
};

const Sint32 pl1b_ef_38[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   702,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   703,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   704,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   705,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   706,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   707,     -1 ),
	CG_NEXT( pl1b_ef_38 ),
};

const Sint32 pl1b_ef_39[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   708,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   709,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   710,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   711,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   712,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   713,     -1 ),
	CG_NEXT( pl1b_ef_39 ),
};

const Sint32 pl1b_ef_40[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   714,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   715,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   716,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   717,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   718,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   719,     -1 ),
	CG_NEXT( pl1b_ef_40 ),
};

const Sint32 pl1b_ef_41[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   720,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   721,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   722,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   723,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   724,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   725,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   726,     -1 ),
	CG_NEXT( pl1b_ef_41 ),
};

const Sint32 pl1b_ef_42[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   732,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   733,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   734,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   735,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   736,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   737,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   738,     -1 ),
	CG_NEXT( pl1b_ef_42 ),
};

const Sint32 pl1b_ef_43[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   744,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   745,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   746,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   747,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   748,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   749,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   750,     -1 ),
	CG_NEXT( pl1b_ef_43 ),
};

const Sint32 pl1b_ef_44[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   756,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   757,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   758,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   759,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   760,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   761,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   762,     -1 ),
	CG_NEXT( pl1b_ef_44 ),
};

const Sint32 pl1b_ef_45[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   768,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   769,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   770,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   771,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   772,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   773,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   774,     -1 ),
	CG_NEXT( pl1b_ef_45 ),
};

const Sint32 pl1b_ef_46[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   780,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   781,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   782,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   783,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   784,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   785,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   786,     -1 ),
	CG_NEXT( pl1b_ef_46 ),
};

const Sint32 pl1b_ef_47[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   516,     -1 ),
};

const Sint32 pl1b_ef_48[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   517,     -1 ),
};

const Sint32 pl1b_ef_49[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   518,     -1 ),
};

const Sint32 pl1b_ef_50[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   519,     -1 ),
};

const Sint32 pl1b_ef_51[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   520,     -1 ),
};

const Sint32 pl1b_ef_52[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   521,     -1 ),
};

const Sint32 pl1b_ef_53[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   522,     -1 ),
};
