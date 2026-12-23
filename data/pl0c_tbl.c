/* Cammy (fighter 12): the animations, PL0C_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl0c_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl0c_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl0c.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl0c_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl0c_shot_NN, pl0c_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl0c_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl0c_hit.c)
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

extern const Sint32 pl0c_nml_00[], pl0c_nml_01[], pl0c_nml_02[], pl0c_nml_03[], pl0c_nml_04[], pl0c_nml_05[],
	pl0c_nml_06[], pl0c_nml_06_loop[], pl0c_nml_07[], pl0c_nml_08[], pl0c_nml_09[], pl0c_nml_09_loop[],
	pl0c_nml_10[], pl0c_nml_11[], pl0c_nml_12[], pl0c_nml_12_loop[], pl0c_nml_13[], pl0c_nml_14[],
	pl0c_nml_15[], pl0c_nml_15_loop[], pl0c_nml_16[], pl0c_nml_16_loop[], pl0c_nml_17[], pl0c_nml_17_loop[],
	pl0c_nml_18[], pl0c_nml_51[], pl0c_nml_51_loop[], pl0c_nml_19[], pl0c_nml_19_loop[], pl0c_nml_20[],
	pl0c_nml_20_loop[], pl0c_nml_21[], pl0c_nml_22[], pl0c_nml_23[], pl0c_nml_23_loop[], pl0c_nml_24[],
	pl0c_nml_25[], pl0c_nml_26[], pl0c_nml_26_loop[], pl0c_nml_27[], pl0c_nml_28[], pl0c_nml_29[],
	pl0c_nml_29_loop[], pl0c_nml_52[], pl0c_dm_44[], pl0c_dm_45[], pl0c_nml_37[], pl0c_unused_00[],
	pl0c_nml_32[], pl0c_nml_34[], pl0c_nml_33[], pl0c_nml_35[], pl0c_nml_30[], pl0c_nml_30_loop[],
	pl0c_nml_36[], pl0c_nml_36_loop[], pl0c_nml_65[], pl0c_nml_65_loop[], pl0c_nml_85[], pl0c_nml_44[],
	pl0c_nml_45[], pl0c_nml_46[], pl0c_nml_47[], pl0c_nml_48[], pl0c_nml_42[], pl0c_nml_42_loop[],
	pl0c_nml_39[], pl0c_nml_39_loop[], pl0c_nml_64[], pl0c_nml_40[], pl0c_nml_61[], pl0c_nml_80[],
	pl0c_dm_00[], pl0c_dm_01[], pl0c_dm_01_loop[], pl0c_dm_02[], pl0c_dm_02_loop[], pl0c_dm_03[],
	pl0c_dm_03_loop[], pl0c_dm_04[], pl0c_dm_04_loop[], pl0c_dm_05[], pl0c_dm_05_loop[], pl0c_dm_06[],
	pl0c_dm_06_loop[], pl0c_dm_07[], pl0c_dm_07_loop[], pl0c_dm_08[], pl0c_dm_08_loop[], pl0c_dm_09[],
	pl0c_dm_09_loop[], pl0c_dm_34[], pl0c_dm_19[], pl0c_dm_20[], pl0c_dm_21[], pl0c_dm_22[], pl0c_nml_103[],
	pl0c_dm_46[], pl0c_dm_32[], pl0c_dm_33[], pl0c_dm_33_loop[], pl0c_dm_23[], pl0c_dm_23_loop[], pl0c_dm_36[],
	pl0c_dm_37[], pl0c_dm_39[], pl0c_dm_41[], pl0c_dm_42[], pl0c_dm_24[], pl0c_nml_102[], pl0c_nml_104[],
	pl0c_dm_47[], pl0c_dm_47_loop[], pl0c_dm_48[], pl0c_dm_48_loop[], pl0c_atck_00[], pl0c_atck_00_loop[],
	pl0c_atck_24[], pl0c_atck_24_loop[], pl0c_atck_02[], pl0c_atck_02_loop[], pl0c_atck_04[],
	pl0c_atck_04_loop[], pl0c_atck_30[], pl0c_atck_30_loop[], pl0c_atck_06[], pl0c_atck_06_loop[],
	pl0c_atck_01[], pl0c_atck_01_loop[], pl0c_atck_25[], pl0c_atck_25_loop[], pl0c_atck_03[],
	pl0c_atck_03_loop[], pl0c_atck_05[], pl0c_atck_05_loop[], pl0c_atck_31[], pl0c_atck_31_loop[],
	pl0c_atck_07[], pl0c_atck_07_loop[], pl0c_atck_08[], pl0c_atck_08_loop[], pl0c_atck_20[],
	pl0c_atck_20_loop[], pl0c_atck_09[], pl0c_atck_09_loop[], pl0c_atck_10[], pl0c_atck_10_loop[],
	pl0c_atck_21[], pl0c_atck_21_loop[], pl0c_atck_11[], pl0c_atck_11_loop[], pl0c_atck_12[],
	pl0c_atck_12_loop[], pl0c_atck_12_loop_loop[], pl0c_atck_41[], pl0c_atck_13[], pl0c_atck_17[],
	pl0c_atck_14[], pl0c_atck_18[], pl0c_atck_44[], pl0c_atck_50[], pl0c_atck_15[], pl0c_atck_19[],
	pl0c_atck_16[], pl0c_atck_47[], pl0c_own_00[], pl0c_own_40[], pl0c_own_40_loop[], pl0c_nml_78[],
	pl0c_nml_78_loop[], pl0c_nml_82[], pl0c_nml_82_loop[], pl0c_own_03[], pl0c_own_03_loop[], pl0c_unused_01[],
	pl0c_own_04[], pl0c_own_04_loop[], pl0c_own_06[], pl0c_unused_02[], pl0c_own_07[], pl0c_own_09[],
	pl0c_unused_03[], pl0c_own_10[], pl0c_own_12[], pl0c_own_13[], pl0c_own_13_loop[], pl0c_unused_04[],
	pl0c_own_14[], pl0c_own_14_loop[], pl0c_own_16[], pl0c_own_53[], pl0c_own_52[], pl0c_own_17[],
	pl0c_own_17_loop[], pl0c_unused_05[], pl0c_own_18[], pl0c_own_18_loop[], pl0c_own_49[], pl0c_own_49_loop[],
	pl0c_own_20[], pl0c_own_20_loop[], pl0c_unused_06[], pl0c_own_21[], pl0c_own_21_loop[], pl0c_own_23[],
	pl0c_own_23_loop[], pl0c_own_24[], pl0c_own_24_loop[], pl0c_own_25[], pl0c_own_25_loop[], pl0c_own_26[],
	pl0c_own_26_loop[], pl0c_own_27[], pl0c_own_27_loop[], pl0c_own_28[], pl0c_own_28_loop[], pl0c_own_41[],
	pl0c_own_41_loop[], pl0c_unused_07[], pl0c_own_42[], pl0c_own_42_loop[], pl0c_own_44[], pl0c_own_45[],
	pl0c_nml_54[], pl0c_nml_55[], pl0c_nml_56[], pl0c_own_46[], pl0c_unused_08[], pl0c_own_29[],
	pl0c_own_29_loop[], pl0c_own_30[], pl0c_own_30_loop[], pl0c_nml_58[], pl0c_nml_58_loop[], pl0c_own_32[],
	pl0c_own_47[], pl0c_own_02[], pl0c_own_02_loop[], pl0c_own_01[], pl0c_own_01_loop[], pl0c_own_33[],
	pl0c_own_33_loop[], pl0c_own_34[], pl0c_own_34_loop[], pl0c_own_35[], pl0c_own_35_loop[], pl0c_own_36[],
	pl0c_own_36_loop[], pl0c_own_37[], pl0c_own_37_loop[], pl0c_own_38[], pl0c_own_38_loop[], pl0c_own_39[],
	pl0c_own_39_loop[], pl0c_own_74[], pl0c_own_74_loop[], pl0c_unused_09[], pl0c_own_75[], pl0c_own_75_loop[],
	pl0c_own_54[], pl0c_own_54_loop[], pl0c_own_56[], pl0c_own_56_loop[], pl0c_own_58[], pl0c_own_58_loop[],
	pl0c_own_55[], pl0c_own_99[], pl0c_own_100[], pl0c_own_101[], pl0c_own_60[], pl0c_own_60_loop[],
	pl0c_own_61[], pl0c_own_61_loop[], pl0c_own_65[], pl0c_own_65_loop[], pl0c_own_69[], pl0c_own_69_loop[],
	pl0c_own_62[], pl0c_own_62_loop[], pl0c_own_66[], pl0c_own_66_loop[], pl0c_own_70[], pl0c_own_70_loop[],
	pl0c_own_63[], pl0c_own_72[], pl0c_own_72_loop[], pl0c_own_73[], pl0c_own_77[], pl0c_own_77_loop[],
	pl0c_own_78[], pl0c_own_91[], pl0c_own_81[], pl0c_own_79[], pl0c_own_80[], pl0c_own_82[], pl0c_own_83[],
	pl0c_own_84[], pl0c_own_85[], pl0c_own_86[], pl0c_own_87[], pl0c_own_88[], pl0c_own_89[], pl0c_own_90[],
	pl0c_own_48[], pl0c_own_48_loop[], pl0c_own_92[], pl0c_own_94[], pl0c_own_96[], pl0c_own_98[],
	pl0c_own_93[], pl0c_own_93_loop[], pl0c_own_95[], pl0c_own_97[], pl0c_nml_105[], pl0c_shot_00[],
	pl0c_ef_00[], pl0c_ef_01[], pl0c_unused_10[];
extern const Sint32 *const pl0c_unk_04[], *const pl0c_nml_tbl[], *const pl0c_atck_tbl[], *const pl0c_own_tbl[],
	*const pl0c_dm_tbl[], *const pl0c_shot_tbl[], *const pl0c_ef_tbl[];
extern const Sint32 *const *const pl0c_grp_tbl[];
extern const void *const pl0c_char_head[];

const void *const pl0c_char_head[] = {
	pl0c_grp_tbl, pl0c_unk_04, pl0c_shot_tbl, pl0c_ef_tbl,
};

const Sint32 *const pl0c_unk_04[] = {
	pl0c_own_24, pl0c_own_25, pl0c_own_29, pl0c_own_30, pl0c_nml_58, pl0c_own_32,
	pl0c_own_45, pl0c_own_46, pl0c_own_77, pl0c_own_78, pl0c_own_79, pl0c_own_80,
	pl0c_own_81, pl0c_own_82, pl0c_own_83, pl0c_own_84, pl0c_own_85, pl0c_own_86,
	pl0c_own_87, pl0c_own_88, pl0c_own_89, pl0c_own_90, 0,
};

const Sint32 *const *const pl0c_grp_tbl[] = {
	pl0c_nml_tbl, pl0c_dm_tbl, pl0c_own_tbl, pl0c_atck_tbl, pl0c_nml_tbl, pl0c_dm_tbl,
	pl0c_own_tbl, pl0c_atck_tbl, pl0c_nml_tbl, pl0c_dm_tbl, pl0c_own_tbl, pl0c_atck_tbl,
};

const Sint32 *const pl0c_nml_tbl[] = {
	pl0c_nml_00, pl0c_nml_01, pl0c_nml_02, pl0c_nml_03, pl0c_nml_04, pl0c_nml_05,
	pl0c_nml_06, pl0c_nml_07, pl0c_nml_08, pl0c_nml_09, pl0c_nml_10, pl0c_nml_11,
	pl0c_nml_12, pl0c_nml_13, pl0c_nml_14, pl0c_nml_15, pl0c_nml_16, pl0c_nml_17,
	pl0c_nml_18, pl0c_nml_19, pl0c_nml_20, pl0c_nml_21, pl0c_nml_22, pl0c_nml_23,
	pl0c_nml_24, pl0c_nml_25, pl0c_nml_26, pl0c_nml_27, pl0c_nml_28, pl0c_nml_29,
	pl0c_nml_30, pl0c_nml_30, pl0c_nml_32, pl0c_nml_33, pl0c_nml_34, pl0c_nml_35,
	pl0c_nml_36, pl0c_nml_37, pl0c_nml_34, pl0c_nml_39, pl0c_nml_40, pl0c_nml_02,
	pl0c_nml_42, pl0c_nml_42, pl0c_nml_44, pl0c_nml_45, pl0c_nml_46, pl0c_nml_47,
	pl0c_nml_48, pl0c_nml_44, pl0c_nml_00, pl0c_nml_51, pl0c_nml_52, pl0c_nml_52,
	pl0c_nml_54, pl0c_nml_55, pl0c_nml_56, pl0c_nml_56, pl0c_nml_58, pl0c_nml_58,
	pl0c_nml_00, pl0c_nml_61, pl0c_nml_00, pl0c_nml_00, pl0c_nml_64, pl0c_nml_65,
	pl0c_nml_32, pl0c_nml_30, pl0c_nml_51, pl0c_nml_36, pl0c_nml_44, pl0c_nml_45,
	pl0c_nml_46, pl0c_nml_47, pl0c_nml_48, pl0c_nml_42, pl0c_nml_42, pl0c_nml_00,
	pl0c_nml_78, pl0c_nml_00, pl0c_nml_80, pl0c_nml_80, pl0c_nml_82, pl0c_nml_00,
	pl0c_nml_00, pl0c_nml_85, pl0c_nml_80, pl0c_nml_80, pl0c_nml_80, pl0c_nml_80,
	pl0c_nml_80, pl0c_nml_80, pl0c_nml_80, pl0c_nml_80, pl0c_nml_80, pl0c_nml_80,
	pl0c_nml_80, pl0c_nml_80, pl0c_nml_80, pl0c_nml_00, pl0c_nml_02, pl0c_nml_10,
	pl0c_nml_102, pl0c_nml_103, pl0c_nml_104, pl0c_nml_105, 0,
};

const Sint32 *const pl0c_atck_tbl[] = {
	pl0c_atck_00, pl0c_atck_01, pl0c_atck_02, pl0c_atck_03, pl0c_atck_04, pl0c_atck_05,
	pl0c_atck_06, pl0c_atck_07, pl0c_atck_08, pl0c_atck_09, pl0c_atck_10, pl0c_atck_11,
	pl0c_atck_12, pl0c_atck_13, pl0c_atck_14, pl0c_atck_15, pl0c_atck_16, pl0c_atck_17,
	pl0c_atck_18, pl0c_atck_19, pl0c_atck_20, pl0c_atck_21, pl0c_atck_00, pl0c_atck_01,
	pl0c_atck_24, pl0c_atck_25, pl0c_atck_02, pl0c_atck_03, pl0c_atck_04, pl0c_atck_05,
	pl0c_atck_30, pl0c_atck_31, pl0c_atck_06, pl0c_atck_07, pl0c_atck_08, pl0c_atck_20,
	pl0c_atck_09, pl0c_atck_10, pl0c_atck_21, pl0c_atck_11, pl0c_atck_12, pl0c_atck_41,
	pl0c_atck_13, pl0c_atck_14, pl0c_atck_44, pl0c_atck_15, pl0c_atck_16, pl0c_atck_47,
	pl0c_atck_17, pl0c_atck_18, pl0c_atck_50, pl0c_atck_19, 0,
};

const Sint32 *const pl0c_own_tbl[] = {
	pl0c_own_00, pl0c_own_01, pl0c_own_02, pl0c_own_03, pl0c_own_04, pl0c_own_04,
	pl0c_own_06, pl0c_own_07, pl0c_own_07, pl0c_own_09, pl0c_own_10, pl0c_own_10,
	pl0c_own_12, pl0c_own_13, pl0c_own_14, pl0c_own_14, pl0c_own_16, pl0c_own_17,
	pl0c_own_18, pl0c_own_18, pl0c_own_20, pl0c_own_21, pl0c_own_21, pl0c_own_23,
	pl0c_own_24, pl0c_own_25, pl0c_own_26, pl0c_own_27, pl0c_own_28, pl0c_own_29,
	pl0c_own_30, pl0c_nml_58, pl0c_own_32, pl0c_own_33, pl0c_own_34, pl0c_own_35,
	pl0c_own_36, pl0c_own_37, pl0c_own_38, pl0c_own_39, pl0c_own_40, pl0c_own_41,
	pl0c_own_42, pl0c_own_42, pl0c_own_44, pl0c_own_45, pl0c_own_46, pl0c_own_47,
	pl0c_own_48, pl0c_own_49, pl0c_own_49, pl0c_own_49, pl0c_own_52, pl0c_own_53,
	pl0c_own_54, pl0c_own_55, pl0c_own_56, pl0c_own_55, pl0c_own_58, pl0c_own_55,
	pl0c_own_60, pl0c_own_61, pl0c_own_62, pl0c_own_63, pl0c_own_60, pl0c_own_65,
	pl0c_own_66, pl0c_own_63, pl0c_own_60, pl0c_own_69, pl0c_own_70, pl0c_own_63,
	pl0c_own_72, pl0c_own_73, pl0c_own_74, pl0c_own_75, pl0c_own_75, pl0c_own_77,
	pl0c_own_78, pl0c_own_79, pl0c_own_80, pl0c_own_81, pl0c_own_82, pl0c_own_83,
	pl0c_own_84, pl0c_own_85, pl0c_own_86, pl0c_own_87, pl0c_own_88, pl0c_own_89,
	pl0c_own_90, pl0c_own_91, pl0c_own_92, pl0c_own_93, pl0c_own_94, pl0c_own_95,
	pl0c_own_96, pl0c_own_97, pl0c_own_98, pl0c_own_99, pl0c_own_100, pl0c_own_101,
	0,
};

const Sint32 *const pl0c_dm_tbl[] = {
	pl0c_dm_00, pl0c_dm_01, pl0c_dm_02, pl0c_dm_03, pl0c_dm_04, pl0c_dm_05,
	pl0c_dm_06, pl0c_dm_07, pl0c_dm_08, pl0c_dm_09, pl0c_nml_21, pl0c_nml_22,
	pl0c_nml_23, pl0c_nml_24, pl0c_nml_25, pl0c_nml_26, pl0c_nml_27, pl0c_nml_28,
	pl0c_nml_29, pl0c_dm_19, pl0c_dm_20, pl0c_dm_21, pl0c_dm_22, pl0c_dm_23,
	pl0c_dm_24, pl0c_nml_104, pl0c_nml_102, pl0c_nml_103, pl0c_dm_19, pl0c_dm_21,
	pl0c_nml_30, pl0c_nml_30, pl0c_dm_32, pl0c_dm_33, pl0c_dm_34, pl0c_nml_00,
	pl0c_dm_36, pl0c_dm_37, pl0c_dm_37, pl0c_dm_39, pl0c_dm_39, pl0c_dm_41,
	pl0c_dm_42, pl0c_nml_52, pl0c_dm_44, pl0c_dm_45, pl0c_dm_46, pl0c_dm_47,
	pl0c_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl0c_win0, pl0c_appear1, pl0c_appear13, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl0c_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     1,     -1,   1,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     2,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     3,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     4,     -1,   1,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     5,     -1,   1,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     6,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0c_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0, 160,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0c_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,    11,     -1,  19,    0,   3,     0,   0,     0,   1,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    12,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    14,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    15,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,  19,    0,   3,     0,   0,     0,   1,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    19,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    21,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    22,     -1,  19,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl0c_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,    23,     -1,  20,    0,   3,     0,   0,     0,  64,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    26,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    27,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    28,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,  20,    0,   3,     0,   0,     0,  64,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    31,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    32,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    33,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    34,     -1,  20,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0c_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    10,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0c_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,     9,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0c_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    66,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0c_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    68,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    69,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    10,     -1,   2,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0c_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl0c_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl0c_nml_18[] = {
	CG_FRAME(    14,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl0c_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    39,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_51_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_51_loop ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0c_nml_19[] = {
	CG_FRAME(    18,          0,    0,    0,    48,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0c_nml_20[] = {
	CG_FRAME(    18,          0,    0,    0,    43,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    49,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    49,     -1,   3,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0c_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1,   0,     72,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0c_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     1,   0,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0c_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     1,   0,     72,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1,   0,     72,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     1, 160,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0c_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2,   0,     72,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0c_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     2, 160,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0c_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     2,   0,     72,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2,   0,     72,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     2, 160,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_26_loop ),
};

const Sint32 pl0c_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   3,    0,   3,     0,   0,     3,   0,     72,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   195,     -1,   3,    0,   3,     0,   0,     3,   0,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0c_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   195,     -1,   3,    0,   3,     0,   0,     3,   0,     72,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   3,    0,   3,     0,   0,     3,   0,     72,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   194,     -1,   3,    0,   3,     0,   0,     3,   0,     72,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_29_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl0c_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 152,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl0c_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   146,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   196,     -1,   3,    0,   5,     0,   0,     0,   0,     72,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   197,     -1,   3,    0,   3,     0,   0,     0,   0,     72,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   198,     -1,   3,    0,   3,     0,   0,     0,   0,     72,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl0c_nml_37[] = {
	CG_FRAME(     7,          0,    0,    1,    91,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    93, 0x1336,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    94,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    96, 0x1337,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_37 ),
};

const Sint32 pl0c_unused_00[] = {	/* nothing reaches it */
	0x01000002,
	0xffff0054,
	0x00030001,
	0x70000000,
	0x00000000,
};

/* nml 32: read19, pl_fdash_set; nml 66: pl0c_catch_x_step */
const Sint32 pl0c_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl0c_catch_x1, pl0c_catch1; nml 38: pl0c_roll1, pl_dash_ism1 */
const Sint32 pl0c_nml_34[] = {
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0c_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   32,    1,    99,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   100,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl0c_catch_x1, pl0c_catch1 */
const Sint32 pl0c_nml_35[] = {
	CG_FRAME(     2,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,     0,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl0c_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,     0,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   122,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   123,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   124,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   5,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   127,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    58,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    58,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_30_loop ),
};

/* nml 36: pl0c_appear0 */
const Sint32 pl0c_nml_36[] = {
	CG_FRAME(    22,          0,    0,    0,   156,     -1,   0,    0,   3,     0,   0,     0, 154,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   159,     -1,   0,    0,   3,     0,   0,     0, 154,     96,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   160,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   161, 0x1055,   0,    0,   3,     0,   0,     0, 147,     96,     0,      0,    0,     0 ),
	CG_FRAME(    28,          0,    2,    0,   162,     -1,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   163,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_36_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   163,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_36_loop ),
};

/* nml 65: pl0c_appear10 */
const Sint32 pl0c_nml_65[] = {
	CG_FRAME(     1,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148, 0x1020,  93,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  93,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    0,   150,     -1,  93,    0,   3,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   151, 0x301c,  93,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_65_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,  93,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_65_loop ),
};

const Sint32 pl0c_nml_85[] = {
	CG_FRAME(    85,          0,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   175,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_44[] = {
	CG_FRAME(     9,          0,    0,    0,   167, 0x3013,   0,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   168,     -1,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   169,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   170,     -1,   0,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   171,     -1,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_45[] = {
	CG_FRAME(     4,          0,    0,    1,   172,     -1,   0,    0,   3,     0,   0,     0, 145,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   176, 0x1336,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   176, 0x3012,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   176,     -1,   0,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_46[] = {
	CG_FRAME(     4,          0,    0,    1,   177,     -1,   0,    0,   3,     0,   0,     0, 145,     96,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   181, 0x1336,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0, 145,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   185,     -1,   0,    0,   3,     0,   0,     0, 147,     96,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187, 0x1020,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0, 147,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   189,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_48[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0, 145,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   0,    0,   3,     0,   0,     0, 149,     96,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   191,     -1,   0,    0,   3,     0,   0,     0, 144,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   0,    0,   3,     0,   0,     0, 148,     96,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   193, 0x3013,   0,    0,   3,     0,   0,     0, 144,     96,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0c_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   182,     -1,   0,    0,   3,     0,   0,     0, 146,     96,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   152,     -1,   0,    0,   3,     0,   0,     0, 155,     96,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   153,     -1,   0,    0,   3,     0,   0,     0, 147,     96,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   154,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,   0,    0,   3,     0,   0,     0,   0,     96,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   155,     -1,   0,    0,   3,     0,   0,     0, 160,     96,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_42_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0c_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_39_loop ),
};

const Sint32 pl0c_nml_64[] = {
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0c_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

const Sint32 pl0c_nml_61[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_80[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_80 ),
};

const Sint32 pl0c_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   427,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   428,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   429,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   430,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   431,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   432,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   433,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   434,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   460,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   445,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   446,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   447,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   448,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   449,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   451,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   452,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   441,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   442,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   443,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   439,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   440,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   440,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_00 ),
};

const Sint32 pl0c_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_01_loop ),
};

const Sint32 pl0c_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl0c_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   428,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0c_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   426,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_03_loop ),
};

const Sint32 pl0c_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_04_loop ),
};

const Sint32 pl0c_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   432,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0c_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   433,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0c_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   430,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0c_dm_06_loop ),
};

const Sint32 pl0c_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_07_loop ),
};

const Sint32 pl0c_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   436,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,  32,    0,   3,     0,   0,     0,   0,     48,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_08_loop ),
};

const Sint32 pl0c_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   437,     -1,  32,    0,   3,     0,   0,     0,   0,     48,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   438,     -1,  33,    0,   3,     0,   0,     0,   0,     48,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   437,     -1,  32,    0,   3,     0,   0,     0,   0,     48,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      9,    0,     0 ),
};

const Sint32 pl0c_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   435,     -1,  31,    0,   3,     0,   0,     0,   0,     48,     0,      8,    0,     0 ),
	CG_NEXT( pl0c_dm_09_loop ),
};

const Sint32 pl0c_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   432,     -1,  30,    0,   3,     0,   0,     0,   0,     48,     0,      6,    0,     0 ),
};

const Sint32 pl0c_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0c_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   450,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   451,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0c_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0c_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   8,    0,   3,     0,   0,    -1,   0,     48,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0c_nml_103[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   454,     -1,   8,    0,   3,     0,   0,    -1, 160,     48,     0,     12,    0,     0 ),
	CG_NEXT( pl0c_nml_103 ),
};

const Sint32 pl0c_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   439,     -1,   8,    0,   3,     0,   0,    -1, 160,     48,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   440,     -1,   8,    0,   3,     0,   0,    -1,   0,     48,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_103 ),
};

const Sint32 pl0c_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   434,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0c_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl0c_dm_33_loop ),
};

const Sint32 pl0c_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   441,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   443,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_23_loop ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl0c_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     13,    0,     0 ),
};

const Sint32 pl0c_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     14,    0,     0 ),
};

const Sint32 pl0c_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   447,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     15,    0,     0 ),
};

const Sint32 pl0c_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     16,    0,     0 ),
};

const Sint32 pl0c_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   449,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,     17,    0,     0 ),
	CG_NEXT( pl0c_dm_42 ),
};

const Sint32 pl0c_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   7,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    45,     -1,   7,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   7,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   7,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    49,     -1,   7,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0c_nml_102[] = {
	CG_FRAME(    16,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0, 146,     48,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0, 156,     48,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0, 156,     48,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   456,     -1,   1,    0,   3,     0,   0,     0, 146,     48,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_102 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0c_nml_104[] = {
	CG_FRAME(     3,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    71,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    72,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    73,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    77,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    78,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0c_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   465, 0x1340,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469, 0x1332,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   470,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    71,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    72,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    73,     -1,   6,    0,   3,     0,   0,     0, 160,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    76,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    77,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    78,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   6,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0c_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   465, 0x1340,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   468,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469, 0x1332,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0c_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   470,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_dm_48_loop ),
};

const Sint32 pl0c_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   202, 0x1120,  37,    0,   0,     0,   0,     0, 146,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   203,     -1,  37,    1,   0,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   201,     -1,  37,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   201,     -1,  37,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_00_loop ),
};

const Sint32 pl0c_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   278, 0x1120,  39,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  40,    2,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  41,    3,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,  41,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   281,     -1,  40,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_24_loop ),
};

const Sint32 pl0c_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   211,     -1,  42,    0,   0,     0,   0,     0, 146,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   212, 0x1221,  43,    0,   0,     0,   0,     0, 121,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,  44,    4,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,  44,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,  43,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,  43,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_02_loop ),
};

const Sint32 pl0c_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   218, 0x1123,  45,    0,   0,     0,   0,     0, 146,    144,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   219,     -1,  45,    5,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   218,     -1,  45,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   218,     -1,  45,    0,   3,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_04_loop ),
};

const Sint32 pl0c_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   235,     -1,  46,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x1123,  46,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  47,    6,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,  47,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   235,     -1,  46,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_30_loop ),
};

const Sint32 pl0c_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,  48,    0,   0,     0,   0,     0, 145,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   222, 0x1224,  48,    0,   0,     0,   0,     0, 154,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   223,     -1,  49,    7,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,  50,    8,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   223,     -1,  49,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   222,     -1,  48,    0,   3,     0,   0,     0, 145,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  51,    0,   3,     0,   0,     0, 154,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_06_loop ),
};

const Sint32 pl0c_atck_01[] = {
	CG_FRAME(     1,          0,    0,    0,   226,     -1,  52,    0,   0,     0,   0,     0, 146,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   227, 0x1120,  53,    0,   0,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   228,     -1,  53,   23,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   227,     -1,  53,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   226,     -1,  55,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   226,     -1,  55,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_01_loop ),
};

const Sint32 pl0c_atck_25[] = {
	CG_FRAME(     2,          0,    0,    0,   234,     -1,  56,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,  57,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287, 0x1120,  58,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,  58,   24,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,  58,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   286,     -1,  57,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,  56,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_25_loop ),
};

const Sint32 pl0c_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   229,     -1,  59,    0,   0,     0,   0,     0, 145,    144,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   230, 0x1221,  60,    0,   0,     0,   0,     0, 123,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  61,   25,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,  62,   26,   4,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,  62,   26,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,  61,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_03_loop ),
};

const Sint32 pl0c_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  46,    0,   0,     0,   0,     0, 146,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x1123,  46,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   237,     -1,  64,   27,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   235,     -1,  46,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   235,     -1,  46,    0,   3,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_05_loop ),
};

const Sint32 pl0c_atck_31[] = {
	CG_FRAME(     4,          0,    0,    0,   297,     -1,  65,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  66,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299, 0x1123,  67,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,  67,   28,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,  67,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  66,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   297,     -1,  65,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_31_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_31_loop ),
};

const Sint32 pl0c_atck_07[] = {
	CG_FRAME(     1,          0,    0,    0,     8,     -1,  68,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,  69,    0,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239, 0x1224,  70,    0,   0,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240,     -1,  71,   29,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   241,     -1,  72,   30,   0,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   242,     -1,  73,    0,   3,     0,   0,     0, 155,    144,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0, 160,    144,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    144,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_07_loop ),
};

const Sint32 pl0c_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   243, 0x1120,  74,    0,   0,     0,   0,     0, 160,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   244,     -1,  74,    9,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   245,     -1,  74,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   245,     -1,  74,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_08_loop ),
};

const Sint32 pl0c_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   2,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289, 0x1120,   2,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  75,   10,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   289,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   289,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_20_loop ),
};

const Sint32 pl0c_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   2,    0,   0,     0,   0,     0, 160,    168,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   2,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,  76,    0,   0,     0,   0,     0, 126,    168,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   249, 0x1221,  77,   84,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  76,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,  76,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   252,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_09_loop ),
};

const Sint32 pl0c_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   253, 0x1123,   2,    0,   0,     0,   0,     0, 160,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   254,     -1,  78,   12,   0,     0,   0,     0, 126,    168,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   253,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   253,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_10_loop ),
};

const Sint32 pl0c_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291, 0x1123,  79,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   292,     -1,  80,   13,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   293,     -1,  80,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    10,     -1,  79,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_21_loop ),
};

const Sint32 pl0c_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   0,     0,   0,     0, 160,    168,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  81,    0,   0,     0,   0,     0, 156,    168,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256, 0x1224,  81,    0,   0,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,  82,   14,   0,     0,   0,     0, 211,    168,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   258,     -1,  83,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   259,     -1,  84,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,  81,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   255,     -1,   2,    0,   3,     0,   0,     0,   0,    168,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_11_loop ),
};

/* atck 12: pl0c_jatck_set */
const Sint32 pl0c_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   260, 0x1120,  85,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   261,     -1,  85,   15,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_12_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,  21,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    39,     -1,  21,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,  21,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,  21,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
};

const Sint32 pl0c_atck_12_loop_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,  21,    0,   0,     0,   0,     0,   0,    120,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop_loop ),
};

const Sint32 pl0c_atck_41[] = {
	CG_FRAME(     3,          0,    0,    0,   294,     -1,  86,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1120,  86,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   296,     -1,  85,   16,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 13: pl0c_jatck_set */
const Sint32 pl0c_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   262,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x1221,  87,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   264,     -1,  88,   17,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 17: pl0c_jatck_set */
const Sint32 pl0c_atck_17[] = {
	CG_FRAME(     3,          0,    0,    0,   262,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x1221,  87,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,  88,   80,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 14: pl0c_jatck_set */
const Sint32 pl0c_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   265, 0x1123,  89,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   266,     -1,  90,   18,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 18: pl0c_jatck_set */
const Sint32 pl0c_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   265, 0x1123,  89,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   266,     -1,  90,   81,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

const Sint32 pl0c_atck_44[] = {
	CG_FRAME(     3,          0,    0,    0,   302,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303, 0x1123,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   304,     -1,  91,   19,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  91,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

const Sint32 pl0c_atck_50[] = {
	CG_FRAME(     3,          0,    0,    0,   302,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303, 0x1123,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   304,     -1,  91,   82,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  91,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 15: pl0c_jatck_set */
const Sint32 pl0c_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267, 0x1224,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,  92,   20,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 19: pl0c_jatck_set */
const Sint32 pl0c_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267, 0x1224,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,  92,   83,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  92,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* atck 16: pl0c_jatck_set */
const Sint32 pl0c_atck_16[] = {
	CG_FRAME(     3,          0,    0,    0,   301,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260, 0x1120,  85,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   261,     -1,  85,   21,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

const Sint32 pl0c_atck_47[] = {
	CG_FRAME(     1,          0,    0,    0,   301,     -1,  21,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   294,     -1,  86,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1120,  86,    0,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   296,     -1,  85,   22,   0,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    192,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_atck_12_loop ),
};

/* own 0: pl0c_sp40 */
const Sint32 pl0c_own_00[] = {
	CG_FRAME(    20,          0,    0,    0,   147,     -1,  93,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148, 0x1020,  93,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,  93,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    0,   150,     -1,  93,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   151,     -1,  93,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   151,     -1,  93,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_00 ),
};

const Sint32 pl0c_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,    79,     -1,   0,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_40_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_40_loop ),
};

const Sint32 pl0c_nml_78[] = {
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_78_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   199,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_78_loop ),
};

const Sint32 pl0c_nml_82[] = {
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   3,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_82_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   200,     -1,   3,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_82_loop ),
};

/* own 3: pl0c_sp00 */
const Sint32 pl0c_own_03[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x3018,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308, 0x1024,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  97,   31,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   32,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   32,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_03_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   33,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   33,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_03_loop ),
};

const Sint32 pl0c_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x3018,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308, 0x1024,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  94,   34,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   35,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   35,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   36,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   36,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	0x000032a0,
};

/* own 5: pl0c_sp00 */
const Sint32 pl0c_own_04[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306,     -1,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x3018,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308, 0x1024,   9,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,   9,   37,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   38,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   38,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_04_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   39,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   39,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_04_loop ),
};

/* own 6: pl0c_sp03 (6 + atck_level), pl0c_sp67 (6 + atck_level) */
const Sint32 pl0c_own_06[] = {
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_07[] = {
	CG_FRAME(     6,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 9: spike_bound_set, pl0c_str02 (9 + atck_level) */
const Sint32 pl0c_own_09[] = {
	CG_FRAME(    10,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(    10,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_10[] = {
	CG_FRAME(    10,          0,    0,    0,   313,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   314,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   315,     -1,  21,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 12: pl0c_sp04 */
const Sint32 pl0c_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     9,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 13: pl0c_sp20 (13 + atck_level) */
const Sint32 pl0c_own_13[] = {
	CG_FRAME(     3,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   354, 0x3019,  98,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   355,     -1,  99,   40,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   355, 0x1024,  99,   40,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   356,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   358,     -1, 100,   41,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_13_loop ),
};

const Sint32 pl0c_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     3,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   354, 0x3019,  98,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   355,     -1,  99,   42,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   355, 0x1024,  99,   42,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   358,     -1, 101,   43,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	0x00003630,
};

const Sint32 pl0c_own_14[] = {
	CG_FRAME(     3,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   354, 0x3019,  98,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   355,     -1,  99,   44,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   355, 0x1024,  99,   44,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   358,     -1, 102,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_14_loop ),
};

/* own 16: pl0c_sp22 */
const Sint32 pl0c_own_16[] = {
	CG_FRAME(     1,          0,    0,    1,   359, 0x1330, 103,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 53: pl0c_sp26 */
const Sint32 pl0c_own_53[] = {
	CG_FRAME(     5,          0,    0,    0,    83, 0x1330,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 52: pl0c_sp22 */
const Sint32 pl0c_own_52[] = {
	CG_FRAME(     3,          0,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   396,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,    82, 0x1330,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_17_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_17_loop ),
};

const Sint32 pl0c_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,    82, 0x1330,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	0x00003880,
};

const Sint32 pl0c_own_18[] = {
	CG_FRAME(     6,          0,    0,    0,    82, 0x1330,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_18_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_18_loop ),
};

/* own 49: pl0c_sp20 (49 + atck_level) */
const Sint32 pl0c_own_49[] = {
	CG_FRAME(     4,          0,    0,    1,   354,     -1,  98,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   355,     -1,  99,   44,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_49_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   358,     -1, 100,   45,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_49_loop ),
};

/* own 20: pl0c_sp10 (20 + atck_level) */
const Sint32 pl0c_own_20[] = {
	CG_FRAME(     2,          0,    0,    1,   321,     -1,   9,    0,   0,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   322,     -1, 104,    0,   0,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   324,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   325,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   327,     -1, 105,    0,   0,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   328, 0x1021, 106,    0,   0,     0,   0,     0, 159,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329, 0x3007, 107,    0,   0,     0,   0,     0, 126,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   330,     -1, 108,   46,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1, 108,   46,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   47,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1, 108,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_20_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_20_loop ),
};

const Sint32 pl0c_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    1,   321,     -1,   9,    0,   0,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   322,     -1, 104,    0,   0,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   324,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   325,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1, 105,    0,   0,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   327,     -1, 105,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328, 0x1021, 106,    0,   0,     0,   0,     0, 159,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328, 0x3007, 106,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1, 107,    0,   0,     0,   0,     0, 126,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   330,     -1, 108,   48,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1, 108,   48,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   49,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1, 108,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	0x00003cc8,
};

const Sint32 pl0c_own_21[] = {
	CG_FRAME(     2,          0,    0,    1,   321,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   322,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   324,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   325,     -1, 104,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1, 105,    0,   0,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   327,     -1, 105,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328, 0x1021, 106,    0,   0,     0,   0,     0, 159,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328, 0x3007, 106,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1, 107,    0,   0,     0,   0,     0, 126,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   330,     -1, 108,   50,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1, 108,   50,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   331,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,   51,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1, 108,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_21_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_21_loop ),
};

/* own 23: pl0c_sp30 */
const Sint32 pl0c_own_23[] = {
	CG_FRAME(     2,          0,    0,    1,     0,     -1,   1,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    48,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   335,     -1, 120,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_23_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   335,     -1, 120,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1, 120,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   337,     -1, 120,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   338,     -1, 120,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_23_loop ),
};

const Sint32 pl0c_own_24[] = {
	CG_FRAME(     8,          0,    0,   -1,   343,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   344,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   345,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    12,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,   -1,   392,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   393,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   394,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   394, 0x3009,   9,    0,   0,     0,   0,     0,   0,    216,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   395,     -1,   9,    0,   0,     0,   0,     0, 160,    216,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   396,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,     9,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    2,    10,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_24_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    10,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_24_loop ),
};

const Sint32 pl0c_own_25[] = {
	CG_FRAME(    12,          0,    0,    1,   346, 0x3007,   9,    0,   0,     0,   0,     0,   0,    216,    30,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   347,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    31,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   348,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    32,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   349,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   346,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    30,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   350,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    34,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   351,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    21,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    44,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    41,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_25_loop ),
};

/* own 26: pl0c_sp33 */
const Sint32 pl0c_own_26[] = {
	CG_FRAME(     3,          0,    0,    0,   352,     -1, 121,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   353, 0x1330, 122,    0,   0,     0,   0,     0, 126,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   353,     -1, 122,   52,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1, 122,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   352,     -1, 121,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_26_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_26_loop ),
};

/* own 27: sp53_miss */
const Sint32 pl0c_own_27[] = {
	CG_FRAME(     3,          0,    0,    0,   342,     -1, 123,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1, 123,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340,     -1, 123,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   340,     -1, 123,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_27_loop ),
};

/* own 28: pl0c_mis0 */
const Sint32 pl0c_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     9,     -1,   2,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_28_loop ),
};

/* own 41: pl0c_str00 (41 + atck_level), pl0c_sp50 (41 + atck_level) */
const Sint32 pl0c_own_41[] = {
	CG_FRAME(     4,          0,    0,    1,   316,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   317,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   318, 0x301a, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   318, 0x1024, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_41_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   319,     -1, 145,   95,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   320,     -1, 145,   95,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_41_loop ),
};

const Sint32 pl0c_unused_07[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    1,   342,     -1, 123,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   341,     -1, 123,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   340,     -1, 123,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   316,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   317,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   318, 0x301a, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   318, 0x1024, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1, 145,  124,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   320,     -1, 145,  124,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	0x000043f4,
};

const Sint32 pl0c_own_42[] = {
	CG_FRAME(     4,          0,    0,    1,   316,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   317,     -1,  21,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   318, 0x301a, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   318, 0x1024, 145,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_42_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   319,     -1, 145,  150,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   320,     -1, 145,  150,   0,    16,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_42_loop ),
};

/* own 44: pl0c_sp25, pl0c_str02, pl0c_str03, pl0c_sp52, pl0c_sp53 */
const Sint32 pl0c_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   106,     -1, 126,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   107,     -1, 126,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,  54,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   226,     -1,  55,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0c_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   104,     -1,  55,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   105,     -1,  55,    0,   3,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl0c_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  55,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   105,     -1,  55,    0,   3,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0c_nml_56[] = {
	CG_FRAME(     6,          0,    0,    0,   106,     -1,  55,    0,   3,     0,   0,     0, 146,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,  55,    0,   3,     0,   0,     0, 155,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   108,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   110,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   111,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_unused_08[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   109,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   108,     -1, 127,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

/* own 29: pl0c_nage00 */
const Sint32 pl0c_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   392,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   393,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   394,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   394,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394, 0x3009,   9,    0,   3,     0,   0,     0,   0,    216,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   395,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     8,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     9,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   395,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   396,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_29_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_29_loop ),
};

/* own 30: pl0c_nage10 */
const Sint32 pl0c_own_30[] = {
	CG_FRAME(    10,          0,    0,   -1,   402,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    13,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,   -1,   403,     -1,   9,    0,   3,     0,   0,     0, 144,    216,    14,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   404,     -1,   9,    0,   0,     0,   0,     0,   0,    216,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    17,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   407, 0x3009,   9,    0,   3,     0,   0,     0,   0,    216,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   408,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    19,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   409,     -1,   9,    0,   3,     0,   0,     0, 146,    216,    20,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   410,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   9,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   9,    0,   3,     0,   0,     0, 160,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   422,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_30_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; own 31: pl0c_jnage10 */
const Sint32 pl0c_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    23,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    24,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    25,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399, 0x3009,   9,    0,   3,     0,   0,     0,   0,    216,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   400,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     8,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   400,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     9,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   401,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    10,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_58_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_nml_58_loop ),
};

/* own 32: pl0c_jnage00 */
const Sint32 pl0c_own_32[] = {
	CG_FRAME(     6,          0,    0,    0,   423,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   9,    0,   3,     0,   0,     0,   0,    216,    29,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   425, 0x300c,   9,    0,   3,     0,   0,     0,   0,    216,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,    40,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    41,     -1,   9,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_47[] = {
	CG_FRAME(     2,          0,    0,    1,   425,     -1,   3,    0,   3,     0,   0,     0,   0,    216,    29,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    1,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_02[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   1,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306,     -1,   1,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307,     -1,   1,    0,   1,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308, 0x1024,   1,    0,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,   53,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   54,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   54,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_02_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   55,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   55,   2,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_02_loop ),
};

const Sint32 pl0c_own_01[] = {
	CG_FRAME(     2,          0,    0,    0,   229,     -1,  59,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   230,     -1,  60,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   231,     -1,  61,   56,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232,     -1,  62,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  62,   57,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  63,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   231,     -1,  61,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   234,     -1,  56,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_01_loop ),
};

/* own 33: pl0c_sp60 (33 + atck_level) */
const Sint32 pl0c_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   305,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   305, 0x301c,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   306,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   307,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   308, 0x301d,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   354, 0x1023,  98,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  99,   58,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 100,   59,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 100,   59,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 100,   59,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_33_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   356, 0x1023, 100,   60,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 100,   60,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   358,     -1, 100,   60,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_33_loop ),
};

const Sint32 pl0c_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   305,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   305, 0x301c,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   306,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   307,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   308, 0x301d,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   354, 0x1023,  98,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  99,   64,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 101,   65,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 101,   65,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 101,   65,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 101,   66,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 101,   66,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 101,   66,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_34_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   356, 0x1023, 101,   67,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 101,   67,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   358,     -1, 101,   67,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_34_loop ),
};

const Sint32 pl0c_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   305,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    35,          0,    0,   -1,   305, 0x301c,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   306,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   307,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   308, 0x301d,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   354,     -1,  98,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  99,   71,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 102,   72,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 102,   72,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 102,   72,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 102,   73,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 102,   73,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 102,   73,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1, 102,   74,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 102,   74,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358,     -1, 102,   74,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_35_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   356, 0x1023, 102,   75,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1, 102,   75,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   358,     -1, 102,   75,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_35_loop ),
};

/* own 36: pl0c_sp63 */
const Sint32 pl0c_own_36[] = {
	CG_FRAME(     6,          0,    0,    0,   359, 0x1330, 103,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,    82,     -1,   2,    0,   0,     0,   0,     0, 160,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_36_loop ),
};

/* own 37: pl0c_sp64 (37 + atck_level) */
const Sint32 pl0c_own_37[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306, 0x1024,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x301e,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,   61,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   62,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   62,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_37_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   63,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_37_loop ),
};

const Sint32 pl0c_own_38[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306, 0x1024,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x301e,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,   68,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   69,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   69,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_38_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   70,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_38_loop ),
};

const Sint32 pl0c_own_39[] = {
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306, 0x1024,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307, 0x301e,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308,     -1,   1,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,   76,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,   77,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,   77,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   312,     -1,  96,   78,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311,     -1,  96,   78,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   312,     -1,  96,   78,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311,     -1,  96,   78,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_39_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   79,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   311,     -1,  96,   79,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   312,     -1,  96,   79,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   311,     -1,  96,   79,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_39_loop ),
};

/* own 74: pl0c_sp68 (74 + atck_level) */
const Sint32 pl0c_own_74[] = {
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_74_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_74_loop ),
};

const Sint32 pl0c_unused_09[] = {	/* nothing reaches it */
	CG_FRAME(     7,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	0x000054ac,
};

const Sint32 pl0c_own_75[] = {
	CG_FRAME(     6,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_75_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_75_loop ),
};

const Sint32 pl0c_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   322, 0x301b,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   384,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   391,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   385,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   414,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  10,    0,   1,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1, 124,   98,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1, 124,   99,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x301a, 124,  100,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x133d, 124,  100,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x1024, 124,  100,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_54_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   386,     -1, 125,  101,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   387,     -1, 125,  102,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   388,     -1, 125,  103,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_54_loop ),
};

const Sint32 pl0c_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   322, 0x301b,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   384,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   391,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   385,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   414,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  10,    0,   1,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1, 124,  125,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1, 124,  126,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x301a, 124,  127,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x133d, 124,  127,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x1024, 124,  127,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_56_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   386,     -1, 125,  128,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   387,     -1, 125,  129,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   388,     -1, 125,  130,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_56_loop ),
};

const Sint32 pl0c_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   322, 0x301b,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   384,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,   -1,   391,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   385,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   414,     -1,  10,    0,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  10,    0,   1,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1, 124,  193,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1, 124,  194,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x301a, 124,  195,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x133d, 124,  195,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418, 0x1024, 124,  195,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_58_loop[] = {
	CG_FRAME(     6,          0,    0,    1,   386,     -1, 125,  196,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   387,     -1, 125,  197,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   388,     -1, 125,  198,   2,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_58_loop ),
};

const Sint32 pl0c_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   389,     -1,  21,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,  21,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,  21,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    40,     -1,  21,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    41,     -1,  21,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

/* own 99: pl0c_sp76 (99 + atck_level) */
const Sint32 pl0c_own_99[] = {
	CG_FRAME(     8,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_100[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_101[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_60[] = {
	CG_FRAME(     3,          0,    0,    1,     0,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   124,     -1, 120,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_60_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   121,     -1, 120,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   122,     -1, 120,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   123,     -1, 120,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   124,     -1, 120,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_60_loop ),
};

const Sint32 pl0c_own_61[] = {
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   361,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_61_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   319,     -1,  21,  104,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   320,     -1,  21,  105,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_61_loop ),
};

const Sint32 pl0c_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   361,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_65_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   319,     -1,  21,  131,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   320,     -1,  21,  132,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_65_loop ),
};

const Sint32 pl0c_own_69[] = {
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,   -1,   361,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_69_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   319,     -1,  21,  136,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   320,     -1,  21,  137,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_69_loop ),
};

const Sint32 pl0c_own_62[] = {
	CG_FRAME(    12,          0,    0,    1,   365,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   354,     -1,  98,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   355,     -1,  99,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_62_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 102,  112,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 102,  106,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   358,     -1, 102,  107,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_62_loop ),
};

const Sint32 pl0c_own_66[] = {
	CG_FRAME(    12,          0,    0,    1,   365,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   354,     -1,  98,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   355,     -1,  99,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_66_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 102,  133,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 102,  134,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   358,     -1, 102,  135,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_66_loop ),
};

const Sint32 pl0c_own_70[] = {
	CG_FRAME(    12,          0,    0,    1,   365,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,     9,     -1,   2,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   354,     -1,  98,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   355,     -1,  99,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_70_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   356,     -1, 102,  138,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1, 102,  139,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   358,     -1, 102,  140,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_70_loop ),
};

const Sint32 pl0c_own_63[] = {
	CG_FRAME(     1,          0,    0,    0,   359, 0x1330, 103,  108,   0,    16,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359,     -1, 103,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   2,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    48,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   302,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_72_loop[] = {
	CG_FRAME(     1,          0,    0,   -1,   366,     -1,  21,  109,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   367,     -1,  21,  110,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   368,     -1,  21,  111,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_72_loop ),
};

const Sint32 pl0c_own_73[] = {
	CG_FRAME(    18,          0,    0,    0,    43,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    47,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    49,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    41,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,     8,     -1,  21,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_77[] = {
	CG_FRAME(    12,          0,    0,    1,   346,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    30,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   347,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    31,      0,    0,     0 ),
};

const Sint32 pl0c_own_77_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    30,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   347,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    31,      0,    0,     0 ),
	CG_NEXT( pl0c_own_77_loop ),
};

const Sint32 pl0c_own_78[] = {
	CG_FRAME(     1,          0,    0,    1,   350,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    34,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   351,     -1,   9,    0,   0,     0,   0,     0,   0,    240,    21,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    44,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    45,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    48,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    41,     -1,   9,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_91[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,   361,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_81[] = {
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   370,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_79[] = {
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   372,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_80[] = {
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   374,     -1,   0,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_82[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   375,     -1, 128,  115,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_83[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   376,     -1, 129,  116,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_84[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   377,     -1, 130,  117,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_85[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   378,     -1, 131,  118,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_86[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   379,     -1, 132,  119,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_87[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   380,     -1, 133,  120,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_88[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   381,     -1, 134,  121,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_89[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   382,     -1, 135,  122,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_90[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1,   383,     -1, 136,  123,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_48[] = {
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   9,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   172,     -1,   9,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   175,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,   -1,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_48_loop ),
};

const Sint32 pl0c_own_92[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0, -113,    1,    79,     -1, 146,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END, -113,    0,    79,     -1, 146,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_94[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,  -73,    1,    79,     -1, 147,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,  -73,    0,    79,     -1, 147,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_96[] = {
	CG_FRAME(     8,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,  -72,    1,    79,     -1, 148,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,  -72,    0,    79,     -1, 148,    0,   0,     0,   0,     9,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_98[] = {
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    79,     -1,   1,    0,   0,     0,   0,     0,   0,    240,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_93[] = {
	CG_FRAME(     4,          0,    0,    1,    79,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   305,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   306,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   307,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   308,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   309,     -1,  94,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  95,  179,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  95,  179,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_93_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   312,     -1,  96,  179,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   311,     -1,  96,  179,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_NEXT( pl0c_own_93_loop ),
};

const Sint32 pl0c_own_95[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   212,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,  44,  180,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,  44,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,  43,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   324,     -1, 110,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1, 110,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328,     -1, 106,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1, 107,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1, 108,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1, 109,  181,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,  181,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,  181,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   332,     -1, 109,  181,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   333,     -1, 109,  181,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1, 108,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_own_97[] = {
	CG_FRAME(     6,          0,    0,    0,    79,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   238,     -1,   9,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,  10,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,  10,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,  10,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,  82,  185,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   257,     -1,  82,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   258,     -1,  83,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,  84,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   221,     -1,  48,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,  48,    0,   0,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   223,     -1,  49,  186,   4,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,  50,  186,   4,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,  50,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,  49,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   222,     -1,  48,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  51,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,    216,     0,      0,    0,     0 ),
};

const Sint32 pl0c_nml_105[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   445,     -1,   4,    0,   3,     0,   0,     0,   0,     48,     0,      0,    0,     0 ),
};

const Sint32 *const pl0c_shot_tbl[] = {
	pl0c_shot_00, pl0c_shot_00, pl0c_shot_00, 0,
};

const Sint32 pl0c_shot_00[] = {
	CG_FRAME(     1,  FRAME_END,    0,    1, 26440, 0x0000,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 *const pl0c_ef_tbl[] = {
	pl0c_ef_00, pl0c_ef_01, 0,
};

const Sint32 pl0c_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0, 26440, 0x0000 ),
};

const Sint32 pl0c_ef_01[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   166,     -1 ),
};

const Sint32 pl0c_unused_10[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};
