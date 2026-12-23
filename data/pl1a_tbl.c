/* Vice (fighter 26): the animations, PL1A_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl1a_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1a_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1a.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1a_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1a_shot_NN, pl1a_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl1a_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1a_hit.c)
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

extern const Sint32 pl1a_nml_00[], pl1a_nml_01[], pl1a_nml_02[], pl1a_nml_03[], pl1a_nml_04[], pl1a_nml_05[],
	pl1a_nml_06[], pl1a_nml_06_loop[], pl1a_nml_07[], pl1a_nml_08[], pl1a_nml_09[], pl1a_nml_09_loop[],
	pl1a_nml_10[], pl1a_nml_11[], pl1a_nml_12[], pl1a_nml_12_loop[], pl1a_nml_13[], pl1a_nml_14[],
	pl1a_nml_15[], pl1a_nml_15_loop[], pl1a_nml_16[], pl1a_nml_16_loop[], pl1a_nml_17[], pl1a_nml_17_loop[],
	pl1a_own_51[], pl1a_own_51_loop[], pl1a_nml_18[], pl1a_nml_51[], pl1a_nml_51_loop[], pl1a_nml_32[],
	pl1a_nml_37[], pl1a_nml_34[], pl1a_nml_35[], pl1a_nml_38[], pl1a_nml_33[], pl1a_nml_21[], pl1a_nml_22[],
	pl1a_nml_23[], pl1a_nml_23_loop[], pl1a_nml_24[], pl1a_nml_25[], pl1a_nml_26[], pl1a_nml_26_loop[],
	pl1a_nml_30[], pl1a_nml_30_loop[], pl1a_nml_64[], pl1a_nml_64_loop[], pl1a_nml_65[], pl1a_nml_65_loop[],
	pl1a_nml_31[], pl1a_nml_31_loop[], pl1a_nml_39[], pl1a_nml_39_loop[], pl1a_nml_40[], pl1a_nml_36[],
	pl1a_nml_69[], pl1a_nml_66[], pl1a_nml_67[], pl1a_nml_68[], pl1a_nml_44[], pl1a_nml_44_loop[],
	pl1a_nml_45[], pl1a_nml_45_loop[], pl1a_nml_42[], pl1a_nml_42_loop[], pl1a_dm_00[], pl1a_dm_01[],
	pl1a_dm_01_loop[], pl1a_dm_02[], pl1a_dm_02_loop[], pl1a_dm_03[], pl1a_dm_03_loop[], pl1a_dm_04[],
	pl1a_dm_04_loop[], pl1a_dm_05[], pl1a_dm_05_loop[], pl1a_dm_06[], pl1a_dm_06_loop[], pl1a_dm_07[],
	pl1a_dm_07_loop[], pl1a_dm_08[], pl1a_dm_08_loop[], pl1a_dm_09[], pl1a_dm_09_loop[], pl1a_dm_34[],
	pl1a_dm_19[], pl1a_dm_19_loop[], pl1a_dm_20[], pl1a_dm_20_loop[], pl1a_dm_21[], pl1a_dm_22[], pl1a_dm_27[],
	pl1a_dm_32[], pl1a_dm_32_loop[], pl1a_dm_33[], pl1a_dm_33_loop[], pl1a_nml_52[], pl1a_dm_44[],
	pl1a_dm_23[], pl1a_dm_23_loop[], pl1a_dm_46[], pl1a_dm_46_loop[], pl1a_dm_36[], pl1a_dm_37[], pl1a_dm_39[],
	pl1a_dm_41[], pl1a_dm_42[], pl1a_dm_24[], pl1a_dm_24_loop[], pl1a_dm_26[], pl1a_dm_25[], pl1a_dm_25_loop[],
	pl1a_dm_47[], pl1a_dm_47_loop[], pl1a_dm_48[], pl1a_dm_48_loop[], pl1a_own_00[], pl1a_own_00_loop[],
	pl1a_own_01[], pl1a_own_01_loop[], pl1a_own_02[], pl1a_own_04[], pl1a_own_04_loop[], pl1a_own_05[],
	pl1a_own_05_loop[], pl1a_own_56[], pl1a_own_06[], pl1a_nml_54[], pl1a_nml_55[], pl1a_nml_56[],
	pl1a_own_09[], pl1a_own_09_loop[], pl1a_own_10[], pl1a_own_10_loop[], pl1a_own_08[], pl1a_own_50[],
	pl1a_own_19[], pl1a_own_21[], pl1a_own_21_loop[], pl1a_own_48[], pl1a_own_28[], pl1a_own_29[],
	pl1a_own_30[], pl1a_own_31[], pl1a_own_68[], pl1a_own_68_loop[], pl1a_own_69[], pl1a_own_23[],
	pl1a_own_24[], pl1a_own_25[], pl1a_own_25_loop[], pl1a_own_26[], pl1a_own_26_loop[],
	pl1a_own_26_loop_loop[], pl1a_own_27[], pl1a_own_52[], pl1a_unused_00[], pl1a_own_70[], pl1a_own_71[],
	pl1a_own_38[], pl1a_own_38_loop[], pl1a_own_39[], pl1a_own_39_loop[], pl1a_own_40[], pl1a_own_41[],
	pl1a_own_42[], pl1a_own_43[], pl1a_own_44[], pl1a_own_45[], pl1a_own_46[], pl1a_own_47[], pl1a_own_54[],
	pl1a_own_55[], pl1a_own_12[], pl1a_own_13[], pl1a_own_14[], pl1a_own_11[], pl1a_own_15[],
	pl1a_own_15_loop[], pl1a_own_16[], pl1a_own_16_loop[], pl1a_own_17[], pl1a_own_17_loop[], pl1a_own_32[],
	pl1a_own_33[], pl1a_own_34[], pl1a_own_34_loop[], pl1a_own_36[], pl1a_own_36_loop[], pl1a_atck_00[],
	pl1a_atck_01[], pl1a_atck_04[], pl1a_atck_05[], pl1a_atck_02[], pl1a_atck_03[], pl1a_atck_06[],
	pl1a_atck_07[], pl1a_atck_08[], pl1a_atck_09[], pl1a_atck_10[], pl1a_atck_11[], pl1a_atck_12[],
	pl1a_atck_13[], pl1a_atck_14[], pl1a_atck_15[], pl1a_nml_27[], pl1a_ef_00[], pl1a_ef_02[], pl1a_ef_03[],
	pl1a_ef_04[], pl1a_ef_05[], pl1a_ef_06[], pl1a_ef_07[], pl1a_ef_08[], pl1a_ef_09[], pl1a_ef_10[],
	pl1a_ef_11[], pl1a_ef_12[], pl1a_ef_13[], pl1a_ef_14[], pl1a_ef_15[], pl1a_ef_17[], pl1a_ef_18[],
	pl1a_ef_19[], pl1a_ef_20[], pl1a_ef_21[], pl1a_ef_22[], pl1a_ef_23[], pl1a_ef_24[], pl1a_ef_25[],
	pl1a_ef_26[], pl1a_ef_27[], pl1a_ef_28[], pl1a_ef_29[], pl1a_ef_30[], pl1a_ef_31[], pl1a_ef_32[],
	pl1a_ef_33[], pl1a_ef_34[], pl1a_ef_35[], pl1a_ef_36[], pl1a_ef_37[], pl1a_ef_37_loop[], pl1a_ef_38[],
	pl1a_ef_39[], pl1a_ef_40[], pl1a_ef_54[], pl1a_ef_55[], pl1a_ef_61[], pl1a_ef_62[], pl1a_ef_63[],
	pl1a_ef_43[], pl1a_ef_44[], pl1a_ef_45[], pl1a_ef_46[], pl1a_ef_47[], pl1a_ef_48[], pl1a_ef_49[],
	pl1a_ef_50[], pl1a_ef_51[], pl1a_ef_52[], pl1a_ef_53[], pl1a_shot_00[], pl1a_ef_56[], pl1a_ef_57[],
	pl1a_ef_58[], pl1a_ef_59[], pl1a_ef_60[];
extern const Sint32 *const pl1a_unk_04[], *const pl1a_nml_tbl[], *const pl1a_own_tbl[], *const pl1a_atck_tbl[],
	*const pl1a_dm_tbl[], *const pl1a_ef_tbl[], *const pl1a_shot_tbl[];
extern const Sint32 *const *const pl1a_grp_tbl[];
extern const void *const pl1a_char_head[];

const void *const pl1a_char_head[] = {
	pl1a_grp_tbl, pl1a_unk_04, pl1a_shot_tbl, pl1a_ef_tbl,
};

const Sint32 *const pl1a_unk_04[] = {
	pl1a_own_09, pl1a_own_10, pl1a_own_12, pl1a_own_13, pl1a_own_14, pl1a_own_21,
	pl1a_own_21, pl1a_own_48, pl1a_own_48, pl1a_own_24, pl1a_own_26, pl1a_own_30,
	pl1a_own_34, pl1a_own_34, pl1a_own_40, pl1a_own_41, pl1a_own_42, pl1a_own_43,
	pl1a_own_44, pl1a_own_45, pl1a_own_46, pl1a_own_47, 0,
};

const Sint32 *const *const pl1a_grp_tbl[] = {
	pl1a_nml_tbl, pl1a_dm_tbl, pl1a_own_tbl, pl1a_atck_tbl, pl1a_nml_tbl, pl1a_dm_tbl,
	pl1a_own_tbl, pl1a_atck_tbl, pl1a_nml_tbl, pl1a_dm_tbl, pl1a_own_tbl, pl1a_atck_tbl,
};

const Sint32 *const pl1a_nml_tbl[] = {
	pl1a_nml_00, pl1a_nml_01, pl1a_nml_02, pl1a_nml_03, pl1a_nml_04, pl1a_nml_05,
	pl1a_nml_06, pl1a_nml_07, pl1a_nml_08, pl1a_nml_09, pl1a_nml_10, pl1a_nml_11,
	pl1a_nml_12, pl1a_nml_13, pl1a_nml_14, pl1a_nml_15, pl1a_nml_16, pl1a_nml_17,
	pl1a_nml_18, pl1a_nml_18, pl1a_nml_18, pl1a_nml_21, pl1a_nml_22, pl1a_nml_23,
	pl1a_nml_24, pl1a_nml_25, pl1a_nml_26, pl1a_nml_27, pl1a_nml_27, pl1a_nml_27,
	pl1a_nml_30, pl1a_nml_31, pl1a_nml_32, pl1a_nml_33, pl1a_nml_34, pl1a_nml_35,
	pl1a_nml_36, pl1a_nml_37, pl1a_nml_38, pl1a_nml_39, pl1a_nml_40, pl1a_nml_02,
	pl1a_nml_42, pl1a_nml_42, pl1a_nml_44, pl1a_nml_45, pl1a_nml_44, pl1a_nml_45,
	pl1a_nml_44, pl1a_nml_45, pl1a_nml_27, pl1a_nml_51, pl1a_nml_52, pl1a_nml_52,
	pl1a_nml_54, pl1a_nml_55, pl1a_nml_56, pl1a_nml_56, pl1a_nml_27, pl1a_nml_27,
	pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_64, pl1a_nml_65,
	pl1a_nml_66, pl1a_nml_67, pl1a_nml_68, pl1a_nml_69, 0,
};

const Sint32 *const pl1a_own_tbl[] = {
	pl1a_own_00, pl1a_own_01, pl1a_own_02, pl1a_own_02, pl1a_own_04, pl1a_own_05,
	pl1a_own_06, pl1a_own_06, pl1a_own_08, pl1a_own_09, pl1a_own_10, pl1a_own_11,
	pl1a_own_12, pl1a_own_13, pl1a_own_14, pl1a_own_15, pl1a_own_16, pl1a_own_17,
	pl1a_own_17, pl1a_own_19, pl1a_own_19, pl1a_own_21, pl1a_own_21, pl1a_own_23,
	pl1a_own_24, pl1a_own_25, pl1a_own_26, pl1a_own_27, pl1a_own_28, pl1a_own_29,
	pl1a_own_30, pl1a_own_31, pl1a_own_32, pl1a_own_33, pl1a_own_34, pl1a_own_34,
	pl1a_own_36, pl1a_own_36, pl1a_own_38, pl1a_own_39, pl1a_own_40, pl1a_own_41,
	pl1a_own_42, pl1a_own_43, pl1a_own_44, pl1a_own_45, pl1a_own_46, pl1a_own_47,
	pl1a_own_48, pl1a_own_48, pl1a_own_50, pl1a_own_51, pl1a_own_52, pl1a_own_47,
	pl1a_own_54, pl1a_own_55, pl1a_own_56, pl1a_own_56, pl1a_own_32, pl1a_own_33,
	pl1a_own_34, pl1a_own_34, pl1a_own_36, pl1a_own_36, pl1a_own_25, pl1a_own_26,
	pl1a_own_27, pl1a_own_52, pl1a_own_68, pl1a_own_69, pl1a_own_70, pl1a_own_71,
	pl1a_nml_00, 0,
};

const Sint32 *const pl1a_atck_tbl[] = {
	pl1a_atck_00, pl1a_atck_01, pl1a_atck_02, pl1a_atck_03, pl1a_atck_04, pl1a_atck_05,
	pl1a_atck_06, pl1a_atck_07, pl1a_atck_08, pl1a_atck_09, pl1a_atck_10, pl1a_atck_11,
	pl1a_atck_12, pl1a_atck_13, pl1a_atck_14, pl1a_atck_15, pl1a_atck_12, pl1a_atck_13,
	pl1a_atck_14, pl1a_atck_15, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00,
	pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00, pl1a_nml_00,
	pl1a_nml_00, pl1a_nml_00, 0,
};

const Sint32 *const pl1a_dm_tbl[] = {
	pl1a_dm_00, pl1a_dm_01, pl1a_dm_02, pl1a_dm_03, pl1a_dm_04, pl1a_dm_05,
	pl1a_dm_06, pl1a_dm_07, pl1a_dm_08, pl1a_dm_09, pl1a_nml_21, pl1a_nml_22,
	pl1a_nml_23, pl1a_nml_24, pl1a_nml_25, pl1a_nml_26, pl1a_nml_27, pl1a_nml_27,
	pl1a_nml_27, pl1a_dm_19, pl1a_dm_20, pl1a_dm_21, pl1a_dm_22, pl1a_dm_23,
	pl1a_dm_24, pl1a_dm_25, pl1a_dm_26, pl1a_dm_27, pl1a_dm_19, pl1a_dm_21,
	pl1a_nml_30, pl1a_nml_31, pl1a_dm_32, pl1a_dm_33, pl1a_dm_34, pl1a_nml_00,
	pl1a_dm_36, pl1a_dm_37, pl1a_dm_37, pl1a_dm_39, pl1a_dm_39, pl1a_dm_41,
	pl1a_dm_42, pl1a_nml_52, pl1a_dm_44, pl1a_nml_00, pl1a_dm_46, pl1a_dm_47,
	pl1a_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1a_win0, pl1a_appear01, pl1a_appear0c1, pl1a_appear0f1, pl1a_appear191, pl_init, pl_mv000,
   plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl1a_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1a_nml_01[] = {
	CG_FRAME(    12,          0,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   152,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   154,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   155,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   156,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_01 ),
};

/* nml 2: pl1a_win2, em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1a_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,  11,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,  11,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1a_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0, 106,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0, 103,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 106,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0, 103,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1a_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   151,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_06_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1a_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_09_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1a_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   209,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   210,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_12_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    2,   142,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1a_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   211,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   212,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   213,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   151,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1a_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl1a_nml_17[] = {
	CG_FRAME(     1,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_17_loop ),
};

/* own 51: pl1a_sp38, pl1a_sp72, pl1a_sp75, pl1a_spc2, pl1a_spc5 */
const Sint32 pl1a_own_51[] = {
	CG_FRAME(     1,          0,    0,    0,   203, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_51_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_51_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1a_nml_18[] = {
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   198,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1a_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_51_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   202,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1a_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,  24,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1a_nml_37[] = {
	CG_FRAME(     5,          0,    0,    0,   228,     -1,  14,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   229,     -1,  14,    0,   3,     0,   0,     0,  32,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   231,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   226,     -1,  14,    0,   3,     0,   0,     0,  32,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   227, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_37 ),
};

/* nml 34: pl1a_dash1 */
const Sint32 pl1a_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203, 0x1336,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 35: pl1a_dash1 */
const Sint32 pl1a_nml_35[] = {
	CG_FRAME(     3,          0,    0,    0,   203, 0x1337,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 38: pl1a_spd1, pl1a_run1, pl_dash_ism1 */
const Sint32 pl1a_nml_38[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1a_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0, 108,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1a_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1a_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1a_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1a_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1a_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   221,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1a_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   221,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1a_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   251,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   252,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   252,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_30_loop ),
};

/* nml 64: pl1a_roll1 */
const Sint32 pl1a_nml_64[] = {
	CG_FRAME(     3,          0,    0,    1,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_64_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_64_loop ),
};

/* nml 65: pl1a_roll1 */
const Sint32 pl1a_nml_65[] = {
	CG_FRAME(     3,          0,    0,    1,   265,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_65_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_65_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl1a_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   257,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   263,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1a_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1a_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

/* nml 36: pl1a_appear00 */
const Sint32 pl1a_nml_36[] = {
	CG_FRAME(     1,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   294, 0xf001,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   304,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 69: pl1a_appear0c0 */
const Sint32 pl1a_nml_69[] = {
	CG_FRAME(   112,          0,    5,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   46,   319, 0xf000,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 66: pl1a_appear0f0 */
const Sint32 pl1a_nml_66[] = {
	CG_FRAME(     1,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   45,   319, 0xf000,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 67: pl1a_appear190 */
const Sint32 pl1a_nml_67[] = {
	CG_FRAME(     1,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    47,          0,    0,    0,   323, 0xf002,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(   -80,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_68[] = {
	CG_FRAME(     4,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   256, 0x3013,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   570,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,   1,    0,   3,     0,   0,     0, 159,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   567,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   305,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   306,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_44_loop ),
};

const Sint32 pl1a_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   310, 0x3014,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    58,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315, 0x1020,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1a_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_42_loop ),
};

const Sint32 pl1a_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   719,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   720,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   721,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   722,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   723,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   724,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   725,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   726,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   727,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   738,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   757,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   758,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   759,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   737,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   738,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   739,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   740,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   741,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   742,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   743,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   744,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   745,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   746,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   746,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   735,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   736,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   736,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   732,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   733,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   734,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_00 ),
};

const Sint32 pl1a_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   719,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   719,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_01_loop ),
};

const Sint32 pl1a_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   720,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   721,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,  17,    0,  22,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   719,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1a_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   721,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   722,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   721,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   720,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1a_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   719,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_03_loop ),
};

const Sint32 pl1a_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   723,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   723,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_04_loop ),
};

const Sint32 pl1a_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   724,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   725,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   724,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   723,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1a_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   726,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   725,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   724,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1a_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   723,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1a_dm_06_loop ),
};

const Sint32 pl1a_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   728,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   729,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   728,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_07_loop ),
};

const Sint32 pl1a_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   729,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   730,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   729,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   728,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_08_loop ),
};

const Sint32 pl1a_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   730,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   731,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   730,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   729,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1a_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   728,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1a_dm_09_loop ),
};

const Sint32 pl1a_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   726,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1a_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1a_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   739,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1a_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1a_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   742,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl1a_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   743,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1a_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   744,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1a_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   745,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   746,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1a_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   214,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1a_dm_27 ),
};

const Sint32 pl1a_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   727,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   727,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_32_loop ),
};

const Sint32 pl1a_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   725,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   757,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   758,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   759,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1a_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   740,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1a_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl1a_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   219,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   269,     -1,   1,    0,  22,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   266,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1a_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   221,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   273,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   270,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   271,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   213,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   735,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   736,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_23_loop ),
};

const Sint32 pl1a_dm_46[] = {
	CG_FRAME(     4,          0,    0,    0,   732,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   734,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   745,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   746,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_46_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   214,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_46_loop ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1a_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   737,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1a_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1a_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   739,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1a_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1a_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   741,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1a_dm_42 ),
};

const Sint32 pl1a_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   738,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   739,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   740,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   747,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   748,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   749,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   750,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   201,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1a_dm_26[] = {
	CG_FRAME(    14,          0,    0,    0,   751,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   752,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   753,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   754,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   755,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   756,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1a_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1a_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   720,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   760,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   761,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   762,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   763,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   764,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   765,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   734, 0x1332,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   745,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   746,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   214,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   6,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   206,     -1,   6,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1a_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   720,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   760,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   761,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   762,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   763,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   764,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   765,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   766,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   767,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   768,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   769,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   734, 0x1332,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   745,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   746, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1a_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   214,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_dm_48_loop ),
};

const Sint32 pl1a_own_00[] = {
	CG_FRAME(     5,          0,    0,    0,   458,     -1,  61,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   460, 0x301a,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  61,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  62,   25,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  62,   26,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  62,   27,   0,     0,   0,     0, 146,     64,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463, 0x3028,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
};

const Sint32 pl1a_own_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   463, 0x3028,  62,   25,   0,     0,   0,     0, 146,    136,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  62,   26,   0,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465, 0x3028,  62,   27,   0,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464, 0x3028,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,   12,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   464,     -1,  62,    0,   0,     0,   0,     0,   0,     64,     0,      0,   12,     0 ),
	CG_NEXT( pl1a_own_00_loop ),
};

const Sint32 pl1a_own_01[] = {
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  63,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   472, 0x133a,  64,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   473, 0x3008,  65,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,  66,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   475,     -1,  66,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  67,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   462, 0x301a,  62,   28,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  62,   29,   0,     0,   0,     0,   0,    136,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,  62,   30,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465, 0x3028,  62,    0,   0,     0,   0,     0,   0,     64,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
};

const Sint32 pl1a_own_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   465, 0x3028,  62,   28,   0,     0,   0,     0, 146,    136,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  62,   29,   0,     0,   0,     0,   0,    136,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464, 0x3028,  62,   30,   0,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465,     -1,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463, 0x3028,  62,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   464,     -1,  62,    0,   0,     0,   0,     0,   0,     64,     0,      0,   12,     0 ),
	CG_NEXT( pl1a_own_01_loop ),
};

/* own 2: pl1a_sp03 (2 + atck_level) */
const Sint32 pl1a_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  67,    0,   3,     0,   0,     0,   0,    136,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  67,    0,   3,     0,   0,     0,   0,    136,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  67,    0,   3,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 4: pl1a_sp10 (4 + atck_level) */
const Sint32 pl1a_own_04[] = {
	CG_FRAME(     3,          0,    0,    1,   451, 0x301e,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   452,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  69,   31,   0,     0,   0,     0,   0,    136,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   32,   0,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  69,   33,   0,     0,   0,     0,   0,    136,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x3028,  69,    0,   0,     0,   0,     0,   0,     64,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,    0,   0,     0,   0,     0,   0,    136,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  69,    0,   0,     0,   0,     0,   0,    136,     0,      0,   22,     0 ),
};

const Sint32 pl1a_own_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   477, 0x3028,  69,   31,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   32,   0,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479, 0x3028,  69,   33,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  69,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x3028,  69,    0,   0,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  69,    0,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   480,     -1,  69,    0,   0,     0,   0,     0,   0,     64,     0,      0,   28,     0 ),
	CG_NEXT( pl1a_own_04_loop ),
};

const Sint32 pl1a_own_05[] = {
	CG_FRAME(     6,          0,    0,    1,   451, 0x301e,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   452,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  69,   34,   0,     0,   0,     0,   0,    136,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x3028,  69,   34,   0,     0,   0,     0,   0,     64,     0,      0,   20,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   21,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479,     -1,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   22,     0 ),
};

const Sint32 pl1a_own_05_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   477, 0x3028,  69,   34,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479, 0x3028,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  69,   34,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x3028,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  69,   36,   0,     0,   0,     0,   0,     64,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477, 0x3028,  69,   34,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   479, 0x3028,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  69,   34,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   478, 0x3028,  69,   35,   0,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     1,          0,    0,    0,   479,     -1,  69,   36,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   480,     -1,  69,   36,   0,     0,   0,     0,   0,     64,     0,      0,   28,     0 ),
	CG_NEXT( pl1a_own_05_loop ),
};

/* own 56: pl1a_sp12 (56 + atck_level) */
const Sint32 pl1a_own_56[] = {
	CG_FRAME(     2,          0,    0,    1,   454,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   455,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   456,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* own 6: pl1a_sp12 (6 + atck_level), pl1a_sp13 (6 + atck_level) */
const Sint32 pl1a_own_06[] = {
	CG_FRAME(     2,          0,    0,    0,   203, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1a_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1a_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl1a_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241, 0x300e,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 9: pl1a_nage0 */
const Sint32 pl1a_own_09[] = {
	CG_FRAME(     4,          0,    0,    0,   701,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   703,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   705, 0x1007,   1,    0,   3,     0,   0,     0, 160,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   706, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   707,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   708,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   709,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
};

const Sint32 pl1a_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_09_loop ),
};

/* own 10: pl1a_nage0 */
const Sint32 pl1a_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   710,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   712,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   713,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   714,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   715, 0x1024,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   716, 0x300c,   1,    0,   3,     0,   0,     0, 160,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   717,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   718,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   365,     -1,   1,    0,   3,     0,   0,     0, 160,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
};

const Sint32 pl1a_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_10_loop ),
};

/* own 8: pl1a_sp20 */
const Sint32 pl1a_own_08[] = {
	CG_FRAME(     6,          0,    0,    0,   274, 0x3011,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   2,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,  78,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   279,     -1,  78,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,  78,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   281,     -1,  79,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,  79,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   283, 0x3012,  79,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,  79,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_50[] = {
	CG_FRAME(     6,          0,    0,    0,   274, 0x3010,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,   2,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,  78,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   279,     -1,  78,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   280,     -1,  78,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   281,     -1,  79,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,  79,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   283,     -1,  79,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,  79,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   2,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 19: pl1a_sp50 (19 + atck_level) */
const Sint32 pl1a_own_19[] = {
	CG_FRAME(     1,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   241, 0x300e,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 21: pl1a_sp51 */
const Sint32 pl1a_own_21[] = {
	CG_FRAME(     1,          0,    0,    0,   481,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    49,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    49,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    50,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    51,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    52,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485, 0x3019,   1,    0,   0,     0,   0,     0,   0,    136,    53,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    54,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    55,      0,    0,     0 ),
};

const Sint32 pl1a_own_21_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   487, 0x1330,   1,    0,   0,     0,   0,     0,   0,    136,    55,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    70,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    55,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    70,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    55,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   487,     -1,   1,    0,   0,     0,   0,     0,   0,     64,    70,      0,    0,     0 ),
	CG_NEXT( pl1a_own_21_loop ),
};

/* own 48: pl1a_sp53 (48 + atck_level) */
const Sint32 pl1a_own_48[] = {
	CG_FRAME(     3,          0,    0,    0,   488, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    56,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   489,     -1,   1,    0,   0,     0,   0,     0, 162,    136,    57,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   490,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   492,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 28: pl1a_sp80 (28 + atck_level) */
const Sint32 pl1a_own_28[] = {
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  80,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,  81,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,  82,    0,   0,     0,   0,     0, 163,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   531, 0x3009,  82,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   532,     -1,  83,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   533, 0x3029,  84,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   534,     -1,  84,   49,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535,     -1,  85,   50,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   535,     -1,  85,   50,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_29[] = {
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  80,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   529,     -1,  81,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   530,     -1,  82,    0,   0,     0,   0,     0, 163,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   531, 0x3009,  82,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   532,     -1,  83,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   533, 0x3029,  84,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   534,     -1,  84,   77,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535,     -1,  85,   78,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   535,     -1,  85,   78,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 30: pl1a_sp81 */
const Sint32 pl1a_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   542, 0x1001,   1,    0,   0,     0,   0,     0,   0,    136,    58,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    59,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    60,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,    0,   0,     0,   0,     0, 160,    136,    61,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   546,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    62,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   547, 0x3018,   1,    0,   0,     0,   0,     0,   0,    136,    63,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   548,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   549,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 31: pl1a_sp81 */
const Sint32 pl1a_own_31[] = {
	CG_FRAME(     3,          0,    0,    0,   536,     -1,  85,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  86,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  87,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  87,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   540,     -1,  88,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_68[] = {
	CG_FRAME(     2,          0,    0,    0,   206,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   685,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   49,    0,   686,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   50,    0,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   51,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   52,    0,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   53,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_68_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_68_loop ),
};

const Sint32 pl1a_own_69[] = {
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   299,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   577,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   43,    0,   579,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   44,    0,   580,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   45,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   46,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 23: pl1a_sp60 */
const Sint32 pl1a_own_23[] = {
	CG_FRAME(     1,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   241, 0x300e,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 24: pl1a_sp61 */
const Sint32 pl1a_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,   56,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     5,          0,   57,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     6,          0,   58,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     5,          0,   59,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     2,          0,   60,    3,   557, 0x301b,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   558, 0x302a,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558, 0x102d,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    4,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    82,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 25: pl1a_sp70; own 64: pl1a_spc0 */
const Sint32 pl1a_own_25[] = {
	CG_FRAME(     2,          0,    0,    1,   206,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   207,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   151, 0x3008,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   577, 0x133c,  74,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   577,     -1,  74,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_25_loop ),
};

/* own 26: pl1a_sp71; own 65: pl1a_spc1 */
const Sint32 pl1a_own_26[] = {
	CG_FRAME(     3,          0,    0,    0,   654,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   104,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   655,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   105,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   106,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,   107,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   658,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   108,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   659,     -1,   1,    0,   0,     0,   0,     0, 168,    136,   109,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   110,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   111,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   112,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   674, 0x301d,   1,    0,   0,     0,   0,     0,   0,    136,   113,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   675, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   675, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   0,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   657,     -1,   0,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   681,     -1,   0,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   33,    0,   682,     -1,   0,    0,   0,     0,   0,     0, 168,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   33,    0,   683,     -1,   0,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   684,     -1,   0,    0,   0,     0,   0,     0,   0,    136,   103,      0,    0,     0 ),
};

const Sint32 pl1a_own_26_loop[] = {
	0x00008002,
	0xffff02ac,
};

const Sint32 pl1a_own_26_loop_loop[] = {
	0x00030000,
	0x40000000,
	0x00000000,
	0x00003ffc,
};

/* own 27: pl1a_sp71; own 66: pl1a_spc1 */
const Sint32 pl1a_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,   590,     -1,  74,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   578,     -1,  74,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   196,     -1,   3,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* own 52: pl1a_sp74; own 67: pl1a_spc4 */
const Sint32 pl1a_own_52[] = {
	CG_FRAME(     4,          0,   32,   16,   657,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,   16,   681,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   681,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   682,     -1,   0,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365, 0x1340,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   205,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,   32,   16,   657,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   681,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   682,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   683,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365, 0x1340,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   205,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_70[] = {
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_71[] = {
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   700,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 38: pl1a_spa0 */
const Sint32 pl1a_own_38[] = {
	CG_FRAME(     4,          0,    0,    1,   680, 0x3020,   9,    0,   0,     0,   0,     0,   0,    136,    88,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    2,   680,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    89,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   295,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    90,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   296,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    90,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   297,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    91,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   298,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    92,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    1,   685, 0x133c,   9,    0,   0,     0,   0,     0,   0,    136,    93,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   686,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   687,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    95,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   688,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    96,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   689,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    97,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   690,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    98,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   3,    0,   0,     0,   0,     0,   0,    136,    99,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_38_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   202,     -1,   3,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_38_loop ),
};

/* own 39: pl1a_spa4 */
const Sint32 pl1a_own_39[] = {
	CG_FRAME(     5,          0,    0,    0,   237, 0x1340,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241, 0x300e,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_39_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_39_loop ),
};

/* own 40: pl1a_spa4 (40 + atck_level) */
const Sint32 pl1a_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
};

const Sint32 pl1a_own_41[] = {
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
};

const Sint32 pl1a_own_42[] = {
	CG_FRAME(     3,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    86,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    87,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    88,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    72,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    73,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   554,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    74,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    75,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   556,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    76,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   557, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    77,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   558, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   559, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
};

/* own 43: pl1a_spa6 */
const Sint32 pl1a_own_43[] = {
	CG_FRAME(     2,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    89,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    90,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    91,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   700,     -1,   1,    0,   3,     0,   0,     0,   0,     64,    92,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    50,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   483,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    51,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    52,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    53,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   486,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    54,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    55,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    56,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    57,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   489, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    93,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   491,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   492,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   493,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 44: pl1a_spa7 (44 + atck_level) */
const Sint32 pl1a_own_44[] = {
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   43,    3,   579,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     1,          0,   44,    0,   580, 0x3018,   1,    0,   0,     0,   0,     0,   0,    136,    95,      0,    0,     0 ),
	CG_FRAME(     1,          0,   45,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    96,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    99,      0,    0,     0 ),
};

const Sint32 pl1a_own_45[] = {
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   43,    3,   579,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     1,          0,   44,    0,   580, 0x3018,   1,    0,   0,     0,   0,     0,   0,    136,    95,      0,    0,     0 ),
	CG_FRAME(     1,          0,   45,    0,   581,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    96,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    99,      0,    0,     0 ),
};

const Sint32 pl1a_own_46[] = {
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   577,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   579,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    94,      0,    0,     0 ),
	CG_FRAME(     2,          0,   48,    3,   685, 0x3018,   1,    0,   0,     0,   0,     0,   0,    136,    81,      0,    0,     0 ),
	CG_FRAME(     2,          0,   49,    3,   686, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    69,      0,    0,     0 ),
	CG_FRAME(     2,          0,   50,    3,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    39,      0,    0,     0 ),
	CG_FRAME(     2,          0,   51,    3,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     2,          0,   52,    3,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    84,      0,    0,     0 ),
	CG_FRAME(     2,          0,   53,    3,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    85,      0,    0,     0 ),
	CG_FRAME(     1,          0,   46,    0,   582,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    97,      0,    0,     0 ),
	CG_FRAME(     1,          0,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    98,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,   47,    0,   583,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    99,      0,    0,     0 ),
};

/* own 53: pl1a_spaa (53 + atck_level) */
const Sint32 pl1a_own_47[] = {
	CG_FRAME(     1,          0,    0,    0,   558, 0x1009,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   558, 0x1335,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   559,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_54[] = {
	CG_FRAME(     1,          0,    0,    0,   558, 0x302a,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   558, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   559,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_55[] = {
	CG_FRAME(     1,          0,    0,    0,   558, 0x302a,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   558, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    78,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   559,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    79,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    80,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    82,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   566,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   568,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 12: pl1a_sp30 (12 + atck_level) */
const Sint32 pl1a_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   210, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   653,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    83,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   654,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   655,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   670, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   670, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   674,     -1,   1,   40,   0,     0,   0,     0,   0,    136,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   685, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   685, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   686,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   202,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   210, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   653,     -1,   9,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   654,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   655,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   670, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   670, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   674,     -1,   1,   40,   0,     0,   0,     0,   0,    136,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   685, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    0,   685, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   686,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   210, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   653,     -1,   9,    0,   0,     0,   0,     0,   0,    136,    13,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    7,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   654,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   655,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   656,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    8,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    21,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   662, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   662, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   664,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   665,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    26,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   10,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    30,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    33,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    34,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    35,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   670, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   670, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,    36,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    37,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    38,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   668,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    41,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   657, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,    42,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   658, 0x300a,   1,    0,   0,     0,   0,     0,   0,    136,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   659,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    44,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    45,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   661,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    46,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   1,    0,   0,     0,   0,     0,   0,    136,    47,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   674,     -1,   1,   40,   0,     0,   0,     0,   0,    136,    48,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   675, 0x1334,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   675, 0x1004,   1,    0,   0,     0,   0,     0,   0,    136,   100,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   101,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   677,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   678,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   680,     -1,   1,    0,   0,     0,   0,     0,   0,    136,   102,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   297,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   48,    5,   685, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   48,    5,   685, 0x3010,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   49,    0,   686,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   50,    0,   687,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   51,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   52,    0,   689,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   53,    0,   690,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 11: pl1a_sp33 */
const Sint32 pl1a_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   210, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   653,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   657, 0x1024,  75,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   48,   16,   681,     -1,  75,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,   16,   681,     -1,  75,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   682,     -1,   1,    0,   3,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   683,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,  76,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   700,     -1,  77,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365, 0x1340,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 15: pl1a_sp40 (15 + atck_level) */
const Sint32 pl1a_own_15[] = {
	CG_FRAME(     3,          0,    0,    1,   591,     -1,  70,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   592,     -1,  71,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   593, 0x301c,  71,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594, 0x133c,  72,   41,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   595,     -1,  73,   41,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   596,     -1,  73,   41,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_15_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   597,     -1,  73,   41,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_15_loop ),
};

const Sint32 pl1a_own_16[] = {
	CG_FRAME(     2,          0,    0,    1,   591,     -1,  70,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   592,     -1,  71,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   593, 0x301c,  71,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x133c,  72,   42,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   595,     -1,  73,   42,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   596,     -1,  73,   42,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_16_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   597,     -1,  73,   42,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_16_loop ),
};

/* own 17: pl1a_sp41 (17 + atck_level) */
const Sint32 pl1a_own_17[] = {
	CG_FRAME(     8,          0,    0,    0,   598,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   365, 0x1340,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_17_loop ),
};

/* own 32: pl1a_sp90 (32 + atck_level); own 58: pl1a_spb0 (58 + atck_level) */
const Sint32 pl1a_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   631,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634, 0x3009,  90,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635, 0x3029,  91,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,  92,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  93,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   638,     -1,  93,   53,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   638,     -1,  93,   53,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   631,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   632,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634, 0x3009,  90,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635, 0x3029,  91,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,  92,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  93,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   638,     -1,  93,   54,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   638,     -1,  93,   54,   0,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

/* own 34: pl1a_sp91 (34 + atck_level); own 60: pl1a_spb1 (60 + atck_level) */
const Sint32 pl1a_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   646, 0x1001,   0,    0,   0,     0,   0,     0,   0,    136,    64,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   647, 0x300b,   0,    0,   0,     0,   0,     0, 160,    136,    71,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   647, 0x1334,   0,    0,   0,     0,   0,     0,   0,    136,    71,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   647, 0x1004,   0,    0,   0,     0,   0,     0,   0,    136,    65,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   648,     -1,   0,    0,   0,     0,   0,     0,   0,    136,    66,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   649,     -1,   0,    0,   0,     0,   0,     0,   0,    136,    67,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   0,    0,   0,     0,   0,     0,   0,    136,    68,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   651,     -1,   0,    0,   0,     0,   0,     0,   0,    136,    68,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   652,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   28,    2,   359,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   379,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_34_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   142,     -1,   0,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_34_loop ),
};

/* own 36: pl1a_sp91 (36 + atck_level); own 62: pl1a_spb1 (62 + atck_level) */
const Sint32 pl1a_own_36[] = {
	CG_FRAME(     5,          0,    0,    0,   639,     -1,  94,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   640,     -1,  94,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   641,     -1,  95,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   642,     -1,  95,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   643,     -1,  95,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   644,     -1,  95,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   645,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_own_36_loop ),
};

const Sint32 pl1a_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   349, 0x1120,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   350,     -1,  28,    1,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   351,     -1,  28,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   378,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   375, 0x1120,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   376,     -1,  29,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   377,     -1,  29,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   378,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   360, 0x1123,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,  36,    3,   4,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  36,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   365,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   360,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388, 0x1123,  36,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  37,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,  37,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353, 0x1221,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,  31,    5,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  31,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,  31,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   381,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x1221,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  34,    6,   4,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  34,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  34,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   366,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367, 0x1224,  36,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,  40,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  40,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370, 0x1024,  40,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,  41,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   372,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   365,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1a_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   393,     -1,  42,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x1224,  43,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  44,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  44,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   397,     -1,  44,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  44,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   399,     -1,  43,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   365,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl1a_sit_p00 */
const Sint32 pl1a_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   400, 0x1120,  45,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   401,     -1,  46,    9,   4,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   402,     -1,  46,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   403,     -1,  45,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   403,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl1a_sit_p00 */
const Sint32 pl1a_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   405,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407, 0x1221,  48,    0,   0,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  49,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  50,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  50,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,  50,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   412,     -1,  50,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   413,     -1,  50,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  48,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   414,     -1,  48,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl1a_sit_k00 */
const Sint32 pl1a_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   417, 0x1123,  52,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   418,     -1,  52,   10,   4,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   419,     -1,  52,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   420,     -1,  52,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   421,     -1,  52,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   422,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl1a_sit_k00 */
const Sint32 pl1a_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   423,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   424, 0x1224,  53,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   425,     -1,  54,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   426,     -1,  54,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   427,     -1,  55,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   428,     -1,  56,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,  56,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1,  56,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   431,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1a_jatck_set; atck 16: pl1a_jatck_set */
const Sint32 pl1a_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433, 0x1120,  57,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  57,   13,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,  57,   13,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   444,     -1,  57,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* atck 13: pl1a_jatck_set; atck 17: pl1a_jatck_set */
const Sint32 pl1a_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   438,     -1,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439, 0x1221,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  57,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,  57,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   443,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   444,     -1,  57,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* atck 14: pl1a_jatck_set; atck 18: pl1a_jatck_set */
const Sint32 pl1a_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   445, 0x1123,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  59,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  59,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  59,   14,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  59,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  59,   14,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  59,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* atck 15: pl1a_jatck_set; atck 19: pl1a_jatck_set */
const Sint32 pl1a_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   451,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  60,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  60,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,  60,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,  60,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   457,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_51 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1a_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1a_nml_00 ),
};

const Sint32 *const pl1a_ef_tbl[] = {
	pl1a_ef_00, pl1a_ef_00, pl1a_ef_02, pl1a_ef_03, pl1a_ef_04, pl1a_ef_05,
	pl1a_ef_06, pl1a_ef_07, pl1a_ef_08, pl1a_ef_09, pl1a_ef_10, pl1a_ef_11,
	pl1a_ef_12, pl1a_ef_13, pl1a_ef_14, pl1a_ef_15, pl1a_ef_00, pl1a_ef_17,
	pl1a_ef_18, pl1a_ef_19, pl1a_ef_20, pl1a_ef_21, pl1a_ef_22, pl1a_ef_23,
	pl1a_ef_24, pl1a_ef_25, pl1a_ef_26, pl1a_ef_27, pl1a_ef_28, pl1a_ef_29,
	pl1a_ef_30, pl1a_ef_31, pl1a_ef_32, pl1a_ef_33, pl1a_ef_34, pl1a_ef_35,
	pl1a_ef_36, pl1a_ef_37, pl1a_ef_38, pl1a_ef_39, pl1a_ef_40, pl1a_ef_34,
	pl1a_ef_39, pl1a_ef_43, pl1a_ef_44, pl1a_ef_45, pl1a_ef_46, pl1a_ef_47,
	pl1a_ef_48, pl1a_ef_49, pl1a_ef_50, pl1a_ef_51, pl1a_ef_52, pl1a_ef_53,
	pl1a_ef_54, pl1a_ef_55, pl1a_ef_56, pl1a_ef_57, pl1a_ef_58, pl1a_ef_59,
	pl1a_ef_60, pl1a_ef_61, pl1a_ef_62, pl1a_ef_63, 0,
};

const Sint32 *const pl1a_shot_tbl[] = {
	pl1a_shot_00, 0,
};

const Sint32 pl1a_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    18,     -1 ),
};

const Sint32 pl1a_ef_02[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    19,     -1 ),
};

const Sint32 pl1a_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    20,     -1 ),
};

const Sint32 pl1a_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    21,     -1 ),
};

const Sint32 pl1a_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    22,     -1 ),
};

const Sint32 pl1a_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    23,     -1 ),
};

const Sint32 pl1a_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    24,     -1 ),
};

const Sint32 pl1a_ef_08[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl1a_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    26,     -1 ),
};

const Sint32 pl1a_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    27,     -1 ),
};

const Sint32 pl1a_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    28,     -1 ),
};

const Sint32 pl1a_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    29,     -1 ),
};

const Sint32 pl1a_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    30,     -1 ),
};

const Sint32 pl1a_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    31,     -1 ),
};

const Sint32 pl1a_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl1a_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   127,     -1 ),
};

const Sint32 pl1a_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   128,     -1 ),
};

const Sint32 pl1a_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   129,     -1 ),
};

const Sint32 pl1a_ef_20[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   130,     -1 ),
};

const Sint32 pl1a_ef_21[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   131,     -1 ),
};

const Sint32 pl1a_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   132,     -1 ),
};

const Sint32 pl1a_ef_23[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   133,     -1 ),
};

const Sint32 pl1a_ef_24[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   134,     -1 ),
};

const Sint32 pl1a_ef_25[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   135,     -1 ),
};

const Sint32 pl1a_ef_26[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   136,     -1 ),
};

const Sint32 pl1a_ef_27[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   137,     -1 ),
};

const Sint32 pl1a_ef_28[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   138,     -1 ),
};

const Sint32 pl1a_ef_29[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   139,     -1 ),
};

const Sint32 pl1a_ef_30[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   140,     -1 ),
};

const Sint32 pl1a_ef_31[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   141,     -1 ),
};

const Sint32 pl1a_ef_32[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    38,     -1 ),
};

const Sint32 pl1a_ef_33[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl1a_ef_34[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    63,     -1 ),
};

const Sint32 pl1a_ef_35[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl1a_ef_36[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    76,     -1 ),
};

const Sint32 pl1a_ef_37[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    91,     -1 ),
};

const Sint32 pl1a_ef_37_loop[] = {
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    92,     -1 ),
	CG_NEXT( pl1a_ef_37_loop ),
};

const Sint32 pl1a_ef_38[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,    92,     -1 ),
};

const Sint32 pl1a_ef_39[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   101,     -1 ),
};

const Sint32 pl1a_ef_40[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl1a_ef_54[] = {
	CG_EF_FRAME(    48,          0,    0,    0,   332,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   333,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   334,     -1 ),
	CG_EF_FRAME(    32,          0,    0,    0,   335,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   336,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   337,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   338,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   339,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   340,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   341,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   342,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   343,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   344,     -1 ),
	CG_EF_FRAME(   -96,          0,    0,    0,   345,     -1 ),
};

const Sint32 pl1a_ef_55[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   346, 0x133c ),
	CG_EF_FRAME(     4,          0,    0,    1,   347,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    1,   348,     -1 ),
};

const Sint32 pl1a_ef_61[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   621,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   622,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   623,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   624,     -1 ),
};

const Sint32 pl1a_ef_62[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   628,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   629,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   630,     -1 ),
};

const Sint32 pl1a_ef_63[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   625,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   626,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   627,     -1 ),
};

const Sint32 pl1a_ef_43[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   585,     -1 ),
};

const Sint32 pl1a_ef_44[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   586,     -1 ),
};

const Sint32 pl1a_ef_45[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   587,     -1 ),
};

const Sint32 pl1a_ef_46[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   588,     -1 ),
};

const Sint32 pl1a_ef_47[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   589,     -1 ),
};

const Sint32 pl1a_ef_48[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   691,     -1 ),
};

const Sint32 pl1a_ef_49[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   692,     -1 ),
};

const Sint32 pl1a_ef_50[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   693,     -1 ),
};

const Sint32 pl1a_ef_51[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   694,     -1 ),
};

const Sint32 pl1a_ef_52[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   695,     -1 ),
};

const Sint32 pl1a_ef_53[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   696,     -1 ),
};

const Sint32 pl1a_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1a_ef_56[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   572,     -1 ),
};

const Sint32 pl1a_ef_57[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   573,     -1 ),
};

const Sint32 pl1a_ef_58[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   574,     -1 ),
};

const Sint32 pl1a_ef_59[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   575,     -1 ),
};

const Sint32 pl1a_ef_60[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   576,     -1 ),
};
