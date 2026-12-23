/* Ryuji Yamazaki (fighter 23): the animations, PL17_TBL.BIN on the Dreamcast. PL_DATA_WORK's
   bin_tbl points here, at the head (PL_CHAR_HEAD).

   pl17_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl17_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl17.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl17_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl17_shot_NN, pl17_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl17_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl17_hit.c)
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

extern const Sint32 pl17_nml_00[], pl17_nml_01[], pl17_nml_02[], pl17_nml_03[], pl17_nml_04[], pl17_nml_05[],
	pl17_nml_06[], pl17_nml_06_loop[], pl17_nml_07[], pl17_nml_08[], pl17_nml_09[], pl17_nml_09_loop[],
	pl17_nml_10[], pl17_nml_11[], pl17_nml_12[], pl17_nml_12_loop[], pl17_nml_13[], pl17_nml_14[],
	pl17_nml_15[], pl17_nml_15_loop[], pl17_nml_16[], pl17_nml_16_loop[], pl17_nml_17[], pl17_nml_17_loop[],
	pl17_nml_18[], pl17_nml_51[], pl17_nml_32[], pl17_nml_32_loop[], pl17_nml_37[], pl17_nml_34[],
	pl17_nml_38[], pl17_nml_33[], pl17_nml_33_loop[], pl17_nml_35[], pl17_nml_21[], pl17_nml_22[],
	pl17_nml_23[], pl17_nml_23_loop[], pl17_nml_24[], pl17_nml_25[], pl17_nml_26[], pl17_nml_26_loop[],
	pl17_nml_30[], pl17_nml_30_loop[], pl17_nml_31[], pl17_nml_31_loop[], pl17_nml_44[], pl17_nml_44_loop[],
	pl17_nml_45[], pl17_nml_45_loop[], pl17_nml_48[], pl17_nml_48_loop[], pl17_nml_46[], pl17_nml_46_loop[],
	pl17_nml_42[], pl17_nml_36[], pl17_nml_36_loop[], pl17_nml_64[], pl17_nml_64_loop[], pl17_nml_65[],
	pl17_nml_68[], pl17_nml_66[], pl17_nml_66_loop[], pl17_nml_39[], pl17_nml_39_loop[], pl17_nml_40[],
	pl17_nml_27[], pl17_dm_00[], pl17_dm_01[], pl17_dm_01_loop[], pl17_dm_02[], pl17_dm_02_loop[],
	pl17_dm_03[], pl17_dm_03_loop[], pl17_dm_04[], pl17_dm_04_loop[], pl17_dm_05[], pl17_dm_05_loop[],
	pl17_dm_06[], pl17_dm_06_loop[], pl17_dm_07[], pl17_dm_07_loop[], pl17_dm_08[], pl17_dm_08_loop[],
	pl17_dm_09[], pl17_dm_09_loop[], pl17_dm_34[], pl17_dm_19[], pl17_dm_19_loop[], pl17_dm_20[], pl17_dm_21[],
	pl17_dm_22[], pl17_dm_27[], pl17_dm_32[], pl17_dm_33[], pl17_dm_33_loop[], pl17_nml_52[], pl17_dm_44[],
	pl17_dm_23[], pl17_dm_23_loop[], pl17_dm_46[], pl17_dm_36[], pl17_dm_37[], pl17_dm_39[], pl17_dm_41[],
	pl17_dm_42[], pl17_dm_24[], pl17_dm_24_loop[], pl17_dm_26[], pl17_dm_26_loop[], pl17_dm_25[],
	pl17_dm_25_loop[], pl17_dm_47[], pl17_dm_47_loop[], pl17_dm_48[], pl17_dm_48_loop[], pl17_atck_00[],
	pl17_atck_01[], pl17_atck_02[], pl17_atck_03[], pl17_atck_04[], pl17_atck_05[], pl17_atck_06[],
	pl17_atck_07[], pl17_atck_08[], pl17_atck_09[], pl17_atck_10[], pl17_atck_11[], pl17_atck_12[],
	pl17_atck_16[], pl17_atck_13[], pl17_atck_17[], pl17_atck_14[], pl17_atck_15[], pl17_atck_18[],
	pl17_atck_19[], pl17_atck_20[], pl17_own_00[], pl17_own_00_loop[], pl17_own_01[], pl17_own_114[],
	pl17_own_02[], pl17_own_03[], pl17_own_04[], pl17_own_93[], pl17_own_110[], pl17_own_111[], pl17_own_96[],
	pl17_own_45[], pl17_own_87[], pl17_own_90[], pl17_own_31[], pl17_own_103[], pl17_own_104[], pl17_own_46[],
	pl17_own_32[], pl17_own_33[], pl17_own_34[], pl17_own_35[], pl17_own_36[], pl17_own_37[], pl17_own_38[],
	pl17_own_38_loop[], pl17_own_47[], pl17_own_42[], pl17_own_48[], pl17_own_43[], pl17_own_40[],
	pl17_own_44[], pl17_own_05[], pl17_own_24[], pl17_own_24_loop[], pl17_own_25[], pl17_own_06[],
	pl17_own_06_loop[], pl17_own_07[], pl17_own_07_loop[], pl17_own_08[], pl17_own_10[], pl17_own_10_loop[],
	pl17_own_11[], pl17_own_11_loop[], pl17_own_20[], pl17_own_20_loop[], pl17_own_22[], pl17_own_22_loop[],
	pl17_own_12[], pl17_own_12_loop[], pl17_own_13[], pl17_own_13_loop[], pl17_own_14[], pl17_own_15[],
	pl17_own_18[], pl17_own_16[], pl17_nml_54[], pl17_nml_55[], pl17_nml_56[], pl17_own_26[],
	pl17_own_26_loop[], pl17_own_27[], pl17_own_27_loop[], pl17_own_28[], pl17_own_28_loop[], pl17_own_49[],
	pl17_own_50[], pl17_own_51[], pl17_own_52[], pl17_own_53[], pl17_own_54[], pl17_own_55[], pl17_own_56[],
	pl17_own_57[], pl17_own_58[], pl17_own_59[], pl17_own_60[], pl17_own_61[], pl17_own_62[], pl17_own_63[],
	pl17_own_64[], pl17_own_65[], pl17_own_66[], pl17_own_67[], pl17_own_68[], pl17_own_69[], pl17_own_70[],
	pl17_own_71[], pl17_own_72[], pl17_own_73[], pl17_own_74[], pl17_own_75[], pl17_own_105[], pl17_own_76[],
	pl17_unused_00[], pl17_own_77[], pl17_own_78[], pl17_own_82[], pl17_own_83[], pl17_own_84[],
	pl17_own_106[], pl17_own_107[], pl17_own_108[], pl17_own_109[], pl17_own_99[], pl17_own_100[],
	pl17_own_101[], pl17_own_86[], pl17_shot_00[], pl17_shot_02[], pl17_ef_00[], pl17_ef_02[], pl17_ef_03[],
	pl17_ef_23[], pl17_ef_24[], pl17_ef_25[], pl17_ef_04[], pl17_ef_20[], pl17_ef_05[], pl17_ef_06[],
	pl17_ef_07[], pl17_ef_08[], pl17_ef_09[], pl17_ef_10[], pl17_ef_11[], pl17_ef_12[], pl17_ef_13[],
	pl17_ef_14[], pl17_ef_15[], pl17_ef_16[], pl17_ef_17[], pl17_ef_18[], pl17_ef_19[], pl17_ef_22[],
	pl17_ef_34[], pl17_ef_35[], pl17_ef_36[], pl17_ef_37[], pl17_ef_38[], pl17_ef_39[], pl17_ef_40[],
	pl17_ef_41[], pl17_ef_42[], pl17_ef_43[], pl17_ef_44[], pl17_ef_45[], pl17_ef_46[], pl17_ef_47[],
	pl17_ef_48[], pl17_ef_49[], pl17_ef_49_loop[], pl17_ef_26[], pl17_ef_27[], pl17_ef_28[], pl17_ef_29[],
	pl17_ef_30[], pl17_ef_31[], pl17_ef_32[], pl17_ef_51[];
extern const Sint32 *const pl17_unk_04[], *const pl17_nml_tbl[], *const pl17_own_tbl[], *const pl17_atck_tbl[],
	*const pl17_dm_tbl[], *const pl17_shot_tbl[], *const pl17_ef_tbl[];
extern const Sint32 *const *const pl17_grp_tbl[];
extern const void *const pl17_char_head[];

const void *const pl17_char_head[] = {
	pl17_grp_tbl, pl17_unk_04, pl17_shot_tbl, pl17_ef_tbl,
};

const Sint32 *const pl17_unk_04[] = {
	pl17_nml_00, pl17_own_26, pl17_own_27, pl17_own_28, pl17_own_18, pl17_own_40,
	pl17_own_93, pl17_own_96, pl17_own_45, pl17_own_87, pl17_nml_46, 0,
};

const Sint32 *const *const pl17_grp_tbl[] = {
	pl17_nml_tbl, pl17_dm_tbl, pl17_own_tbl, pl17_atck_tbl, pl17_nml_tbl, pl17_dm_tbl,
	pl17_own_tbl, pl17_atck_tbl, pl17_nml_tbl, pl17_dm_tbl, pl17_own_tbl, pl17_atck_tbl,
};

const Sint32 *const pl17_nml_tbl[] = {
	pl17_nml_00, pl17_nml_01, pl17_nml_02, pl17_nml_03, pl17_nml_04, pl17_nml_05,
	pl17_nml_06, pl17_nml_07, pl17_nml_08, pl17_nml_09, pl17_nml_10, pl17_nml_11,
	pl17_nml_12, pl17_nml_13, pl17_nml_14, pl17_nml_15, pl17_nml_16, pl17_nml_17,
	pl17_nml_18, pl17_nml_18, pl17_nml_18, pl17_nml_21, pl17_nml_22, pl17_nml_23,
	pl17_nml_24, pl17_nml_25, pl17_nml_26, pl17_nml_27, pl17_nml_27, pl17_nml_27,
	pl17_nml_30, pl17_nml_31, pl17_nml_32, pl17_nml_33, pl17_nml_34, pl17_nml_35,
	pl17_nml_36, pl17_nml_37, pl17_nml_38, pl17_nml_39, pl17_nml_40, pl17_nml_02,
	pl17_nml_42, pl17_nml_42, pl17_nml_44, pl17_nml_45, pl17_nml_46, pl17_nml_44,
	pl17_nml_48, pl17_nml_46, pl17_nml_27, pl17_nml_51, pl17_nml_52, pl17_nml_52,
	pl17_nml_54, pl17_nml_55, pl17_nml_56, pl17_nml_56, pl17_nml_27, pl17_nml_27,
	pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_64, pl17_nml_65,
	pl17_nml_66, pl17_nml_64, pl17_nml_68, 0,
};

const Sint32 *const pl17_own_tbl[] = {
	pl17_own_00, pl17_own_01, pl17_own_02, pl17_own_03, pl17_own_04, pl17_own_05,
	pl17_own_06, pl17_own_07, pl17_own_08, pl17_own_08, pl17_own_10, pl17_own_11,
	pl17_own_12, pl17_own_13, pl17_own_14, pl17_own_15, pl17_own_16, pl17_own_16,
	pl17_own_18, pl17_own_18, pl17_own_20, pl17_own_20, pl17_own_22, pl17_own_22,
	pl17_own_24, pl17_own_25, pl17_own_26, pl17_own_27, pl17_own_28, pl17_nml_00,
	pl17_nml_00, pl17_own_31, pl17_own_32, pl17_own_33, pl17_own_34, pl17_own_35,
	pl17_own_36, pl17_own_37, pl17_own_38, pl17_own_38, pl17_own_40, pl17_own_40,
	pl17_own_42, pl17_own_43, pl17_own_44, pl17_own_45, pl17_own_46, pl17_own_47,
	pl17_own_48, pl17_own_49, pl17_own_50, pl17_own_51, pl17_own_52, pl17_own_53,
	pl17_own_54, pl17_own_55, pl17_own_56, pl17_own_57, pl17_own_58, pl17_own_59,
	pl17_own_60, pl17_own_61, pl17_own_62, pl17_own_63, pl17_own_64, pl17_own_65,
	pl17_own_66, pl17_own_67, pl17_own_68, pl17_own_69, pl17_own_70, pl17_own_71,
	pl17_own_72, pl17_own_73, pl17_own_74, pl17_own_75, pl17_own_76, pl17_own_77,
	pl17_own_78, pl17_own_56, pl17_own_57, pl17_own_58, pl17_own_82, pl17_own_83,
	pl17_own_84, pl17_nml_00, pl17_own_86, pl17_own_87, pl17_own_87, pl17_own_87,
	pl17_own_90, pl17_own_90, pl17_own_90, pl17_own_93, pl17_own_93, pl17_own_93,
	pl17_own_96, pl17_own_96, pl17_own_96, pl17_own_99, pl17_own_100, pl17_own_101,
	pl17_own_31, pl17_own_103, pl17_own_104, pl17_own_105, pl17_own_106, pl17_own_107,
	pl17_own_108, pl17_own_109, pl17_own_110, pl17_own_111, pl17_own_111, pl17_own_111,
	pl17_own_114, 0,
};

const Sint32 *const pl17_atck_tbl[] = {
	pl17_atck_00, pl17_atck_01, pl17_atck_02, pl17_atck_03, pl17_atck_04, pl17_atck_05,
	pl17_atck_06, pl17_atck_07, pl17_atck_08, pl17_atck_09, pl17_atck_10, pl17_atck_11,
	pl17_atck_12, pl17_atck_13, pl17_atck_14, pl17_atck_15, pl17_atck_16, pl17_atck_17,
	pl17_atck_18, pl17_atck_19, pl17_atck_20, pl17_nml_00, pl17_nml_00, pl17_nml_00,
	pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00, pl17_nml_00,
	pl17_nml_00, pl17_nml_00, 0,
};

const Sint32 *const pl17_dm_tbl[] = {
	pl17_dm_00, pl17_dm_01, pl17_dm_02, pl17_dm_03, pl17_dm_04, pl17_dm_05,
	pl17_dm_06, pl17_dm_07, pl17_dm_08, pl17_dm_09, pl17_nml_21, pl17_nml_22,
	pl17_nml_23, pl17_nml_24, pl17_nml_25, pl17_nml_26, pl17_nml_27, pl17_nml_27,
	pl17_nml_27, pl17_dm_19, pl17_dm_20, pl17_dm_21, pl17_dm_22, pl17_dm_23,
	pl17_dm_24, pl17_dm_25, pl17_dm_26, pl17_dm_27, pl17_dm_19, pl17_dm_21,
	pl17_nml_30, pl17_nml_31, pl17_dm_32, pl17_dm_33, pl17_dm_34, pl17_nml_00,
	pl17_dm_36, pl17_dm_37, pl17_dm_37, pl17_dm_39, pl17_dm_39, pl17_dm_41,
	pl17_dm_42, pl17_nml_52, pl17_dm_44, pl17_nml_00, pl17_dm_46, pl17_dm_47,
	pl17_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl17_win0, pl17_appear1, vs02_appear0, vs12_appear4, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl17_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl17_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl17_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl17_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   280,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,  64,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,  64,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl17_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   267,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   324,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl17_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   322,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   323,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl17_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   327,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   328,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl17_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   329,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   330,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   331,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   267,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl17_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl17_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl17_nml_18[] = {
	CG_FRAME(     8,          0,    0,    0,   292,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl17_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   300,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl17_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   346,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_32_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_32_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl17_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   347,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348, 0x1336,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   350,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351, 0x1337,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   352,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_37 ),
};

/* nml 34: pl17_spb2 */
const Sint32 pl17_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 38: pl17_nage01, pl_dash_ism1 */
const Sint32 pl17_nml_38[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl17_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_33_loop ),
};

/* nml 35: pl17_spb2 */
const Sint32 pl17_nml_35[] = {
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl17_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl17_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl17_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl17_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   339,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl17_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   340,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl17_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   340,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   339,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   341,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl17_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   372,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   373,     -1,  12,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   374,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,  12,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   376,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   377,     -1,  12,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_30_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl17_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_31_loop ),
};

/* nml 44: pl17_win2 */
const Sint32 pl17_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   451,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   452,     -1,   0,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   453,     -1,   0,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,   0,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    6,   455,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_44_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   0,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   0,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   455,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_44_loop ),
};

const Sint32 pl17_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   0,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   457,     -1,   0,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   458,     -1,   0,    0,   3,     1,   0,     0, 111,     88,     0,      0,    0,    18 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(     7,          0,    0,    0,   460,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(     5,          0,    8,    0,   461,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(    16,          0,    8,    0,   462,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,    18 ),
	CG_FRAME(     5,          0,    0,    0,   463,     -1,   0,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,    18 ),
};

const Sint32 pl17_nml_45_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,    18 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,    18 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_NEXT( pl17_nml_45_loop ),
};

/* nml 48: pl17_win2 */
const Sint32 pl17_nml_48[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   0,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   457,     -1,   0,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    7,   458,     -1,   0,    0,   3,     1,   0,     0, 111,     88,     0,      0,    0,    18 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(     7,          0,    0,    0,   460,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(     5,          0,    8,    0,   461,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_FRAME(    16,          0,    8,    0,   462,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,    18 ),
	CG_FRAME(     5,          0,    0,    0,   463,     -1,   0,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,    18 ),
};

const Sint32 pl17_nml_48_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,    18 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,    18 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   464,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,    18 ),
	CG_NEXT( pl17_nml_48_loop ),
};

const Sint32 pl17_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   0,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   467,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468, 0x3008,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   469, 0x1021,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   470, 0x102d,   0,    0,   3,     0,   0,     0,   0,     88,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   0,    0,   3,     0,   0,     0, 146,     88,    32,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,   0,    0,   3,     0,   0,     0, 154,     88,    24,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   473,     -1,   0,    0,   3,     0,   0,     0,   0,     88,    25,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    5,   474,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     2,      0,    0,     0 ),
};

const Sint32 pl17_nml_46_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0, 154,     88,     3,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     3,      0,    0,     0 ),
	CG_NEXT( pl17_nml_46_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl17_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   414,     -1,   0,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   415,     -1,   0,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   417,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 36: pl17_appear0 */
const Sint32 pl17_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0, 149,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445, 0x1055,   1,    0,   3,     0,   0,     0, 150,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446, 0xf000,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_36_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_36_loop ),
};

const Sint32 pl17_nml_64[] = {
	CG_FRAME(     4,          0,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502, 0xf001,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_64_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_64_loop ),
};

/* nml 65: vs12_appear0 */
const Sint32 pl17_nml_65[] = {
	CG_FRAME(     1,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,   33,     0 ),
	CG_FRAME(     6,          0,    0,    0,   476, 0xf002,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,   33,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,   34,     0 ),
	CG_FRAME(     6,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,   35,     0 ),
	CG_FRAME(     6,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,   36,     0 ),
	CG_FRAME(     6,          0,    0,    0,   480,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,   37,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,   38,     0 ),
	CG_FRAME(     6,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,   46,     0 ),
	CG_FRAME(     6,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,   47,     0 ),
	CG_FRAME(     6,          0,    0,    1,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   489,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(   -93,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   496,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 68: vs12_appear2 */
const Sint32 pl17_nml_68[] = {
	CG_FRAME(     4,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_68 ),
};

/* nml 66: vs12_appear3 */
const Sint32 pl17_nml_66[] = {
	CG_FRAME(     4,          0,    0,    2,   500,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_66_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_66_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl17_nml_39[] = {
	CG_FRAME(     2,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl17_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl17_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_00 ),
};

const Sint32 pl17_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   921,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   922,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   923,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   924,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   925,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   926,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   927,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   928,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   965,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   966,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   967,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   968,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   945,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   946,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   947,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   948,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   949,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   950,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   951,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   952,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   953,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   954,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   955,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   937,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   938,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   939,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   933,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   934,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   935,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_00 ),
};

const Sint32 pl17_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_01_loop ),
};

const Sint32 pl17_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl17_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   923,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl17_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   920,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_03_loop ),
};

const Sint32 pl17_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_04_loop ),
};

const Sint32 pl17_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl17_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   927,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   926,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   925,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl17_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl17_dm_06_loop ),
};

const Sint32 pl17_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   929,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   930,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   929,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_07_loop ),
};

const Sint32 pl17_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   930,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   931,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   930,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   929,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_08_loop ),
};

const Sint32 pl17_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   931,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   932,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   931,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   930,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl17_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   929,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_09_loop ),
};

const Sint32 pl17_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   926,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl17_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   946,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl17_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   947,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl17_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl17_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   950,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl17_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl17_dm_21[] = {
	CG_FRAME(     5,          0,    0,    0,   951,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   952,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   953,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl17_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   954,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl17_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   956,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl17_dm_27 ),
};

const Sint32 pl17_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   928,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   926,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   965,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   966,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   967,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   968,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   965,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   966,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   967,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   968,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   947,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl17_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   948,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl17_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl17_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   391,     -1,   1,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   392,     -1,   1,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   393,     -1,   1,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   394,     -1,   1,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl17_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   395,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   396,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   397,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   398,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   399,     -1,   2,    0,  48,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   937,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   938,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   939,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_23_loop ),
};

const Sint32 pl17_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   933,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   934,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   935,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   936,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl17_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   945,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl17_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   946,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl17_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   947,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl17_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   948,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl17_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   949,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl17_dm_42 ),
};

const Sint32 pl17_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   946,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   947,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   948,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   957,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   958,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   959,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl17_dm_26[] = {
	CG_FRAME(    12,          0,    0,    0,   960,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_26_loop[] = {
	CG_FRAME(    16,          0,    0,    0,   961,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   962,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   963,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   964,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_26_loop ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl17_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,   332,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   335,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   335,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl17_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   920,     -1,   6,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   970, 0x1340,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   972,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   973,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   974,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   975, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   976,     -1,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   332,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   335,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   335,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl17_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   920,     -1,   6,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   969,     -1,   6,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   970, 0x1340,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   972,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   973,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   974,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   975, 0x1333,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
};

const Sint32 pl17_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   976,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl17_dm_48_loop ),
};

const Sint32 pl17_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   519, 0x1120,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   520,     -1,   1,    1,   4,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   521,     -1,   1,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   522,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   544, 0x1120,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   545,     -1,  28,    2,   4,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   546,     -1,  28,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   547,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   548,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   548,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   524,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525, 0x1221,  29,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,  29,    5,   0,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_03[] = {
	CG_FRAME(     2,          0,   12,    0,   549,     -1,   1,    0,   0,     0,   0,     0, 153,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   550, 0x1221,   1,    0,   0,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,  30,    6,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  30,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   553,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x1123,   1,    0,   4,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   534,     -1,   1,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,  31,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   562,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_06[] = {
	CG_FRAME(     5,          0,    0,    0,   536, 0x1224,   1,    0,   0,     0,   0,     0, 153,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   537,     -1,  32,    7,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,  33,   26,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   539,     -1,  33,   26,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   540,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   541,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   542,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   564,     -1,  34,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565, 0x1224,  34,    0,   0,     0,   0,     0, 211,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,  35,    8,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl17_sit_p00 */
const Sint32 pl17_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   572, 0x1120,   2,    0,   4,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   573,     -1,  36,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   574,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   575,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   575,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl17_sit_p00 */
const Sint32 pl17_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   577, 0x1221,  58,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   578,     -1,  58,  135,   0,     0,   0,     0, 115,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   579,     -1,  37,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,  37,  132,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   582,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   583,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   584,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   585,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   586,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   587,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   587,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl17_sit_k00 */
const Sint32 pl17_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   588, 0x1123,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,  38,   10,   0,     0,   0,     0, 212,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   591,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   591,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl17_sit_k00 */
const Sint32 pl17_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   593,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x1224,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   595,     -1,  39,   12,   0,     0,   0,     0, 210,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  39,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   596,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   597,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   593,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl17_jatck_set */
const Sint32 pl17_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   599,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   601,     -1,  40,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 16: pl17_jatck_set */
const Sint32 pl17_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   599,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   601,     -1,  40,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   603,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 13: pl17_jatck_set */
const Sint32 pl17_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  41,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   607,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   608,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   610,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 17: pl17_jatck_set */
const Sint32 pl17_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   606,     -1,  41,   19,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   607,     -1,  41,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   608,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   610,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   611,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 14: pl17_jatck_set */
const Sint32 pl17_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   613, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   614,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   613,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   612,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 15: pl17_jatck_set */
const Sint32 pl17_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   616, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   617,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   618,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   619,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   620,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   621,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 18: pl17_jatck_set */
const Sint32 pl17_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   622,     -1,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   623, 0x1123,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   624,     -1,  44,   18,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,   3,    0,   3,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   622,     -1,   3,    0,   3,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

/* atck 19: pl17_jatck_set */
const Sint32 pl17_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   625,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   627,     -1,  45,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   628,     -1,  45,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629,     -1,  45,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   630,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   631,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl17_nml_51 ),
};

const Sint32 pl17_atck_20[] = {
	CG_FRAME(     7,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   905,     -1,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   906,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   907, 0x1221,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   908,     -1,  46,   21,   4,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   909,     -1,  46,   21,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   910,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   911,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   912,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   912,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 0: vs02_appear1, pl17_sp00 */
const Sint32 pl17_own_00[] = {
	CG_FRAME(     4,          0,    0,    1,   632,     -1,   1,    0,   3,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   633,     -1,  47,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   634,     -1,  47,    0,   3,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   635,     -1,  47,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   636,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   640,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   641,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_00_loop ),
};

const Sint32 pl17_own_01[] = {
	CG_FRAME(     3,          0,    0,    0,   260, 0x3010,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_114[] = {
	CG_FRAME(     4,          0,    0,    0,   260, 0x3010,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   655, 0x301c,  47,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   656,     -1,  47,    0,   0,     0,   0,     0, 156,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  59,   27,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  62,   28,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   659,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   660,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   664,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   664,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
};

const Sint32 pl17_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   645, 0x301c,  47,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   646,     -1,  47,    0,   0,     0,   0,     0, 156,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,  60,   29,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,  63,   30,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,  63,    0,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   648,     -1,  63,    0,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   648,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   649,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   650,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   651,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   652,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   653,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   654,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   654,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
};

/* own 4: vs02_appear2 */
const Sint32 pl17_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   665, 0x301c,  47,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   666,     -1,  47,    0,   0,     0,   0,     0, 156,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,  61,   31,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,  64,   32,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,  64,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,  64,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   669,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   670,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   671,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   672,     -1,  48,    0,   3,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   673,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   674,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
};

const Sint32 pl17_own_93[] = {
	CG_FRAME(     4,          0,    0,    0,   834,     -1,   9,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   835, 0x3024,   9,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    0,   836,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   837,     -1,   1,    0,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   838, 0x133c,   1,   48,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   838,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   839,     -1,   1,   49,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   840,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   841,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   842,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   842,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   843, 0x1050,   1,    0,   0,     0,   0,     0,   0,    136,    11,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   844,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    12,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   845,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    12,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   846,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    14,      0,    5,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   846,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    14,      0,    5,     0 ),
};

/* own 110: pl17_sp93 */
const Sint32 pl17_own_110[] = {
	CG_FRAME(     3,          0,    1,    0,   886,     -1,   1,    0,   3,     0,   0,     0, 157,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   887,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   888,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   889,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   890,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   891,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   891,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 111: pl17_sp90 (111 + atck_level) */
const Sint32 pl17_own_111[] = {
	CG_FRAME(     4,          0,    0,    0,   834,     -1,   9,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   835, 0x3024,   9,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    0,   836,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   837,     -1,   1,    0,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   838, 0x133c,   1,   48,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   838,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   839,     -1,   1,   49,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   840,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   841,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   842,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   842,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   843, 0x1050,   1,    0,   0,     0,   0,     0,   0,    136,    11,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   844,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    12,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   845,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    12,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    1,   846,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    14,      0,    5,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   846,     -1,   1,   50,   0,     0,   0,     0,   0,    136,    14,      0,    5,     0 ),
};

/* own 96: pl17_sp94 (96 + atck_level) */
const Sint32 pl17_own_96[] = {
	CG_FRAME(     4,          0,    0,    1,   846, 0x1330,   1,    0,   0,     0,   0,     0,   1,    136,    16,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    0,   847,     -1,   1,    0,   0,     0,   0,     0, 127,    136,    15,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    1,   848, 0x1330,   1,    0,   0,     0,   0,     0,   1,    136,    16,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    0,   849,     -1,   1,    0,   0,     0,   0,     0, 127,    136,    17,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,    1,   850, 0x1330,   1,    0,   0,     0,   0,     0,   1,    136,    15,      0,    7,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   851,     -1,   1,    0,   0,     0,   0,     0, 127,    136,    19,      0,    7,     0 ),
	CG_NEXT( pl17_own_96 ),
};

/* own 45: pl17_sp95 */
const Sint32 pl17_own_45[] = {
	CG_FRAME(     4,          0,    0,    1,   852,     -1,   1,    0,   3,     0,   0,     0, 146,    136,    20,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    1,   853,     -1,   1,    0,   3,     0,   0,     0, 154,    136,    21,      0,    9,     0 ),
	CG_FRAME(     4,          0,    1,    0,   854, 0x1050,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   855,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   856,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   857,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   858,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   859,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   860,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
};

/* own 87: pl17_sp98 (87 + atck_level) */
const Sint32 pl17_own_87[] = {
	CG_FRAME(     2,          0,    0,    0,   914,     -1,   1,    0,   0,     0,   0,     0, 146,    136,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   917, 0x1334,   1,   98,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   918,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   919,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   914,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   917, 0x1334,   1,   99,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   918,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   919,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   914,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   917, 0x1334,   1,  100,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   918,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   919,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 90: pl17_sp99 (90 + atck_level) */
const Sint32 pl17_own_90[] = {
	CG_FRAME(     2,          0,    0,    0,   789, 0x3022,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   789,     -1,   1,    0,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   790, 0x1024,   1,  109,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   791,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   792,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   794,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 31: pl17_spa0 */
const Sint32 pl17_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   861, 0x3026,   9,    0,   0,     0,   0,     0, 146,    136,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   862,     -1,   9,    0,   0,     0,   0,     0, 154,    136,     2,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    0,   863,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   864,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   864,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   865,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   866,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   867,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   868,     -1,   1,  119,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   869,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   870,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   871,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   872,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   873,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_103[] = {
	CG_FRAME(     4,          0,    0,    0,   861, 0x3026,   9,    0,   0,     0,   0,     0, 146,    136,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   862,     -1,   9,    0,   0,     0,   0,     0, 154,    136,     2,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    0,   863,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   864,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   864,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   865,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   866,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   867,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   868,     -1,   1,  120,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   869,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   870,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   871,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   872,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   873,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_104[] = {
	CG_FRAME(     4,          0,    0,    0,   861, 0x3026,   9,    0,   0,     0,   0,     0, 146,    136,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   862,     -1,   9,    0,   0,     0,   0,     0, 154,    136,     2,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    0,   863,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   864,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   864,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   865,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   866,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   867,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   868,     -1,   1,  121,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   869,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   870,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   871,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   872,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   873,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 46: em17_spa4, pl17_spa4 */
const Sint32 pl17_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   874,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   875,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_46 ),
};

/* own 32: em17_spa5, pl17_spa5 */
const Sint32 pl17_own_32[] = {
	CG_FRAME(     4,          0,    0,    1,   876,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   877,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_32 ),
};

/* own 33: em17_spa6, pl17_spa6 */
const Sint32 pl17_own_33[] = {
	CG_FRAME(     4,          0,    0,    1,   878,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   879,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_33 ),
};

/* own 34: em17_spa7, pl17_spa7 */
const Sint32 pl17_own_34[] = {
	CG_FRAME(     4,          0,    0,    1,   880,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   881,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_34 ),
};

const Sint32 pl17_own_35[] = {
	CG_FRAME(     4,          0,    0,    1,   914,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   917, 0x1334,   1,   60,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   918,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   919,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_35 ),
};

/* own 36: pl17_sp70 (36 + atck_level) */
const Sint32 pl17_own_36[] = {
	CG_FRAME(     6,          0,    0,    0,   796,     -1,   1,    0,   0,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   797,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   798,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   799,     -1,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   800,     -1,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   801, 0x1024,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   802, 0x1334,  56,    0,   0,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,  56,   43,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   804,     -1,  57,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   805,     -1,  57,    0,   3,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   806,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   807,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_37[] = {
	CG_FRAME(     6,          0,    0,    0,   796,     -1,   1,    0,   0,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   797,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   798,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   799,     -1,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   800,     -1,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   801, 0x1024,  56,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   802, 0x1334,  56,    0,   0,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,  56,   45,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   804,     -1,  57,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   805,     -1,  57,    0,   3,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   806,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   807,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 38: pl17_sp80 (38 + atck_level) */
const Sint32 pl17_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   808,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   809,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   810,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     4,          0,    0,    0,   811,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    0,   812, 0x300f,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
};

const Sint32 pl17_own_38_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   811,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    1,   812,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    1,   811,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   812,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_NEXT( pl17_own_38_loop ),
};

/* own 47: pl17_sp81 (47 + atck_level) */
const Sint32 pl17_own_47[] = {
	CG_FRAME(     4,          0,    0,    1,   813, 0x3023,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,   12,     0 ),
	CG_FRAME(     4,          0,    0,    1,   814,     -1,  67,    0,   0,     0,   0,     0, 159,    136,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   815,     -1,  68,   46,   0,     0,   0,     0, 153,    136,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   815,     -1,  68,    0,   3,     0,   0,     0, 153,    136,     0,      0,   14,     0 ),
};

/* own 42: pl17_sp82 (42 + atck_level) */
const Sint32 pl17_own_42[] = {
	CG_FRAME(     8,          0,    0,    0,   818,     -1,  68,    0,   3,     0,   0,     0, 149,    136,     0,      0,   16,     0 ),
	CG_FRAME(     3,          0,    0,    0,   819,     -1,  68,    0,   3,     0,   0,     0, 153,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   820,     -1,   1,    0,   3,     0,   0,     0, 147,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   821,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   822,     -1,   1,    0,   3,     0,   0,     0, 146,    136,     0,      0,   16,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   822,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
};

const Sint32 pl17_own_48[] = {
	CG_FRAME(     4,          0,    0,    1,   813, 0x3023,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,   12,     0 ),
	CG_FRAME(     4,          0,    0,    1,   814,     -1,  67,    0,   0,     0,   0,     0, 159,    136,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   815,     -1,  68,   47,   0,     0,   0,     0, 153,    136,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   815,     -1,  68,    0,   3,     0,   0,     0, 153,    136,     0,      0,   14,     0 ),
};

const Sint32 pl17_own_43[] = {
	CG_FRAME(    12,          0,    0,    0,   818,     -1,  68,    0,   3,     0,   0,     0, 149,    136,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    0,   819,     -1,  68,    0,   3,     0,   0,     0, 153,    136,     0,      0,   16,     0 ),
	CG_FRAME(     3,          0,    0,    0,   820,     -1,   1,    0,   3,     0,   0,     0, 147,    136,     0,      0,   16,     0 ),
	CG_FRAME(     3,          0,    0,    0,   821,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
	CG_FRAME(     3,          0,    0,    0,   822,     -1,   1,    0,   3,     0,   0,     0, 146,    136,     0,      0,   16,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   822,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
};

/* own 40: pl17_sp82 (40 + atck_level) */
const Sint32 pl17_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,   816,     -1,   1,    0,   3,     0,   0,     0, 150,    136,    31,      0,   15,     0 ),
	CG_FRAME(    16,          0,    0,    0,   817,     -1,   1,    0,   3,     0,   0,     0, 153,    136,    31,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   818,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    31,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   823,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    26,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   824,     -1,   1,    0,   3,     0,   0,     0, 151,    136,    33,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    1,   825,     -1,   1,    0,   3,     0,   0,     0, 154,    136,    33,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   826,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   827,     -1,   1,    0,   3,     0,   0,     0, 148,    136,     0,      0,   15,     0 ),
	CG_FRAME(     4,          0,    0,    0,   828,     -1,   1,    0,   3,     0,   0,     0, 146,    136,     0,      0,   15,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   829,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
};

const Sint32 pl17_own_44[] = {
	CG_FRAME(     4,          0,    0,    1,   830,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   831,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   832,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   833,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 5: pl17_sp10 */
const Sint32 pl17_own_05[] = {
	CG_FRAME(     6,          0,    0,    0,   400, 0x3010,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 24: pl17_sp10 */
const Sint32 pl17_own_24[] = {
	CG_FRAME(     6,          0,    0,    0,   260, 0x3010,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_24_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_24_loop ),
};

/* own 25: pl17_sp12 */
const Sint32 pl17_own_25[] = {
	CG_FRAME(     6,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 6: pl17_sp20 (6 + atck_level) */
const Sint32 pl17_own_06[] = {
	CG_FRAME(     4,          0,    0,    0,   735, 0x301d,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_06_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   737,     -1,  52,    0,   0,     0,   0,     5, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,  52,    0,   0,     0,   0,     5, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   740,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   740,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_06_loop ),
};

const Sint32 pl17_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   735, 0x301d,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_07_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   737,     -1,  52,    0,   0,     0,   0,     5, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   738,     -1,  52,    0,   0,     0,   0,     5, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   739,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   740,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   740,     -1,  52,    0,   0,     0,   0,     5,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_07_loop ),
};

/* own 8: pl17_sp21 (8 + atck_level) */
const Sint32 pl17_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   741,     -1,  52,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   742,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   743,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   743,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 10: pl17_sp23 (10 + atck_level) */
const Sint32 pl17_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   744, 0x301e,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   745,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0, 157,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,  53,    0,   0,     0,   0,     0, 126,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,  53,   33,   0,     0,   0,     0, 146,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
};

const Sint32 pl17_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_NEXT( pl17_own_10_loop ),
};

const Sint32 pl17_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   744, 0x301e,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   745,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0, 157,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,  53,    0,   0,     0,   0,     0, 126,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,  53,   34,   0,     0,   0,     0, 146,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
};

const Sint32 pl17_own_11_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_NEXT( pl17_own_11_loop ),
};

/* own 20: pl17_sp60 (20 + atck_level) */
const Sint32 pl17_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759, 0x301f,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   760,     -1,  65,    0,   0,     0,   0,     6, 111,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   761,     -1,  65,  133,   0,     0,   0,     6,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   762,     -1,   1,    0,   0,     0,   0,     6,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   763,     -1,   1,    0,   0,     0,   0,     6,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(    16,          0,    0,    1,   764,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   765,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   766,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   767,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,   26,     0 ),
	CG_FRAME(     4,          0,    0,    0,   768,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
};

const Sint32 pl17_own_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   768,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_NEXT( pl17_own_20_loop ),
};

/* own 22: pl17_sp61 (22 + atck_level) */
const Sint32 pl17_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   765, 0x3020,   1,    0,   1,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   769,     -1,   1,    0,   1,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   770, 0x1050,   1,    0,   1,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   771,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   772,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   773,     -1,   1,    0,   1,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   774,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_22_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   775,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_22_loop ),
};

/* own 12: pl17_sp30 (12 + atck_level) */
const Sint32 pl17_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   713,     -1,   1,    0,   0,     0,   0,     0, 152,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   48,    1,   714, 0x3018,  54,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    1,   715,     -1,  54,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   716, 0x3028,  54,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,  54,   35,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,  54,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   721,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   722,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_12_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   723,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_12_loop ),
};

const Sint32 pl17_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   713,     -1,   1,    0,   0,     0,   0,     0, 152,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   714, 0x3018,  54,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   715,     -1,  54,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   716,     -1,  54,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717, 0x3028,  54,   36,   4,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,  54,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   725,     -1,   1,    0,   4,     0,   0,     0, 148,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   726,     -1,   1,    0,   4,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   727, 0x3029,  54,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   728,     -1,  54,   37,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   729,     -1,  54,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   730,     -1,  54,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   731,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_13_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   734,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_13_loop ),
};

/* own 14: pl17_sp40 (14 + atck_level) */
const Sint32 pl17_own_14[] = {
	CG_FRAME(     6,          0,    0,    0,   788, 0x3022,   1,    0,   0,     0,   0,     0, 144,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   789, 0x1024,  55,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   790,     -1,  55,   38,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   791,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   792,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   793,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   794,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   795,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   795,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   788, 0x3022,   1,    0,   0,     0,   0,     0, 144,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   789, 0x1024,  55,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   790,     -1,  55,   40,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   791,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   792,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   793,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   794,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   795,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   795,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 18: pl17_sp51 (18 + atck_level) */
const Sint32 pl17_own_18[] = {
	CG_FRAME(     6,          0,    0,    0,   777, 0x3021,   1,    0,   0,     0,   0,     0, 146,    208,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   778,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   780,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   781,     -1,   1,    0,   0,     0,   0,     0, 146,    208,    23,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   782,     -1,   1,    0,   0,     0,   0,     0, 156,    208,    27,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    1,   783, 0x1053,   1,    0,   0,     0,   0,     0,   0,    208,    28,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   784,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   785,     -1,   1,    0,   0,     0,   0,     0, 146,    208,    30,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   786,     -1,   1,    0,   0,     0,   0,     0, 156,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   787,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   787,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 16: pl17_sp50 (16 + atck_level) */
const Sint32 pl17_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   359,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   361, 0x300e,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl17_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl17_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl17_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 26: pl17_nage02 */
const Sint32 pl17_own_26[] = {
	CG_FRAME(     5,          0,    0,    0,   882,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     1,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   883, 0x300d,   1,    0,   3,     0,   0,     0, 154,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   884,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl17_own_26_loop[] = {
	CG_FRAME(    10,          0,    0,    0,   883,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    2,   884,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     3,      0,    0,     0 ),
	CG_NEXT( pl17_own_26_loop ),
};

/* own 27: pl17_nage1 */
const Sint32 pl17_own_27[] = {
	CG_FRAME(     5,          0,    0,    0,   885,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     4,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   886, 0x1334,   1,    0,   3,     0,   0,     0, 156,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   886, 0x1004,   1,    0,   3,     0,   0,     0, 157,    208,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   887,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   888,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   889,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   890,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   891,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   891,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_27_loop ),
};

/* own 28: pl17_Knage0 */
const Sint32 pl17_own_28[] = {
	CG_FRAME(     5,          0,    0,    0,   892,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   893,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   894,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   895,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   896, 0x1021,   1,    0,   3,     0,   0,     0, 147,    208,     8,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   897,     -1,   1,    0,   3,     0,   0,     0, 153,    208,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   898,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   899,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   900,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   901,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   902,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   903,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   903,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl17_own_28_loop ),
};

const Sint32 pl17_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   905,     -1,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   907, 0x1021,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   908,     -1,  46,   61,   0,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   910,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   911,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   912,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   912,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_50[] = {
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605, 0x1021,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   3,   62,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,   3,   62,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   608,     -1,   3,   62,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   611,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_51[] = {
	CG_FRAME(     2,          0,    0,    0,   576,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   577,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   578, 0x1021,   2,    0,   0,     0,   0,     0, 115,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   579,     -1,   2,   63,   0,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   581,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   582,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   583,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   584,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   585,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   586,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   587,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   587,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,   789, 0x3022,   1,    0,   0,     0,   0,     0, 153,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   789,     -1,   1,    0,   0,     0,   0,     0, 119,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   790, 0x1024,   1,   64,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   791,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   792,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   794,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,   65,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_54[] = {
	CG_FRAME(     2,          0,    0,    0,   796,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   797,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   798,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   799,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   800,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   801, 0x302a,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   801, 0x300d,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   801, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   802, 0x1334,   1,   66,   0,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   803,     -1,   1,   66,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   804,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   805,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   806,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   807,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_55[] = {
	CG_FRAME(    16,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565, 0x1024,   1,    0,   0,     0,   0,     0, 210,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,   1,   67,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   1,   67,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_57[] = {
	CG_FRAME(     3,          0,    0,    0,   777,     -1,   1,    0,   0,     0,   0,     0, 146,    208,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   778,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   779,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   780,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   781,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   782,     -1,   1,    0,   0,     0,   0,     0, 115,    208,    27,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    1,   783,     -1,   1,   68,   0,     0,   0,     0, 155,    208,    28,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   783,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    28,      0,    0,     0 ),
};

const Sint32 pl17_own_58[] = {
	CG_FRAME(     6,          0,    0,    1,   784,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   785,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   786,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   787,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   787,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   665, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   665, 0x301c,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   666,     -1,   1,    0,   0,     0,   0,     0, 210,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,   1,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,   1,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   669,     -1,   1,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   670,     -1,   1,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   671,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_60[] = {
	CG_FRAME(     2,          0,    0,    0,   645, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   645, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   646,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,   1,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   648,     -1,   1,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   649,     -1,   1,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   650,     -1,   1,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   651,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   655, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,   71,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,   1,   71,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   659,     -1,   1,   71,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660,     -1,   1,   71,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_62[] = {
	CG_FRAME(     2,          0,    0,    0,   655, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,   1,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   659,     -1,   1,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660,     -1,   1,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_63[] = {
	CG_FRAME(     2,          0,    0,    0,   789, 0x3022,   1,    0,   0,     0,   0,     0, 153,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   789,     -1,   1,    0,   0,     0,   0,     0, 119,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   790, 0x1024,   1,   73,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   791,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   792,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   793,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   794,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   795,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_64[] = {
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   605, 0x1021,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   606,     -1,   3,   74,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,   3,   74,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   3,   74,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   609,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   610,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   611,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_65[] = {
	CG_FRAME(     2,          0,    0,    0,   536, 0x1024,   1,    0,   0,     0,   0,     0, 153,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,   75,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,   76,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_66[] = {
	CG_FRAME(     2,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   905,     -1,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   906,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   907, 0x1021,  46,    0,   0,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   908,     -1,  46,   77,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   909,     -1,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   910,     -1,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   911,     -1,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   912,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   912,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_67[] = {
	CG_FRAME(     2,          0,    0,    0,   536, 0x1024,   1,    0,   0,     0,   0,     0, 153,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,   78,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,   79,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_68[] = {
	CG_FRAME(     2,          0,    0,    0,   622,     -1,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623, 0x1023,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   624,     -1,   3,   80,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   623,     -1,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   622,     -1,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   622,     -1,   3,    0,   0,    32,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_69[] = {
	CG_FRAME(     2,          0,   12,    0,   549,     -1,   1,    0,   0,     0,   0,     0, 153,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   550, 0x1021,   1,    0,   0,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   1,   81,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_70[] = {
	CG_FRAME(    15,          0,    0,    0,   882,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     1,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   883, 0x300d,   1,    0,   0,     0,   0,     0, 154,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   884,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
};

const Sint32 pl17_own_71[] = {
	CG_FRAME(     5,          0,    0,    0,   885,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   886, 0x1334,   1,    0,   0,     0,   0,     0, 158,    208,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   887,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   888,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_72[] = {
	CG_FRAME(     5,          0,    0,    1,   889,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   890,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   891,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   891,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_73[] = {
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x1023,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   534,     -1,   1,   82,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   535,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   535,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_74[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,   83,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_75[] = {
	CG_FRAME(     4,          0,    0,    0,   615,     -1,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616, 0x1024,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   617,     -1,  66,   84,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   618,     -1,  66,   84,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   619,     -1,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   620,     -1,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   621,     -1,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   621,     -1,  66,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_105[] = {
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_76[] = {
	CG_FRAME(     2,          0,   12,    0,   549,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   550, 0x1021,   1,    0,   0,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   1,   85,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_unused_00[] = {	/* nothing reaches it */
	0x00000000,
};

const Sint32 pl17_own_77[] = {
	CG_FRAME(     2,          0,    0,    1,   914,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   917, 0x1334,   1,   86,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   918,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   919,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_78[] = {
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0, 145,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565, 0x1024,   1,    0,   0,     0,   0,     0, 210,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,   1,   87,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,   87,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_82[] = {
	CG_FRAME(     2,          0,    0,    1,   914,     -1,   1,    0,   0,     0,   0,     0, 146,    136,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   915,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   916,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   917, 0x1334,   1,   88,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   918,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   919,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_83[] = {
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x1023,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   534,     -1,   1,  129,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   535,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   535,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_84[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,  130,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_106[] = {
	CG_FRAME(     2,          0,    0,    0,   665, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   665, 0x301c,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   666,     -1,   1,    0,   0,     0,   0,     0, 210,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   669,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   670,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   671,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_107[] = {
	CG_FRAME(     2,          0,    0,    0,   645, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   645, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   646,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   648,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   649,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   650,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   651,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_108[] = {
	CG_FRAME(     2,          0,    0,    0,   655, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,  103,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,   1,  103,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   659,     -1,   1,  103,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660,     -1,   1,  103,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl17_own_109[] = {
	CG_FRAME(     2,          0,    0,    0,   655, 0x302b,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655, 0x301c,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   657,     -1,   1,  104,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   658,     -1,   1,  104,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   659,     -1,   1,  104,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660,     -1,   1,  104,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 99: pl17_spaa (99 + atck_level) */
const Sint32 pl17_own_99[] = {
	CG_FRAME(     4,          0,    0,    0,   745, 0x3013,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,  114,   4,     0,   0,     0, 157,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,   1,  114,   0,     0,   0,     0, 146,    136,     0,      0,   20,     0 ),
	CG_FRAME(    16,          0,    0,    0,   752,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(    12,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
};

const Sint32 pl17_own_100[] = {
	CG_FRAME(     4,          0,    0,    0,   745, 0x3013,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,  115,   4,     0,   0,     0, 157,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,   1,  115,   0,     0,   0,     0, 146,    136,     0,      0,   20,     0 ),
	CG_FRAME(    16,          0,    0,    0,   752,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(    12,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
};

const Sint32 pl17_own_101[] = {
	CG_FRAME(     4,          0,    0,    0,   745, 0x3013,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,   1,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0, 126,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,  116,   4,     0,   0,     0, 157,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   752,     -1,   1,  116,   0,     0,   0,     0, 146,    136,     0,      0,   20,     0 ),
	CG_FRAME(    16,          0,    0,    0,   752,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   753,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,          0,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(    12,          0,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   757,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
};

/* own 86: pl17_spac */
const Sint32 pl17_own_86[] = {
	CG_FRAME(     6,          0,    0,    0,   863,     -1,   1,    0,   3,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   862,     -1,   1,    0,   3,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   861,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 *const pl17_shot_tbl[] = {
	pl17_shot_00, pl17_shot_00, pl17_shot_02, 0,
};

const Sint32 pl17_shot_00[] = {
	CG_FRAME(     2,          0,    0,    1,   144,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   145,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   146,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   147,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   148,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   149,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   150,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   151,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   152,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   153,     -1,   1,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_00 ),
};

const Sint32 pl17_shot_02[] = {
	CG_FRAME(     2,          0,    0,    1,   144,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   145,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   146,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   147,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   148,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   149,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   150,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   151,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   152,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   153,     -1,   1,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl17_shot_02 ),
};

const Sint32 *const pl17_ef_tbl[] = {
	pl17_ef_00, pl17_ef_00, pl17_ef_02, pl17_ef_03, pl17_ef_04, pl17_ef_05,
	pl17_ef_06, pl17_ef_07, pl17_ef_08, pl17_ef_09, pl17_ef_10, pl17_ef_11,
	pl17_ef_12, pl17_ef_13, pl17_ef_14, pl17_ef_15, pl17_ef_16, pl17_ef_17,
	pl17_ef_18, pl17_ef_19, pl17_ef_20, pl17_ef_20, pl17_ef_22, pl17_ef_23,
	pl17_ef_24, pl17_ef_25, pl17_ef_26, pl17_ef_27, pl17_ef_28, pl17_ef_29,
	pl17_ef_30, pl17_ef_31, pl17_ef_32, pl17_ef_22, pl17_ef_34, pl17_ef_35,
	pl17_ef_36, pl17_ef_37, pl17_ef_38, pl17_ef_39, pl17_ef_40, pl17_ef_41,
	pl17_ef_42, pl17_ef_43, pl17_ef_44, pl17_ef_45, pl17_ef_46, pl17_ef_47,
	pl17_ef_48, pl17_ef_49, pl17_ef_32, pl17_ef_51, 0,
};

const Sint32 pl17_ef_00[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_02[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_23[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_24[] = {
	CG_EF_FRAME(     4,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_25[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    87, 0x1050 ),
	CG_EF_FRAME(     2,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_20[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   154, 0x1051 ),
	CG_EF_FRAME(     2,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   171,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   172,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   174,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   175,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   176,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   177,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   178,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   179,     -1 ),
};

const Sint32 pl17_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   196,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   197,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   198,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   199,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   200,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   201,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   202,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   203,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   204,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   205,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   206,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   207,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   208,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   209,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   210,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   211,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   212,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   213,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   214,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_07[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   181,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   184,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   185,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   186,     -1 ),
	CG_NEXT( pl17_ef_07 ),
};

const Sint32 pl17_ef_08[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_10[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   101,     -1 ),
};

const Sint32 pl17_ef_11[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   110,     -1 ),
	CG_NEXT( pl17_ef_11 ),
};

const Sint32 pl17_ef_12[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   111,     -1 ),
};

const Sint32 pl17_ef_13[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   112,     -1 ),
};

const Sint32 pl17_ef_14[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   113,     -1 ),
};

const Sint32 pl17_ef_15[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
};

const Sint32 pl17_ef_16[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_17[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_18[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_19[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   215,     -1 ),
};

const Sint32 pl17_ef_34[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   216,     -1 ),
};

const Sint32 pl17_ef_35[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   217,     -1 ),
};

const Sint32 pl17_ef_36[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   218,     -1 ),
};

const Sint32 pl17_ef_37[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   219,     -1 ),
};

const Sint32 pl17_ef_38[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   220,     -1 ),
};

const Sint32 pl17_ef_39[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   221,     -1 ),
};

const Sint32 pl17_ef_40[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   222,     -1 ),
};

const Sint32 pl17_ef_41[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   223,     -1 ),
};

const Sint32 pl17_ef_42[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   224,     -1 ),
};

const Sint32 pl17_ef_43[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   225,     -1 ),
};

const Sint32 pl17_ef_44[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   226,     -1 ),
};

const Sint32 pl17_ef_45[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   227,     -1 ),
};

const Sint32 pl17_ef_46[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   228,     -1 ),
};

const Sint32 pl17_ef_47[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   229,     -1 ),
};

const Sint32 pl17_ef_48[] = {
	CG_EF_FRAME(     3,          0,    0,    1,   230,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    1,   231,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    1,   232,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    1,   233,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    1,   234,     -1 ),
	CG_EF_FRAME(     3,          0,    1,    1,   235,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    1,   236,     -1 ),
	CG_EF_FRAME(    16,  FRAME_END,    1,    0,   237,     -1 ),
};

const Sint32 pl17_ef_49[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   238,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   239,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   240,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   241,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   242,     -1 ),
};

const Sint32 pl17_ef_49_loop[] = {
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   243,     -1 ),
	CG_NEXT( pl17_ef_49_loop ),
};

const Sint32 pl17_ef_26[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    45, 0x1050 ),
	CG_EF_FRAME(     4,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_27[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl17_ef_28[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   830,     -1 ),
};

const Sint32 pl17_ef_29[] = {
	CG_EF_FRAME(    16,          0,    0,    0,   831,     -1 ),
};

const Sint32 pl17_ef_30[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   832,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   832,     -1 ),
};

const Sint32 pl17_ef_31[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   833,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   833,     -1 ),
};

const Sint32 pl17_ef_32[] = {
	CG_EF_FRAME(     7,          0,    0,    0,   831,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   831,     -1 ),
};

const Sint32 pl17_ef_51[] = {
	CG_EF_FRAME(    11,          0,    0,    0,   831,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   831,     -1 ),
};
