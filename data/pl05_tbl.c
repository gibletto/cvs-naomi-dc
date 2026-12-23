/* Dhalsim (fighter 05): the animations, PL05_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl05_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl05_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl05.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. Those after them are not
                             read.
   pl05_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl05_shot_NN, pl05_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl05_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl05_hit.c)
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

extern const Sint32 pl05_nml_00[], pl05_nml_01[], pl05_nml_02[], pl05_nml_03[], pl05_nml_04[], pl05_nml_05[],
	pl05_nml_06[], pl05_nml_06_loop[], pl05_nml_07[], pl05_nml_08[], pl05_nml_09[], pl05_nml_09_loop[],
	pl05_nml_10[], pl05_nml_11[], pl05_nml_12[], pl05_nml_12_loop[], pl05_nml_13[], pl05_nml_14[],
	pl05_nml_15[], pl05_nml_15_loop[], pl05_nml_16[], pl05_nml_16_loop[], pl05_nml_17[], pl05_nml_17_loop[],
	pl05_nml_18[], pl05_nml_51[], pl05_nml_19[], pl05_nml_19_loop[], pl05_nml_20[], pl05_nml_20_loop[],
	pl05_unused_00[], pl05_nml_32[], pl05_nml_34[], pl05_nml_37[], pl05_nml_37_loop[], pl05_nml_38[],
	pl05_nml_33[], pl05_nml_33_loop[], pl05_nml_35[], pl05_nml_21[], pl05_nml_22[], pl05_nml_23[],
	pl05_nml_23_loop[], pl05_nml_24[], pl05_nml_25[], pl05_nml_26[], pl05_nml_26_loop[], pl05_nml_27[],
	pl05_nml_28[], pl05_nml_29[], pl05_nml_29_loop[], pl05_nml_66[], pl05_dm_31[], pl05_nml_30[],
	pl05_nml_31[], pl05_nml_36[], pl05_nml_36_loop[], pl05_nml_64[], pl05_nml_64_loop[], pl05_nml_44[],
	pl05_nml_44_loop[], pl05_nml_45[], pl05_nml_45_loop[], pl05_nml_46[], pl05_nml_46_loop[], pl05_nml_48[],
	pl05_nml_48_loop[], pl05_nml_47[], pl05_nml_42[], pl05_nml_78[], pl05_nml_39[], pl05_nml_39_loop[],
	pl05_nml_40[], pl05_dm_00[], pl05_dm_01[], pl05_dm_01_loop[], pl05_dm_02[], pl05_dm_02_loop[],
	pl05_dm_03[], pl05_dm_03_loop[], pl05_dm_04[], pl05_dm_04_loop[], pl05_dm_05[], pl05_dm_05_loop[],
	pl05_dm_06[], pl05_dm_06_loop[], pl05_dm_07[], pl05_dm_07_loop[], pl05_dm_08[], pl05_dm_08_loop[],
	pl05_dm_09[], pl05_dm_09_loop[], pl05_dm_34[], pl05_dm_19[], pl05_dm_19_loop[], pl05_dm_20[], pl05_dm_21[],
	pl05_dm_22[], pl05_dm_27[], pl05_dm_32[], pl05_dm_33[], pl05_dm_33_loop[], pl05_nml_52[], pl05_dm_44[],
	pl05_dm_45[], pl05_dm_45_loop[], pl05_dm_23[], pl05_dm_23_loop[], pl05_dm_46[], pl05_dm_36[], pl05_dm_37[],
	pl05_dm_39[], pl05_dm_41[], pl05_dm_42[], pl05_dm_24[], pl05_dm_24_loop[], pl05_dm_26[], pl05_dm_25[],
	pl05_dm_25_loop[], pl05_dm_47[], pl05_dm_47_loop[], pl05_dm_48[], pl05_dm_48_loop[], pl05_atck_01[],
	pl05_atck_34[], pl05_atck_03[], pl05_atck_05[], pl05_atck_35[], pl05_atck_07[], pl05_atck_20[],
	pl05_atck_36[], pl05_atck_21[], pl05_atck_10[], pl05_atck_43[], pl05_atck_24[], pl05_atck_12[],
	pl05_atck_12_loop[], pl05_atck_16[], pl05_atck_16_loop[], pl05_atck_13[], pl05_atck_13_loop[],
	pl05_atck_14[], pl05_atck_14_loop[], pl05_atck_38[], pl05_atck_38_loop[], pl05_atck_15[],
	pl05_atck_15_loop[], pl05_atck_30[], pl05_atck_30_loop[], pl05_atck_39[], pl05_atck_39_loop[],
	pl05_atck_31[], pl05_atck_31_loop[], pl05_atck_32[], pl05_atck_32_loop[], pl05_atck_40[],
	pl05_atck_40_loop[], pl05_atck_33[], pl05_atck_33_loop[], pl05_atck_00[], pl05_atck_41[], pl05_atck_02[],
	pl05_atck_04[], pl05_atck_06[], pl05_atck_29[], pl05_atck_08[], pl05_atck_42[], pl05_atck_09[],
	pl05_atck_44[], pl05_atck_44_loop[], pl05_atck_45[], pl05_atck_45_loop[], pl05_atck_46[],
	pl05_atck_46_loop[], pl05_atck_47[], pl05_atck_47_loop[], pl05_atck_48[], pl05_atck_48_loop[],
	pl05_atck_49[], pl05_atck_49_loop[], pl05_atck_50[], pl05_atck_50_loop[], pl05_atck_51[],
	pl05_atck_51_loop[], pl05_atck_52[], pl05_atck_52_loop[], pl05_atck_53[], pl05_atck_53_loop[],
	pl05_atck_54[], pl05_atck_54_loop[], pl05_atck_55[], pl05_atck_55_loop[], pl05_atck_22[],
	pl05_atck_22_loop[], pl05_atck_27[], pl05_atck_27_loop[], pl05_atck_37[], pl05_atck_37_loop[],
	pl05_atck_58[], pl05_atck_58_loop[], pl05_atck_11[], pl05_atck_11_loop[], pl05_atck_28[],
	pl05_atck_28_loop[], pl05_own_24[], pl05_own_24_loop[], pl05_atck_25[], pl05_atck_25_loop[],
	pl05_atck_56[], pl05_atck_56_loop[], pl05_atck_26[], pl05_atck_26_loop[], pl05_atck_57[],
	pl05_atck_57_loop[], pl05_own_07[], pl05_own_07_loop[], pl05_own_08[], pl05_own_08_loop[], pl05_own_11[],
	pl05_own_11_loop[], pl05_own_14[], pl05_own_14_loop[], pl05_own_15[], pl05_own_15_loop[], pl05_own_17[],
	pl05_own_17_loop[], pl05_own_18[], pl05_own_19[], pl05_own_19_loop[], pl05_own_21[], pl05_own_21_loop[],
	pl05_own_42[], pl05_own_42_loop[], pl05_own_43[], pl05_own_43_loop[], pl05_nml_54[], pl05_nml_55[],
	pl05_nml_56[], pl05_own_03[], pl05_own_04[], pl05_own_04_loop[], pl05_own_05[], pl05_own_05_loop[],
	pl05_own_06[], pl05_own_06_loop[], pl05_nml_81[], pl05_nml_81_loop[], pl05_nml_77[], pl05_nml_77_loop[],
	pl05_own_02[], pl05_own_02_loop[], pl05_own_22[], pl05_own_22_loop[], pl05_own_23[], pl05_own_23_loop[],
	pl05_own_25[], pl05_own_25_loop[], pl05_own_26[], pl05_own_26_loop[], pl05_own_27[], pl05_own_27_loop[],
	pl05_own_28[], pl05_own_28_loop[], pl05_own_39[], pl05_own_39_loop[], pl05_own_40[], pl05_own_40_loop[],
	pl05_own_41[], pl05_own_41_loop[], pl05_own_30[], pl05_own_30_loop[], pl05_own_32[], pl05_own_32_loop[],
	pl05_own_33[], pl05_own_33_loop[], pl05_own_34[], pl05_own_34_loop[], pl05_own_31[], pl05_own_31_loop[],
	pl05_atck_59[], pl05_atck_60[], pl05_atck_60_loop[], pl05_own_09[], pl05_own_09_loop[], pl05_own_10[],
	pl05_own_10_loop[], pl05_own_35[], pl05_own_35_loop[], pl05_own_36[], pl05_own_36_loop[], pl05_own_37[],
	pl05_own_37_loop[], pl05_own_38[], pl05_own_38_loop[], pl05_grp07_00[], pl05_grp07_25[], pl05_grp07_03[],
	pl05_grp07_12[], pl05_grp07_12_loop[], pl05_ef_00[], pl05_own_58[], pl05_ef_01[], pl05_ef_05[],
	pl05_ef_06[], pl05_ef_07[], pl05_ef_08[], pl05_ef_09[], pl05_ef_10[], pl05_ef_10_loop[], pl05_shot_17[],
	pl05_shot_17_loop[], pl05_shot_13[], pl05_shot_13_loop[], pl05_own_54[], pl05_own_54_loop[], pl05_own_57[],
	pl05_own_45[], pl05_own_45_loop[], pl05_own_46[], pl05_own_46_loop[], pl05_own_47[], pl05_own_48[],
	pl05_own_48_loop[], pl05_own_49[], pl05_own_49_loop[], pl05_own_50[], pl05_own_51[], pl05_own_51_loop[],
	pl05_own_52[], pl05_own_52_loop[], pl05_own_53[], pl05_ef_02[], pl05_ef_02_loop[], pl05_ef_03[];
extern const Sint32 *const pl05_unk_04[], *const pl05_nml_tbl[], *const pl05_atck_tbl[],
	*const pl05_grp07_tbl[], *const pl05_own_tbl[], *const pl05_dm_tbl[], *const pl05_ef_tbl[],
	*const pl05_shot_tbl[];
extern const Sint32 *const *const pl05_grp_tbl[];
extern const void *const pl05_char_head[];

const void *const pl05_char_head[] = {
	pl05_grp_tbl, pl05_unk_04, pl05_shot_tbl, pl05_ef_tbl,
};

const Sint32 *const pl05_unk_04[] = {
	pl05_nml_54, pl05_nml_56, pl05_own_03, pl05_own_04, pl05_own_06, 0,
};

const Sint32 *const *const pl05_grp_tbl[] = {
	pl05_nml_tbl, pl05_dm_tbl, pl05_own_tbl, pl05_atck_tbl, pl05_nml_tbl, pl05_dm_tbl,
	pl05_own_tbl, pl05_grp07_tbl, pl05_nml_tbl, pl05_dm_tbl, pl05_own_tbl, pl05_atck_tbl,
};

const Sint32 *const pl05_nml_tbl[] = {
	pl05_nml_00, pl05_nml_01, pl05_nml_02, pl05_nml_03, pl05_nml_04, pl05_nml_05,
	pl05_nml_06, pl05_nml_07, pl05_nml_08, pl05_nml_09, pl05_nml_10, pl05_nml_11,
	pl05_nml_12, pl05_nml_13, pl05_nml_14, pl05_nml_15, pl05_nml_16, pl05_nml_17,
	pl05_nml_18, pl05_nml_19, pl05_nml_20, pl05_nml_21, pl05_nml_22, pl05_nml_23,
	pl05_nml_24, pl05_nml_25, pl05_nml_26, pl05_nml_27, pl05_nml_28, pl05_nml_29,
	pl05_nml_30, pl05_nml_31, pl05_nml_32, pl05_nml_33, pl05_nml_34, pl05_nml_35,
	pl05_nml_36, pl05_nml_37, pl05_nml_38, pl05_nml_39, pl05_nml_40, pl05_nml_02,
	pl05_nml_42, pl05_nml_42, pl05_nml_44, pl05_nml_45, pl05_nml_46, pl05_nml_47,
	pl05_nml_48, pl05_nml_44, pl05_nml_00, pl05_nml_51, pl05_nml_52, pl05_nml_52,
	pl05_nml_54, pl05_nml_55, pl05_nml_56, pl05_nml_56, pl05_nml_55, pl05_nml_55,
	pl05_nml_00, pl05_nml_00, pl05_nml_00, pl05_nml_00, pl05_nml_64, pl05_nml_32,
	pl05_nml_66, pl05_nml_51, pl05_nml_36, pl05_nml_44, pl05_nml_45, pl05_nml_46,
	pl05_nml_48, pl05_nml_47, pl05_nml_42, pl05_nml_42, pl05_nml_00, pl05_nml_77,
	pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_81, pl05_nml_78, pl05_nml_78,
	pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78,
	pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78, pl05_nml_78,
	pl05_nml_78, pl05_nml_78, 0,
};

const Sint32 *const pl05_atck_tbl[] = {
	pl05_atck_00, pl05_atck_01, pl05_atck_02, pl05_atck_03, pl05_atck_04, pl05_atck_05,
	pl05_atck_06, pl05_atck_07, pl05_atck_08, pl05_atck_09, pl05_atck_10, pl05_atck_11,
	pl05_atck_12, pl05_atck_13, pl05_atck_14, pl05_atck_15, pl05_atck_16, pl05_atck_13,
	pl05_atck_14, pl05_atck_15, pl05_atck_20, pl05_atck_21, pl05_atck_22, pl05_atck_11,
	pl05_atck_24, pl05_atck_25, pl05_atck_26, pl05_atck_27, pl05_atck_28, pl05_atck_29,
	pl05_atck_30, pl05_atck_31, pl05_atck_32, pl05_atck_33, pl05_atck_34, pl05_atck_35,
	pl05_atck_36, pl05_atck_37, pl05_atck_38, pl05_atck_39, pl05_atck_40, pl05_atck_41,
	pl05_atck_42, pl05_atck_43, pl05_atck_44, pl05_atck_45, pl05_atck_46, pl05_atck_47,
	pl05_atck_48, pl05_atck_49, pl05_atck_50, pl05_atck_51, pl05_atck_52, pl05_atck_53,
	pl05_atck_54, pl05_atck_55, pl05_atck_56, pl05_atck_57, pl05_atck_58, pl05_atck_59,
	pl05_atck_60, pl05_atck_00, 0,
};

const Sint32 *const pl05_grp07_tbl[] = {
	pl05_grp07_00, pl05_atck_34, pl05_atck_03, pl05_grp07_03, pl05_atck_35, pl05_atck_07,
	pl05_atck_20, pl05_atck_36, pl05_atck_21, pl05_atck_22, pl05_atck_37, pl05_atck_11,
	pl05_grp07_12, pl05_atck_16, pl05_atck_13, pl05_atck_14, pl05_atck_38, pl05_atck_15,
	pl05_grp07_12, pl05_atck_39, pl05_atck_31, pl05_atck_32, pl05_atck_40, pl05_atck_33,
	pl05_atck_41, pl05_grp07_25, pl05_atck_06, pl05_atck_29, pl05_atck_08, pl05_atck_42,
	pl05_atck_09, pl05_atck_10, pl05_atck_43, pl05_atck_24, pl05_atck_44, pl05_atck_45,
	pl05_atck_46, pl05_atck_47, pl05_atck_48, pl05_atck_49, pl05_atck_50, pl05_atck_51,
	pl05_atck_52, pl05_atck_53, pl05_atck_54, pl05_atck_55, pl05_atck_25, pl05_atck_56,
	pl05_atck_26, pl05_atck_57, pl05_atck_27, pl05_atck_58, pl05_atck_28, pl05_atck_59,
	pl05_atck_60, pl05_atck_00, 0,
};

const Sint32 *const pl05_own_tbl[] = {
	pl05_nml_54, pl05_nml_56, pl05_own_02, pl05_own_03, pl05_own_04, pl05_own_05,
	pl05_own_06, pl05_own_07, pl05_own_08, pl05_own_09, pl05_own_10, pl05_own_11,
	pl05_own_11, pl05_own_11, pl05_own_14, pl05_own_15, pl05_own_15, pl05_own_17,
	pl05_own_18, pl05_own_19, pl05_own_19, pl05_own_21, pl05_own_22, pl05_own_23,
	pl05_own_24, pl05_own_25, pl05_own_26, pl05_own_27, pl05_own_28, pl05_nml_00,
	pl05_own_30, pl05_own_31, pl05_own_32, pl05_own_33, pl05_own_34, pl05_own_35,
	pl05_own_36, pl05_own_37, pl05_own_38, pl05_own_39, pl05_own_40, pl05_own_41,
	pl05_own_42, pl05_own_43, pl05_nml_17, pl05_own_45, pl05_own_46, pl05_own_47,
	pl05_own_48, pl05_own_49, pl05_own_50, pl05_own_51, pl05_own_52, pl05_own_53,
	pl05_own_54, pl05_own_54, pl05_own_54, pl05_own_57, pl05_own_58, 0,
};

const Sint32 *const pl05_dm_tbl[] = {
	pl05_dm_00, pl05_dm_01, pl05_dm_02, pl05_dm_03, pl05_dm_04, pl05_dm_05,
	pl05_dm_06, pl05_dm_07, pl05_dm_08, pl05_dm_09, pl05_nml_21, pl05_nml_22,
	pl05_nml_23, pl05_nml_24, pl05_nml_25, pl05_nml_26, pl05_nml_27, pl05_nml_28,
	pl05_nml_29, pl05_dm_19, pl05_dm_20, pl05_dm_21, pl05_dm_22, pl05_dm_23,
	pl05_dm_24, pl05_dm_25, pl05_dm_26, pl05_dm_27, pl05_dm_19, pl05_dm_21,
	pl05_nml_66, pl05_dm_31, pl05_dm_32, pl05_dm_33, pl05_dm_34, pl05_nml_00,
	pl05_dm_36, pl05_dm_37, pl05_dm_37, pl05_dm_39, pl05_dm_39, pl05_dm_41,
	pl05_dm_42, pl05_nml_52, pl05_dm_44, pl05_dm_45, pl05_dm_46, pl05_dm_47,
	pl05_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl05_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set */
const Sint32 pl05_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0, 146,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   210,     -1,   1,    0,   2,     0,   0,     0, 153,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   211,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   212,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   213,     -1,   1,    0,   2,     0,   0,     0, 146,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0, 153,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   215,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   216,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl05_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0, 160,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl05_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   2,     0,   0,     0,   7,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   2,     0,   0,     0,   7,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   227,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl05_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   2,     0,   0,     0,  99,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   232,     -1,   1,    0,   2,     0,   0,     0,  99,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   234,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   235,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl05_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   219,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   218,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl05_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   217,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   218,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl05_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   249,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   250,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   209,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl05_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   252,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   253,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   219,     -1,   2,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl05_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   217,     -1,   1,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033; own 44: pl05_sp33 */
const Sint32 pl05_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   1,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   218,     -1,   1,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl05_nml_18[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   239,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   239,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl05_nml_51[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl05_nml_19[] = {
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl05_nml_20[] = {
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_20_loop ),
};

const Sint32 pl05_unused_00[] = {	/* nothing reaches it */
	0x01000002,
	0xffff0117,
	0x00020001,
	0x70000000,
	0x00000000,
};

/* nml 32: read19, pl_fdash_set; nml 65: pl05_catch_x_step */
const Sint32 pl05_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   275,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl05_catch_x1, pl05_catch1 */
const Sint32 pl05_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl05_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   280, 0x133b,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_37_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   281,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   282,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   283,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   280,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_37_loop ),
};

/* nml 38: pl05_roll1, pl_dash_ism1 */
const Sint32 pl05_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,   279, 0x1337,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl05_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_33_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   287,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_33_loop ),
};

/* nml 35: pl05_catch_x1, pl05_catch1 */
const Sint32 pl05_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   279,     -1,   1,    0,   2,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl05_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   263,     -1,   1,    0,   2,     0,   0,     1,   0,     54,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl05_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   264,     -1,   1,    0,   2,     0,   0,     1, 146,     54,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   264,     -1,   1,    0,   2,     0,   0,     1, 153,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl05_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   264,     -1,   1,    0,   2,     0,   0,     1,   0,     54,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   263,     -1,   1,    0,   2,     0,   0,     1,   0,     54,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   263,     -1,   1,    0,   2,     0,   0,     1,   0,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl05_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   2,    0,   2,     0,   0,     2,   0,     54,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl05_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   270,     -1,   2,    0,   2,     0,   0,     2, 160,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl05_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   270,     -1,   2,    0,   2,     0,   0,     2,   0,     54,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   2,    0,   2,     0,   0,     2,   0,     54,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   269,     -1,   2,    0,   2,     0,   0,     2,   0,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_26_loop ),
};

const Sint32 pl05_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   3,    0,   2,     0,   0,     3,   0,     54,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   357,     -1,   3,    0,   2,     0,   0,     3,   0,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl05_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   357,     -1,   3,    0,   2,     0,   0,     3,   0,     54,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   3,    0,   2,     0,   0,     3,   0,     54,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   356,     -1,   3,    0,   2,     0,   0,     3,   0,     54,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_29_loop ),
};

const Sint32 pl05_nml_66[] = {
	CG_FRAME(     3,          0,    0,    0,   307,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   310,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_66 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl05_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   307,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_31 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl05_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,   308,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   309,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  12,    0,   2,     0,   0,     0, 168,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1,  12,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   314,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   315,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   315,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

/* nml 31: pl_dm46 */
const Sint32 pl05_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   307,     -1,   5,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_31 ),
};

/* nml 36: pl05_app_int */
const Sint32 pl05_nml_36[] = {
	CG_FRAME(    12,          0,    0,    0,   332,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   333, 0xf001,   1,    0,   2,     0,   0,     0, 145,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   334,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   335,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   336,     -1,   1,    0,  36,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   337,     -1,   1,    0,   2,     0,   0,     0, 146,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,   1,    0,   2,     0,   0,     0, 153,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_36_loop ),
};

/* nml 64: pl05_app_int */
const Sint32 pl05_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   362, 0xf000,   1,    0,   2,     0,   0,     0, 161,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   366,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   367,     -1,   1,    0,   2,     0,   0,     0, 145,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   368,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   369,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   370,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   371,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_64_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   372,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_64_loop ),
};

/* nml 44: type0_win (44 + type), type1_win (44 + type) */
const Sint32 pl05_nml_44[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237, 0x3012,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   3,    0,  23,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   339,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   340,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_44_loop ),
};

const Sint32 pl05_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338, 0x3012,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330,     -1,   1,    0,  24,     0,   0,     0, 145,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    1,   331,     -1,   1,    0,   2,     0,   0,     0, 160,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_45_loop ),
};

const Sint32 pl05_nml_46[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238, 0x3013,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   3,    0,  23,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_46_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   341,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   342,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_46_loop ),
};

const Sint32 pl05_nml_48[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   3,    0,  37,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_48_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   339,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   340,     -1,   3,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_48_loop ),
};

const Sint32 pl05_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   343, 0x3013,   1,    0,   2,     0,   0,     0, 136,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   1,    0,   2,     0,   0,     0, 153,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   2,     0,   0,     0, 136,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   2,     0,   0,     0, 153,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   348,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   344,     -1,   1,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_47 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl05_nml_42[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   588,     -1,   1,    0,   2,     0,   0,     0, 160,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_42 ),
};

const Sint32 pl05_nml_78[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   209,     -1,   6,    0,   2,     0,   0,     0,   0,     78,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_78 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl05_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   304,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   305,     -1,   1,    0,   2,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   306,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl05_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   304,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_00 ),
};

const Sint32 pl05_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   557,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   558,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   559,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   560,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   561,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   562,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   563,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   564,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   594,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   595,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   596,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   597,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   573,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   574,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   575,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   576,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   577,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   578,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   579,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   580,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   581,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   582,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   582,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   571,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   569,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   570,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   570,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_00 ),
};

const Sint32 pl05_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   556,     -1,  45,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  46,    0,   2,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  45,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_01_loop ),
};

const Sint32 pl05_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,  46,    0,   2,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   558,     -1,  47,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557,     -1,  46,    0,   2,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  45,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl05_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   558,     -1,  47,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   559,     -1,  47,    0,   2,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   558,     -1,  47,    0,   2,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   557,     -1,  46,    0,   2,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl05_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  45,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_03_loop ),
};

const Sint32 pl05_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   560,     -1,  48,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,  49,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   560,     -1,  48,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_04_loop ),
};

const Sint32 pl05_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   561,     -1,  49,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   562,     -1,  50,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,  49,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   560,     -1,  48,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl05_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   562,     -1,  50,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   563,     -1,  50,    0,   2,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   562,     -1,  50,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,  49,    0,   2,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl05_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   560,     -1,  48,    0,   2,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl05_dm_06_loop ),
};

const Sint32 pl05_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   565,     -1,  51,    0,   2,     0,   0,     0,   0,     30,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  52,    0,   2,     0,   0,     0,   0,     30,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   565,     -1,  51,    0,   2,     0,   0,     0,   0,     30,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_07_loop ),
};

const Sint32 pl05_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   566,     -1,  52,    0,   2,     0,   0,     0,   0,     30,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,  53,    0,   2,     0,   0,     0,   0,     30,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,  52,    0,   2,     0,   0,     0,   0,     30,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   565,     -1,  51,    0,   2,     0,   0,     0,   0,     30,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_08_loop ),
};

const Sint32 pl05_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   567,     -1,  53,    0,   2,     0,   0,     0,   0,     30,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   568,     -1,  53,    0,   2,     0,   0,     0,   0,     30,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,  53,    0,   2,     0,   0,     0,   0,     30,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566,     -1,  52,    0,   2,     0,   0,     0,   0,     30,     0,      9,    0,     0 ),
};

const Sint32 pl05_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   565,     -1,  51,    0,   2,     0,   0,     0,   0,     30,     0,      8,    0,     0 ),
	CG_NEXT( pl05_dm_09_loop ),
};

const Sint32 pl05_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   562,     -1,  50,    0,   2,     0,   0,     0,   0,     30,     0,      6,    0,     0 ),
};

const Sint32 pl05_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   574,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     14,    0,     0 ),
};

const Sint32 pl05_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   575,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     15,    0,     0 ),
	CG_NEXT( pl05_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl05_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   578,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   579,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl05_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   580,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl05_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   8,    0,   2,     0,   0,    -1,   0,     30,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl05_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   582,     -1,   8,    0,   2,     0,   0,    -1, 160,     30,     0,     12,    0,     0 ),
	CG_NEXT( pl05_dm_27 ),
};

const Sint32 pl05_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   564,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   562,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   594,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   594,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   595,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   596,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl05_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   4,    0,   2,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl05_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl05_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   318,     -1,   1,    0,   2,     0,   0,     0,   9,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   319,     -1,   1,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   320,     -1,   1,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   321,     -1,   1,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   322,     -1,   1,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl05_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   324,     -1,   2,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   325,     -1,   2,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   326,     -1,   2,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   327,     -1,   2,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   328,     -1,   2,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   329,     -1,   2,    0,   2,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   358,     -1,   3,    0,  31,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   360,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_45_loop ),
};

const Sint32 pl05_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   571,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_23_loop ),
};

const Sint32 pl05_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   570,     -1,   8,    0,   2,     0,   0,    -1,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   569,     -1,   8,    0,   2,     0,   0,    -1,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl05_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   573,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     13,    0,     0 ),
};

const Sint32 pl05_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   574,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     14,    0,     0 ),
};

const Sint32 pl05_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   575,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     15,    0,     0 ),
};

const Sint32 pl05_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   576,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     16,    0,     0 ),
};

const Sint32 pl05_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   577,     -1,   4,    0,   2,     0,   0,     0,   0,     30,     0,     17,    0,     0 ),
	CG_NEXT( pl05_dm_42 ),
};

const Sint32 pl05_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   574,     -1,   7,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   242,     -1,   7,    0,   0,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl05_dm_26[] = {
	CG_FRAME(    10,          0,    0,    0,   588,     -1,   1,    0,   2,     0,   0,     0, 146,     30,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   589,     -1,   1,    0,   2,     0,   0,     0, 154,     30,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   590,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   591,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   592,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   593,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl05_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   259,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl05_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   556,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   598,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   599,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   600,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   601,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   602, 0x1340,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   603,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   604,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   605,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   606, 0x1333,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   607,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   608,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   609,     -1,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   259,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl05_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   556,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   598,     -1,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   599,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   600,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   601,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   602, 0x1340,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   603,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   604,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   605,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   606, 0x1333,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   607,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   608,     -1,   6,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   609,     -1,   6,    0,   2,     0,   0,     0, 160,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_dm_48_loop ),
};

const Sint32 pl05_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  96,    0,   0,     0,   0,     0, 107,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388, 0x1120,  96,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  96,   11,  38,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,  96,   11,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  96,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387,     -1,  96,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   387,     -1,  96,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_34[] = {
	CG_FRAME(     1,          0,    0,    0,   443,     -1,   1,    0,   0,     0,   0,     0, 114,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   445,     -1,  55,    0,   0,     0,   0,     0,   5,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,  55,    0,   4,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448, 0x1221,  56,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,  57,   12,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   448,     -1,  56,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  56,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  55,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   443,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   445,     -1,  55,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  55,    0,   5,     0,   0,     0,   4,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,  56,    0,   0,     0,   0,     0, 117,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391, 0x1221,  58,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   391,     -1,  58,   13,  21,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,  56,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,  56,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1,  55,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   443,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   6,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397, 0x1123,  59,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  60,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  60,   14,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  59,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  59,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_35[] = {
	CG_FRAME(     1,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    2,    0,   451,     -1,   1,    0,   0,     0,   0,     0,   5,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   452,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   454, 0x1224,  62,    0,   4,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   453,     -1,  61,   15,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  62,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  62,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   452,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   451,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   394,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_07[] = {
	CG_FRAME(     1,          0,    0,    0,   399,     -1,   1,    0,   0,     0,   0,     0, 154,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   400,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   401,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404, 0x1224,  64,    0,   5,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  63,   16,  21,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   405,     -1,  64,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  64,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  66,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465, 0x1120,  66,    0,   3,     0,   0,     0, 160,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,  67,   17,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   462,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_36[] = {
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  66,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  66,    0,   4,     0,   0,     0, 160,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,  67,   18,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   462,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_21[] = {
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  66,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465, 0x1221,  66,    0,   5,     0,   0,     0, 160,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,  67,   19,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   465,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   466,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  66,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   412, 0x1123,   2,    0,   3,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  23,   47,   0,     0,   0,     0, 126,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  23,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_43[] = {
	CG_FRAME(     4,          0,    0,    0,   411,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   2,    0,   4,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  23,   48,   0,     0,   0,     0, 126,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,  23,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412, 0x1224,   2,    0,   5,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  23,   49,   0,     0,   0,     0, 126,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,  23,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   414,     -1,  23,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

/* atck 12: pl05_jatck_set */
const Sint32 pl05_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   419, 0x1120,  25,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   417,     -1,  26,   23,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  25,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  25,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_12_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_12_loop ),
};

/* atck 16: pl05_jatck_set */
const Sint32 pl05_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460, 0x1120,  34,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   458,     -1,  35,   24,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  34,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  34,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_16_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_16_loop ),
};

/* atck 13: pl05_jatck_set; atck 17: pl05_jatck_set */
const Sint32 pl05_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422, 0x1221,  28,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  29,   25,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  28,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,  28,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_13_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_13_loop ),
};

/* atck 14: pl05_jatck_set; atck 18: pl05_jatck_set */
const Sint32 pl05_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  30,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425, 0x1123,  31,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  31,   26,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  31,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_14_loop ),
};

const Sint32 pl05_atck_38[] = {
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427,     -1,  30,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  32,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   425,     -1,  32,   27,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  32,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_38_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_38_loop ),
};

/* atck 15: pl05_jatck_set; atck 19: pl05_jatck_set */
const Sint32 pl05_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  24,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432, 0x1224,  33,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,  33,   28,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  33,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,  24,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,  24,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_15_loop ),
};

const Sint32 pl05_atck_30[] = {
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   419,     -1,  25,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   417,     -1,  27,   29,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  25,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  25,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_30_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_30_loop ),
};

const Sint32 pl05_atck_39[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460,     -1,  34,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   458,     -1,  35,   30,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  34,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460,     -1,  34,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_39_loop ),
};

const Sint32 pl05_atck_31[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  36,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,  37,   31,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,  36,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,  36,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_31_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_31_loop ),
};

const Sint32 pl05_atck_32[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,  30,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  31,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  31,   32,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  31,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_32_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_32_loop ),
};

const Sint32 pl05_atck_40[] = {
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   427,     -1,  30,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  32,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   425,     -1,  32,   33,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,  32,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,  30,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_40_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_40_loop ),
};

const Sint32 pl05_atck_33[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  24,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  33,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,  33,   34,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  33,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,  24,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   433,     -1,  24,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_33_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_33_loop ),
};

const Sint32 pl05_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   373, 0x1120,   1,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,  91,   35,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,  19,   36,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  19,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   374,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_41[] = {
	CG_FRAME(     2,          0,    0,    0,   437, 0x1120,   1,    0,  19,     0,   0,     0, 108,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,  19,   37,   4,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   439,     -1,  65,   38,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,  65,   38,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   472, 0x1221,  92,    0,  21,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   377,     -1,  19,   39,   5,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   378,     -1,  19,   40,   0,     0,   0,     0, 146,    126,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   379,     -1,  19,    0,   2,     0,   0,     0, 154,    126,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   6,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1123,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  20,   41,  38,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  20,   41,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   441,     -1,   1,    0,   0,     0,   0,     0,   6,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442, 0x1224,   1,    0,   4,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,  21,   42,  38,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   405,     -1,  21,   42,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  77,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  77,    0,  33,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x1224,  77,    0,   5,     0,   0,     0,   4,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  77,   43,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  77,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,  77,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  77,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_08[] = {
	CG_FRAME(     4,          0,    0,    0,   408, 0x1120,   2,    0,   3,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  68,   44,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  68,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_42[] = {
	CG_FRAME(     5,          0,    0,    0,   408, 0x1120,   2,    0,   4,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  68,   45,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  68,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_09[] = {
	CG_FRAME(     4,          0,    0,    0,   408, 0x1221,   2,    0,   5,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  68,   46,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  68,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   408,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

/* atck 44: pl05_jatck_set */
const Sint32 pl05_atck_44[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x1120,  86,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   419,     -1,  86,   50,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_44_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_44_loop ),
};

/* atck 45: pl05_jatck_set */
const Sint32 pl05_atck_45[] = {
	CG_FRAME(     3,          0,    0,    0,   456,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   457, 0x1120,  86,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   460,     -1,  38,   51,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_45_loop ),
};

/* atck 46: pl05_jatck_set */
const Sint32 pl05_atck_46[] = {
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x1120,  86,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   422,     -1,  39,   52,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_46_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_46_loop ),
};

/* atck 47: pl05_jatck_set */
const Sint32 pl05_atck_47[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424, 0x1120,  86,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   427,     -1,  40,   53,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_47_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_47_loop ),
};

const Sint32 pl05_atck_48[] = {
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   424,     -1,  86,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427, 0x1120,  40,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,  40,   54,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_48_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_48_loop ),
};

/* atck 49: pl05_jatck_set */
const Sint32 pl05_atck_49[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431, 0x1120,  86,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,  41,   55,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_49_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_49_loop ),
};

const Sint32 pl05_atck_50[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x1120,  86,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   419,     -1,  86,   56,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_50_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_50_loop ),
};

const Sint32 pl05_atck_51[] = {
	CG_FRAME(     3,          0,    0,    0,   456,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   457, 0x1120,  86,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   460,     -1,  38,   57,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_51_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_51_loop ),
};

const Sint32 pl05_atck_52[] = {
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x1120,  86,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   422,     -1,  39,   58,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_52_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_52_loop ),
};

const Sint32 pl05_atck_53[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424, 0x1120,  86,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   427,     -1,  40,   59,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_53_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_53_loop ),
};

const Sint32 pl05_atck_54[] = {
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   424, 0x1120,  86,    0,   4,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   427,     -1,  40,   60,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_54_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_54_loop ),
};

const Sint32 pl05_atck_55[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431, 0x1120,  86,    0,   5,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,  41,   61,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   435,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_55_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    102,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_55_loop ),
};

const Sint32 pl05_atck_22[] = {
	CG_FRAME(     1,          0,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467, 0x1330,   2,    0,   7,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_22_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   468,     -1,  69,   20,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   469,     -1,  69,   20,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_22_loop ),
};

/* atck 27: pl05_sit_k01 (27 + atck_level) */
const Sint32 pl05_atck_27[] = {
	CG_FRAME(     1,          0,    0,    0,   468,     -1,  69,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  69,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_27_loop ),
};

const Sint32 pl05_atck_37[] = {
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   7,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_37_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   468,     -1,  69,   21,   0,     0,   0,     0, 126,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   469,     -1,  69,   21,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_37_loop ),
};

const Sint32 pl05_atck_58[] = {
	CG_FRAME(     1,          0,    0,    0,   468,     -1,  69,   21,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  69,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_58_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_58_loop ),
};

const Sint32 pl05_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   7,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467, 0x1330,   2,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_11_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   468,     -1,  69,   22,   0,     0,   0,     0, 126,    150,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   469,     -1,  69,   22,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_11_loop ),
};

const Sint32 pl05_atck_28[] = {
	CG_FRAME(     1,          0,    0,    0,   468,     -1,  69,    0,   0,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   467,     -1,  69,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   412,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   411,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   219,     -1,   2,    0,   2,     0,   0,     0,   0,    150,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_28_loop ),
};

const Sint32 pl05_own_24[] = {
	CG_FRAME(     3,          0,    0,    0,   411,     -1,   2,    0,   7,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   2,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,   2,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   468,     -1,  69,    0,  21,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_24_loop[] = {
	CG_FRAME(     2,          0,    0,    1,   468,     -1,  69,   69,   0,     0,   0,     0, 126,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   469,     -1,  69,   69,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_24_loop ),
};

/* atck 25: pl05_jdrill_p */
const Sint32 pl05_atck_25[] = {
	CG_FRAME(     6,          0,    0,    1,   243, 0x300a,  86,    0,   6,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   552, 0x1021,  70,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_25_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  70,   62,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,  70,   62,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,  70,   62,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   555,     -1,  70,   62,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_25_loop ),
};

const Sint32 pl05_atck_56[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,  86,    0,   6,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,  71,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_56_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  71,   63,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  71,   63,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,  71,   63,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   551,     -1,  71,   63,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_56_loop ),
};

/* atck 26: pl05_jdrill_k */
const Sint32 pl05_atck_26[] = {
	CG_FRAME(     6,          0,    0,    1,   247, 0x300c,  86,    0,   6,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   544, 0x1024,  72,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_26_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  72,   64,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,   64,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  72,   64,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   547,     -1,  72,   64,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_26_loop ),
};

/* atck 57: pl05_jdrill_k2 */
const Sint32 pl05_atck_57[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,  86,    0,   6,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   540,     -1,  73,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_atck_57_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  73,   65,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  73,   65,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,  73,   65,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   543,     -1,  73,   65,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_57_loop ),
};

/* own 7: pl05_sp30, pl05_sp70 */
const Sint32 pl05_own_07[] = {
	CG_FRAME(     2,          0,    0,   -1,   236,     -1,   0,    0,  10,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   237, 0x302a,   0,    0,  29,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   238,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   239,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   480,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   482,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   483,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   484,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   485,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   486,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   487,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    4,    -1,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_07_loop ),
};

/* own 8: pl05_sp32 */
const Sint32 pl05_own_08[] = {
	CG_FRAME(     1,          0,    0,    4,   485,     -1,   0,    0,  30,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   486, 0x302b,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   487,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   484,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    4,   483,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   482,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   480,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   239,     -1,   3,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   238,     -1,   3,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   237,     -1,   3,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   237,     -1,   3,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_08_loop ),
};

/* own 11: pl05_sp00; own 13: pl05_sp00 */
const Sint32 pl05_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  82,    0,  11,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   471, 0x3018,  82,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  83,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   473,     -1,  75,    0,   1,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,  75,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(    37,          0,    0,    0,   474,     -1,  75,    0,  25,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   1,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   1,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_11_loop ),
};

/* own 14: pl05_sp10 */
const Sint32 pl05_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  82,    0,  11,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471, 0x3019,  82,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  82,    0,  11,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  82,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  83,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   473,     -1,  75,    0,   1,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,  75,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_14_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   474,     -1,  75,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_14_loop ),
};

/* own 16: pl05_sp10 */
const Sint32 pl05_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  82,    0,  11,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471, 0x3019,  82,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  82,    0,  11,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  82,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472,     -1,  83,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   473,     -1,  75,    0,   1,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   473,     -1,  75,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   474,     -1,  75,    0,   1,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_15_loop ),
};

/* own 17: pl05_sp12 */
const Sint32 pl05_own_17[] = {
	CG_FRAME(     7,          0,    0,    0,   474,     -1,  75,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_17_loop ),
};

const Sint32 pl05_own_18[] = {
	CG_FRAME(     6,          0,    0,    0,   475,     -1,  84,    0,  13,     0,   0,     0, 103,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476, 0x301a,  84,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   477,     -1,  85,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,   1,    0,   0,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   479,     -1,   1,    0,  26,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   479,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_19_loop ),
};

const Sint32 pl05_own_19[] = {
	CG_FRAME(    10,          0,    0,    0,   475,     -1,  84,    0,  13,     0,   0,     0, 103,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476, 0x301a,  84,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  85,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   478,     -1,   1,    0,   0,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   479,     -1,   1,    0,  26,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_19_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   479,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_19_loop ),
};

/* own 21: pl05_sp22 */
const Sint32 pl05_own_21[] = {
	CG_FRAME(     5,          0,    0,    0,   479,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_21_loop ),
};

/* own 42: pl05_spa0 */
const Sint32 pl05_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   475,     -1,  16,    0,  13,     0,   0,     0, 105,    198,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   476,     -1,  16,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  85,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,   1,    0,   0,     0,   0,     0,   9,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   479,     -1,   1,    0,  26,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_42_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   479,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_42_loop ),
};

/* own 43: pl05_spa4 */
const Sint32 pl05_own_43[] = {
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_43_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_43_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl05_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   289,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   289,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl05_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   288,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   289,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl05_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,   1,    0,   9,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   291,     -1,  80,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  80,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,  80,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   293,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  81,    0,   9,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   298,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   300,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   301,     -1,  81,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

/* own 4: pl05_P_nage0 */
const Sint32 pl05_own_04[] = {
	CG_FRAME(    12,          0,    0,    0,   524,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   525,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     1,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   526,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   527,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   528, 0x301c,   0,    0,  18,     0,   0,     0,   0,    198,     4,      0,    0,     0 ),
};

const Sint32 pl05_own_04_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   529,     -1,   0,    0,   2,     0,   0,     0, 154,    198,     5,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   526,     -1,   0,    0,   2,     0,   0,     0,   7,    198,     2,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   527,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   528,     -1,   0,    0,  18,     0,   0,     0,   0,    198,     4,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    1,   528, 0x301c,   0,    0,  18,     0,   0,     0,   0,    198,     4,      0,    0,     0 ),
	CG_NEXT( pl05_own_04_loop ),
};

/* own 5: pl05_P_nage1 */
const Sint32 pl05_own_05[] = {
	CG_FRAME(    12,          0,    0,    0,   526,     -1,   0,    0,   2,     0,   0,     0,   7,    198,     2,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   527,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     3,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   528, 0x301c,   0,    0,  18,     0,   0,     0,   0,    198,     4,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   527,     -1,   0,    0,   2,     0,   0,     0,   7,    198,     5,      0,    0,     0 ),
};

const Sint32 pl05_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   527,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_05_loop ),
};

/* own 6: pl05_K_nage0 */
const Sint32 pl05_own_06[] = {
	CG_FRAME(     8,          0,    0,    0,   524,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   525,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   518,     -1,   0,    0,   2,     0,   0,     0,   7,    198,     7,      0,    0,     0 ),
	CG_FRAME(     7,          0,    5,    0,   519,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   520,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521, 0x300a,   0,    0,   2,     0,   0,     0,   0,    198,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   521,     -1,   0,    0,   2,     0,   0,     0,   0,    198,    11,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,   0,    0,  22,     0,   0,     0, 109,    198,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   522,     -1,   0,    0,   2,     0,   0,     0,   0,    198,    12,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   523,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   523,     -1,   0,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_06_loop ),
};

const Sint32 pl05_nml_81[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   3,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   3,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   238,     -1,   3,    0,  15,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239,     -1,   3,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480,     -1,   3,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_81_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   481,     -1,   3,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_81_loop ),
};

const Sint32 pl05_nml_77[] = {
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   338,     -1,   1,    0,  14,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_nml_77_loop[] = {
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   331,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_nml_77_loop ),
};

const Sint32 pl05_own_02[] = {
	CG_FRAME(     8,          0,    0,   -1,   573,     -1,  53,    0,  29,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   574,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   574,     -1,   0,    0,  30,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   574,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   574,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    3,   574,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   574,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   583,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   584,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   585,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   586,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    4,   587,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   485,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   486,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   487,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   484,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   483,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   482,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    4,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   481,     -1,   0,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   480,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   239,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   238,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   237,     -1,   3,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   209,     -1,   1,    0,   2,     0,   0,     0,   0,     30,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_02_loop ),
};

const Sint32 pl05_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   8,     0,   0,     0,   6,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_22_loop ),
};

const Sint32 pl05_own_23[] = {
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   6,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,   1,   67,  17,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   439,     -1,   1,   68,   0,     0,   0,     0, 108,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_23_loop ),
};

/* own 25: pl05_sp60 */
const Sint32 pl05_own_25[] = {
	CG_FRAME(     3,          0,    0,    0,   470,     -1,  16,    0,   1,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   471,     -1,  16,    0,  16,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     8,          0,    0,    0,   472,     -1,  16,    0,   1,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   472,     -1,  16,    0,   1,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_25_loop ),
};

const Sint32 pl05_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   493,     -1,   1,   70,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,   71,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   0,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,   72,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_26_loop ),
};

const Sint32 pl05_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   493,     -1,   1,   73,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,   74,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,   75,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   0,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   497,     -1,   1,   76,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   495,     -1,   1,   77,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   494,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   493,     -1,   1,   78,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,   79,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,   80,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   2,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_27_loop ),
};

const Sint32 pl05_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   493,     -1,   1,   81,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,   82,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,   83,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   0,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   497,     -1,   1,   84,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   495,     -1,   1,   85,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   494,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   493,     -1,   1,   86,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,   87,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,   88,   0,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   497,     -1,   1,   89,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   496,     -1,   1,    0,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   495,     -1,   1,   90,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   494,     -1,   1,    0,   0,     0,   0,     0,   9,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   493,     -1,   1,   91,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   494,     -1,   1,    0,  27,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   495,     -1,   1,   92,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   496,     -1,   1,    0,   0,     0,   0,     0, 153,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,   1,   93,   0,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   498,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    1,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
};

const Sint32 pl05_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_28_loop ),
};

/* own 39: pl05_sp64 */
const Sint32 pl05_own_39[] = {
	CG_FRAME(     6,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_39_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_39_loop ),
};

const Sint32 pl05_own_40[] = {
	CG_FRAME(     5,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_40_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_40_loop ),
};

/* own 41: pl05_sp64 */
const Sint32 pl05_own_41[] = {
	CG_FRAME(     4,          0,    0,    0,   498,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_41_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_41_loop ),
};

const Sint32 pl05_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  16,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   338,     -1,  16,    0,  14,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,  16,    0,   0,     0,   0,     0, 145,    222,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    0,   331,     -1,  16,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   241,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   242,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   244,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   246,     -1,  87,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_30_loop ),
};

const Sint32 pl05_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  16,    0,  20,     0,   0,     0,   0,    222,    13,      0,    0,     0 ),
};

const Sint32 pl05_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   501,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    14,      0,    0,     0 ),
	CG_NEXT( pl05_own_32_loop ),
};

const Sint32 pl05_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   502,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    15,      0,    0,     0 ),
};

const Sint32 pl05_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   503,     -1,  16,    0,   2,     0,   0,     0,  99,    222,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   508,     -1,  16,    0,   2,     0,   0,     0, 145,    222,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   509,     -1,  16,    0,  22,     0,   0,     0,   0,    222,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    24,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   512,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    25,      0,    0,     0 ),
	CG_NEXT( pl05_own_33_loop ),
};

const Sint32 pl05_own_34[] = {
	CG_FRAME(     4,          0,    0,    1,   509,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  16,    0,   2,     0,   0,     0,   0,    222,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  16,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,  16,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_34_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   242,     -1,  43,    0,   0,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_34_loop ),
};

const Sint32 pl05_own_31[] = {
	CG_FRAME(     6,          0,    0,    0,   247,     -1,  43,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_31_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   241,     -1,  43,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   242,     -1,  43,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_31_loop ),
};

const Sint32 pl05_atck_59[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   373,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_NEXT( pl05_atck_59 ),
};

const Sint32 pl05_atck_60[] = {
	CG_FRAME(     8,          0,    0,    1,   373,     -1,   1,    0,  17,     0,   0,     0,   0,    126,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,   1,    0,   4,     0,   0,     0,   0,    126,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   1,   66,   0,     0,   0,     0,   0,    126,     0,      0,    3,     0 ),
	CG_FRAME(     8,          0,    0,    0,   375,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    0,   376,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    5,     0 ),
};

const Sint32 pl05_atck_60_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   374,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    5,     0 ),
	CG_NEXT( pl05_atck_60_loop ),
};

/* own 9: pl05_sp40 */
const Sint32 pl05_own_09[] = {
	CG_FRAME(     8,          0,    0,    0,   250,     -1,   1,    0,  24,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338, 0x3010,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330,     -1,   1,    0,   2,     0,   0,     0, 145,    198,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   331,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   330,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_09_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_09_loop ),
};

/* own 10: pl05_sp50 */
const Sint32 pl05_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  78,    0,  23,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238, 0x3010,  78,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,  78,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  78,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_10_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   341,     -1,  79,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   342,     -1,  79,    0,   2,     0,   0,     0,   0,    198,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_10_loop ),
};

/* own 35: pl05_sp90 */
const Sint32 pl05_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   488,     -1,  16,    0,   1,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   489,     -1,  16,    0,  16,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   490,     -1,  83,    0,   1,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   491,     -1,  76,    0,   1,     0,   0,     0,   9,    222,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   492,     -1,  76,    0,  28,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_35_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   492,     -1,  76,    0,   1,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_35_loop ),
};

/* own 36: pl05_sp94 */
const Sint32 pl05_own_36[] = {
	CG_FRAME(    16,          0,    0,    0,   492,     -1,  76,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_36_loop ),
};

/* own 37: pl05_sp80 */
const Sint32 pl05_own_37[] = {
	CG_FRAME(     3,          0,    0,    0,   513,     -1,  16,    0,   1,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   514,     -1,  16,    0,  32,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  83,    0,   1,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   516,     -1,  88,    0,   1,     0,   0,     0,   9,    222,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   517,     -1,  88,    0,  28,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_37_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   517,     -1,  88,    0,   1,     0,   0,     0,   0,    222,     0,      0,    1,     0 ),
	CG_NEXT( pl05_own_37_loop ),
};

/* own 38: pl05_sp84 */
const Sint32 pl05_own_38[] = {
	CG_FRAME(    16,          0,    0,    0,   517,     -1,  88,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   250,     -1,   1,    0,   2,     0,   0,     0,   0,    222,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_38_loop ),
};

const Sint32 pl05_grp07_00[] = {
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,  54,   95,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  54,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  54,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_grp07_25[] = {
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  93,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501,     -1,  93,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   502,     -1,  94,   96,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   503,     -1,  94,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   501,     -1,  93,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_grp07_03[] = {
	CG_FRAME(     3,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    2,    0,   451,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,   1,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   454,     -1,  62,    0,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  61,    0,   3,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  61,   99,   0,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  61,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  62,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   455,     -1,  62,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   209,     -1,   1,    0,   2,     0,   0,     0,   0,    126,     0,      0,    0,     0 ),
};

const Sint32 pl05_grp07_12[] = {
	CG_FRAME(     2,          0,    0,    0,   513,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517,     -1,  90,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  89,    0,   3,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  89,   97,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  89,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,  90,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,  90,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513,     -1,  86,    0,   0,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_grp07_12_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   236,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   237,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_NEXT( pl05_grp07_12_loop ),
};

const Sint32 *const pl05_ef_tbl[] = {
	pl05_ef_00, pl05_ef_01, pl05_ef_02, pl05_ef_03, 0, pl05_ef_05,
	pl05_ef_06, pl05_ef_07, pl05_ef_08, pl05_ef_09, pl05_ef_10, 0,
};

const Sint32 pl05_ef_00[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    1,   124,     -1 ),
};

const Sint32 pl05_own_58[] = {
	CG_FRAME(     8,          0,    0,    0,   122,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   123,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    1,   124,     -1,  86,    0,   2,     0,   0,     0,   0,    174,     0,      0,    0,     0 ),
};

const Sint32 pl05_ef_01[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl05_ef_05[] = {
	CG_EF_FRAME(     8,          0,    2,    0,   125,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   126,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   127,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   128,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   129,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   130,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   129,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   128,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   127,     -1 ),
	CG_EF_FRAME(     8, FRAME_LOOP,    2,    0,   126,     -1 ),
	CG_NEXT( pl05_ef_05 ),
};

const Sint32 pl05_ef_06[] = {
	CG_EF_FRAME(     8,          0,    2,    0,   156,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   157,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   158,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   159,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   160,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   161,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   160,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   159,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   158,     -1 ),
	CG_EF_FRAME(     8, FRAME_LOOP,    2,    0,   157,     -1 ),
	CG_NEXT( pl05_ef_06 ),
};

const Sint32 pl05_ef_07[] = {
	CG_FRAME(     4,          0,    2,    0,   131,     -1,   4,    0,   2,     0, 132,     0, 255,    255,     4,      0,    2,     0 ),
	CG_FRAME(  -123,          0,   -1,   -1,     4, 0x0002, 134,    0, 255,   255,   4,     0,   2,      0,   135,      0,  255,   255 ),
	CG_FRAME(     4,          0,    2,    0,   136,     -1,   4,    0,   2,     0, 131,     0, 255,    255,     4,      0,    2,     0 ),
	CG_FRAME(  -124,          0,   -1,   -1,     4, 0x0002, 133,    0, 255,   255,   4,     0,   2,      0,   134,      0,  255,   255 ),
	CG_FRAME(     4,          0,    2,    0,   135,     -1,   4,    0,   2,     0, 136,     0, 255,    255,     4,      0,    2,     0 ),
	CG_FRAME(  -125,          0,   -1,   -1,     4, 0x0002, 132,    0, 255,   255,   4,     0,   2,      0,   133,      0,  255,   255 ),
	CG_FRAME(     4,          0,    2,    0,   134,     -1,   4,    0,   2,     0, 135,     0, 255,    255,     4,    128,    2,     0 ),
	0xffff0088,
	0x000069c8,
};

const Sint32 pl05_ef_08[] = {
	CG_EF_FRAME(     8,          0,    2,    0,   137,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   138,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   139,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   140,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   141,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   142,     -1 ),
	CG_EF_FRAME(    16,          0,    2,    0,   143,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   139,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   138,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   137,     -1 ),
	CG_EF_FRAME(     8, FRAME_LOOP,    2,    0,   137,     -1 ),
	CG_NEXT( pl05_ef_08 ),
};

const Sint32 pl05_ef_09[] = {
	CG_FRAME(     8,          0,    2,    0,   144,     -1,   8,    0,   2,     0, 145,     0, 255,    255,     8,      0,    2,     0 ),
	CG_FRAME(  -110,          0,   -1,   -1,     8, 0x0002, 147,    0, 255,   255,   8,     0,   2,      0,   148,      0,  255,   255 ),
	CG_FRAME(     8,          0,    2,    0,   149,     -1,  16,    0,   2,     0, 150,     0, 255,    255,    16,    128,    2,     0 ),
	0xffff007d,
	0x00006ab8,
};

const Sint32 pl05_ef_10[] = {
	CG_EF_FRAME(     8,          0,    2,    0,   151,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   152,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   153,     -1 ),
	CG_EF_FRAME(     8,          0,    2,    0,   154,     -1 ),
};

const Sint32 pl05_ef_10_loop[] = {
	CG_EF_FRAME(    -1, FRAME_LOOP,    2,    0,   155,     -1 ),
	CG_NEXT( pl05_ef_10_loop ),
};

const Sint32 *const pl05_shot_tbl[] = {
	pl05_own_45, pl05_own_46, pl05_own_47, pl05_own_48, pl05_own_49, pl05_own_50,
	pl05_own_51, pl05_own_52, pl05_own_53, pl05_own_54, pl05_own_54, pl05_own_54,
	pl05_own_57, pl05_shot_13, pl05_shot_13, pl05_shot_13, pl05_own_53, pl05_shot_17,
	pl05_shot_17, pl05_shot_17, pl05_own_50, 0,
};

const Sint32 pl05_shot_17[] = {
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_17_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    42,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    43,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    44,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    45,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    52,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_17_loop ),
};

const Sint32 pl05_shot_13[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   4,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   4,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_shot_13_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    86,     -1,   5,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_shot_13_loop ),
};

const Sint32 pl05_own_54[] = {
	CG_FRAME(     2,          0,    0,    0,   162,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   163,     -1,   6,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   164,     -1,   6,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   165,     -1,   6,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_54_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   170,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   172,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   173,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   177,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   179,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   180,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   184,     -1,   7,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_54_loop ),
};

const Sint32 pl05_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   185,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   188,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   189,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_45_loop ),
};

const Sint32 pl05_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_46_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_46_loop ),
};

const Sint32 pl05_own_47[] = {
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    20,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    21,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    22,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_48[] = {
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_48_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    42,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    43,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    44,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    45,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    52,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_48_loop ),
};

const Sint32 pl05_own_49[] = {
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   2,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   2,    7,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_49_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    39,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    40,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    42,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    43,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    44,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    45,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    52,     -1,   3,    8,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_49_loop ),
};

const Sint32 pl05_own_50[] = {
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_51[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_51_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    86,     -1,   5,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_51_loop ),
};

const Sint32 pl05_own_52[] = {
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_own_52_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    71,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    72,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    73,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    74,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    75,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    76,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    77,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    78,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    79,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    80,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    81,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    82,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    83,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    84,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    85,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    86,     -1,   5,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl05_own_52_loop ),
};

const Sint32 pl05_own_53[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    90,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    91,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    93,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    95,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    96,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl05_ef_02[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   109,     -1 ),
};

const Sint32 pl05_ef_02_loop[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   101,     -1 ),
	CG_NEXT( pl05_ef_02_loop ),
};

const Sint32 pl05_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   105,     -1 ),
};
