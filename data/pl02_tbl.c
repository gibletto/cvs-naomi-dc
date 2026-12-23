/* Chun Li (fighter 02): the animations, PL02_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl02_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl02_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl02.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl02_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl02_shot_NN, pl02_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl02_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl02_hit.c)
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

extern const Sint32 pl02_nml_39[], pl02_nml_39_loop[], pl02_nml_40[], pl02_nml_00[], pl02_nml_01[],
	pl02_nml_02[], pl02_nml_03[], pl02_nml_04[], pl02_nml_05[], pl02_nml_06[], pl02_nml_07[], pl02_nml_08[],
	pl02_nml_09[], pl02_nml_10[], pl02_nml_11[], pl02_nml_12[], pl02_nml_13[], pl02_nml_14[], pl02_nml_15[],
	pl02_nml_16[], pl02_nml_17[], pl02_nml_18[], pl02_nml_51[], pl02_nml_19[], pl02_nml_19_loop[],
	pl02_nml_20[], pl02_nml_20_loop[], pl02_nml_32[], pl02_nml_34[], pl02_nml_37[], pl02_nml_38[],
	pl02_nml_33[], pl02_nml_35[], pl02_nml_21[], pl02_nml_22[], pl02_nml_23[], pl02_nml_24[], pl02_nml_25[],
	pl02_nml_26[], pl02_nml_27[], pl02_nml_28[], pl02_nml_29[], pl02_nml_29_loop[], pl02_nml_30[],
	pl02_nml_30_loop[], pl02_nml_31[], pl02_nml_66[], pl02_dm_31[], pl02_nml_36[], pl02_nml_64[],
	pl02_nml_65[], pl02_nml_44[], pl02_nml_45[], pl02_nml_46[], pl02_nml_47[], pl02_nml_43[], pl02_nml_42[],
	pl02_nml_60[], pl02_own_46[], pl02_atck_00[], pl02_atck_28[], pl02_atck_02[], pl02_atck_03[],
	pl02_atck_04[], pl02_atck_34[], pl02_atck_27[], pl02_atck_06[], pl02_atck_07[], pl02_atck_08[],
	pl02_atck_39[], pl02_atck_09[], pl02_atck_10[], pl02_atck_25[], pl02_atck_11[], pl02_atck_12[],
	pl02_atck_12_loop[], pl02_atck_44[], pl02_atck_44_loop[], pl02_atck_13[], pl02_atck_13_loop[],
	pl02_atck_14[], pl02_atck_14_loop[], pl02_atck_15[], pl02_atck_15_loop[], pl02_atck_26[],
	pl02_atck_26_loop[], pl02_atck_16[], pl02_atck_16_loop[], pl02_atck_50[], pl02_atck_50_loop[],
	pl02_atck_17[], pl02_atck_17_loop[], pl02_atck_18[], pl02_atck_18_loop[], pl02_atck_53[],
	pl02_atck_53_loop[], pl02_atck_19[], pl02_atck_19_loop[], pl02_atck_20[], pl02_atck_20_loop[],
	pl02_atck_21[], pl02_atck_21_loop[], pl02_atck_22[], pl02_atck_22_loop[], pl02_atck_23[],
	pl02_atck_23_loop[], pl02_atck_24[], pl02_nml_54[], pl02_nml_55[], pl02_nml_56[], pl02_nml_58[],
	pl02_own_03[], pl02_own_04[], pl02_own_04_loop[], pl02_own_05[], pl02_own_06[], pl02_own_07[],
	pl02_own_08[], pl02_own_15[], pl02_own_09[], pl02_own_64[], pl02_own_11[], pl02_own_65[], pl02_own_13[],
	pl02_own_66[], pl02_own_10[], pl02_own_12[], pl02_own_14[], pl02_own_28[], pl02_own_31[], pl02_own_34[],
	pl02_own_29[], pl02_own_32[], pl02_own_35[], pl02_own_74[], pl02_own_75[], pl02_own_76[], pl02_own_77[],
	pl02_own_30[], pl02_own_33[], pl02_own_36[], pl02_own_37[], pl02_own_39[], pl02_own_41[], pl02_own_38[],
	pl02_own_38_loop[], pl02_own_40[], pl02_own_42[], pl02_own_43[], pl02_own_43_loop[], pl02_own_44[],
	pl02_own_45[], pl02_own_68[], pl02_own_68_loop[], pl02_own_69[], pl02_own_69_loop[], pl02_own_70[],
	pl02_own_70_loop[], pl02_own_71[], pl02_own_72[], pl02_own_73[], pl02_own_16[], pl02_own_17[],
	pl02_own_18[], pl02_own_19[], pl02_own_19_loop[], pl02_own_21[], pl02_own_21_loop[], pl02_own_23[],
	pl02_own_23_loop[], pl02_own_20[], pl02_own_22[], pl02_own_24[], pl02_own_25[], pl02_own_26[],
	pl02_own_27[], pl02_own_48[], pl02_own_49[], pl02_own_50[], pl02_own_51[], pl02_own_53[], pl02_own_55[],
	pl02_own_52[], pl02_own_54[], pl02_own_56[], pl02_own_57[], pl02_own_58[], pl02_own_59[], pl02_own_60[],
	pl02_own_61[], pl02_own_62[], pl02_own_63[], pl02_own_67[], pl02_dm_00[], pl02_dm_01[], pl02_dm_01_loop[],
	pl02_dm_02[], pl02_dm_02_loop[], pl02_dm_03[], pl02_dm_03_loop[], pl02_dm_04[], pl02_dm_04_loop[],
	pl02_dm_05[], pl02_dm_05_loop[], pl02_dm_06[], pl02_dm_06_loop[], pl02_dm_07[], pl02_dm_07_loop[],
	pl02_dm_08[], pl02_dm_08_loop[], pl02_dm_09[], pl02_dm_09_loop[], pl02_dm_34[], pl02_dm_19[], pl02_dm_20[],
	pl02_dm_21[], pl02_dm_22[], pl02_dm_27[], pl02_dm_32[], pl02_dm_23[], pl02_dm_24[], pl02_dm_24_loop[],
	pl02_dm_25[], pl02_dm_26[], pl02_dm_33[], pl02_dm_33_loop[], pl02_dm_36[], pl02_dm_37[], pl02_dm_39[],
	pl02_dm_41[], pl02_dm_42[], pl02_nml_52[], pl02_dm_44[], pl02_dm_45[], pl02_dm_45_loop[], pl02_dm_46[],
	pl02_dm_47[], pl02_dm_47_loop[], pl02_dm_48[], pl02_dm_48_loop[], pl02_shot_08[], pl02_shot_00[],
	pl02_shot_00_loop[], pl02_shot_01[], pl02_shot_01_loop[], pl02_shot_02[], pl02_shot_02_loop[],
	pl02_shot_03[], pl02_shot_03_loop[], pl02_shot_04[], pl02_shot_05[], pl02_shot_06[], pl02_shot_07[],
	pl02_shot_07_loop[], pl02_unused_00[], pl02_ef_00[], pl02_ef_01[], pl02_ef_02[], pl02_ef_03[],
	pl02_ef_04[], pl02_ef_05[], pl02_ef_06[], pl02_ef_07[], pl02_ef_08[], pl02_ef_09[], pl02_ef_10[],
	pl02_ef_11[], pl02_ef_12[], pl02_ef_13[], pl02_ef_14[], pl02_ef_15[], pl02_ef_16[], pl02_ef_17[],
	pl02_ef_18[], pl02_ef_19[], pl02_ef_20[], pl02_ef_21[], pl02_ef_22[], pl02_ef_23[], pl02_ef_24[],
	pl02_ef_25[], pl02_ef_26[], pl02_ef_27[], pl02_ef_28[], pl02_ef_29[], pl02_ef_30[], pl02_ef_31[],
	pl02_ef_32[], pl02_ef_33[], pl02_ef_33_loop[], pl02_ef_34[], pl02_ef_34_loop[], pl02_ef_35[],
	pl02_ef_35_loop[], pl02_ef_36[], pl02_ef_36_loop[], pl02_ef_37[], pl02_ef_37_loop[], pl02_ef_38[],
	pl02_ef_39[], pl02_ef_40[], pl02_ef_41[], pl02_ef_42[], pl02_ef_43[], pl02_ef_44[], pl02_ef_45[],
	pl02_ef_46[], pl02_ef_46_loop[], pl02_ef_47[], pl02_ef_48[];
extern const Sint32 *const pl02_unk_04[], *const pl02_nml_tbl[], *const pl02_atck_tbl[], *const pl02_own_tbl[],
	*const pl02_dm_tbl[], *const pl02_shot_tbl[], *const pl02_ef_tbl[];
extern const Sint32 *const *const pl02_grp_tbl[];
extern const void *const pl02_char_head[];

const void *const pl02_char_head[] = {
	pl02_grp_tbl, pl02_unk_04, pl02_shot_tbl, pl02_ef_tbl,
};

const Sint32 *const pl02_unk_04[] = {
	pl02_nml_54, pl02_nml_56, pl02_nml_58, pl02_own_03, pl02_own_04, pl02_own_05,
	pl02_own_67, 0,
};

const Sint32 *const *const pl02_grp_tbl[] = {
	pl02_nml_tbl, pl02_dm_tbl, pl02_own_tbl, pl02_atck_tbl, pl02_nml_tbl, pl02_dm_tbl,
	pl02_own_tbl, pl02_atck_tbl, pl02_nml_tbl, pl02_dm_tbl, pl02_own_tbl, pl02_atck_tbl,
};

const Sint32 *const pl02_nml_tbl[] = {
	pl02_nml_00, pl02_nml_01, pl02_nml_02, pl02_nml_03, pl02_nml_04, pl02_nml_05,
	pl02_nml_06, pl02_nml_07, pl02_nml_08, pl02_nml_09, pl02_nml_10, pl02_nml_11,
	pl02_nml_12, pl02_nml_13, pl02_nml_14, pl02_nml_15, pl02_nml_16, pl02_nml_17,
	pl02_nml_18, pl02_nml_19, pl02_nml_20, pl02_nml_21, pl02_nml_22, pl02_nml_23,
	pl02_nml_24, pl02_nml_25, pl02_nml_26, pl02_nml_27, pl02_nml_28, pl02_nml_29,
	pl02_nml_30, pl02_nml_31, pl02_nml_32, pl02_nml_33, pl02_nml_34, pl02_nml_35,
	pl02_nml_36, pl02_nml_37, pl02_nml_38, pl02_nml_39, pl02_nml_40, pl02_nml_02,
	pl02_nml_42, pl02_nml_43, pl02_nml_44, pl02_nml_45, pl02_nml_46, pl02_nml_47,
	pl02_nml_45, pl02_nml_45, pl02_nml_00, pl02_nml_51, pl02_nml_52, pl02_nml_52,
	pl02_nml_54, pl02_nml_55, pl02_nml_56, pl02_nml_56, pl02_nml_58, pl02_nml_58,
	pl02_nml_60, pl02_nml_00, pl02_nml_00, pl02_nml_00, pl02_nml_64, pl02_nml_65,
	pl02_nml_66, pl02_nml_00, 0,
};

const Sint32 *const pl02_atck_tbl[] = {
	pl02_atck_00, pl02_atck_00, pl02_atck_02, pl02_atck_03, pl02_atck_04, pl02_atck_04,
	pl02_atck_06, pl02_atck_07, pl02_atck_08, pl02_atck_09, pl02_atck_10, pl02_atck_11,
	pl02_atck_12, pl02_atck_13, pl02_atck_14, pl02_atck_15, pl02_atck_16, pl02_atck_17,
	pl02_atck_18, pl02_atck_19, pl02_atck_20, pl02_atck_21, pl02_atck_22, pl02_atck_23,
	pl02_atck_24, pl02_atck_25, pl02_atck_26, pl02_atck_27, pl02_atck_28, pl02_atck_28,
	pl02_atck_02, pl02_atck_03, pl02_atck_04, pl02_atck_04, pl02_atck_34, pl02_atck_27,
	pl02_atck_06, pl02_atck_07, pl02_atck_08, pl02_atck_39, pl02_atck_09, pl02_atck_10,
	pl02_atck_11, pl02_atck_12, pl02_atck_44, pl02_atck_13, pl02_atck_14, pl02_atck_15,
	pl02_atck_26, pl02_atck_16, pl02_atck_50, pl02_atck_17, pl02_atck_18, pl02_atck_53,
	pl02_atck_19, 0,
};

const Sint32 *const pl02_own_tbl[] = {
	pl02_nml_54, pl02_nml_56, pl02_nml_58, pl02_own_03, pl02_own_04, pl02_own_05,
	pl02_own_06, pl02_own_07, pl02_own_08, pl02_own_09, pl02_own_10, pl02_own_11,
	pl02_own_12, pl02_own_13, pl02_own_14, pl02_own_15, pl02_own_16, pl02_own_17,
	pl02_own_18, pl02_own_19, pl02_own_20, pl02_own_21, pl02_own_22, pl02_own_23,
	pl02_own_24, pl02_own_25, pl02_own_26, pl02_own_27, pl02_own_28, pl02_own_29,
	pl02_own_30, pl02_own_31, pl02_own_32, pl02_own_33, pl02_own_34, pl02_own_35,
	pl02_own_36, pl02_own_37, pl02_own_38, pl02_own_39, pl02_own_40, pl02_own_41,
	pl02_own_42, pl02_own_43, pl02_own_44, pl02_own_45, pl02_own_46, pl02_own_46,
	pl02_own_48, pl02_own_49, pl02_own_50, pl02_own_51, pl02_own_52, pl02_own_53,
	pl02_own_54, pl02_own_55, pl02_own_56, pl02_own_57, pl02_own_58, pl02_own_59,
	pl02_own_60, pl02_own_61, pl02_own_62, pl02_own_63, pl02_own_64, pl02_own_65,
	pl02_own_66, pl02_own_67, pl02_own_68, pl02_own_69, pl02_own_70, pl02_own_71,
	pl02_own_72, pl02_own_73, pl02_own_74, pl02_own_75, pl02_own_76, pl02_own_77,
	0,
};

const Sint32 *const pl02_dm_tbl[] = {
	pl02_dm_00, pl02_dm_01, pl02_dm_02, pl02_dm_03, pl02_dm_04, pl02_dm_05,
	pl02_dm_06, pl02_dm_07, pl02_dm_08, pl02_dm_09, pl02_nml_21, pl02_nml_22,
	pl02_nml_23, pl02_nml_24, pl02_nml_25, pl02_nml_26, pl02_nml_27, pl02_nml_28,
	pl02_nml_29, pl02_dm_19, pl02_dm_20, pl02_dm_21, pl02_dm_22, pl02_dm_23,
	pl02_dm_24, pl02_dm_25, pl02_dm_26, pl02_dm_27, pl02_dm_19, pl02_dm_21,
	pl02_nml_66, pl02_dm_31, pl02_dm_32, pl02_dm_33, pl02_dm_34, pl02_nml_00,
	pl02_dm_36, pl02_dm_37, pl02_dm_37, pl02_dm_39, pl02_dm_39, pl02_dm_41,
	pl02_dm_42, pl02_nml_52, pl02_dm_44, pl02_dm_45, pl02_dm_46, pl02_dm_47,
	pl02_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 39: sp_gauge_up_set */
const Sint32 pl02_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0, 130,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl02_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_00 ),
};

/* nml 0: pl02_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal */
const Sint32 pl02_nml_00[] = {
	CG_FRAME(    12,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0, 128,    100,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl02_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0, 160,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl02_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   9,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   9,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl02_nml_03[] = {
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0, 103,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0, 103,    100,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl02_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   123,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_06[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl02_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   123,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_09[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 10: pl_turn_set */
const Sint32 pl02_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 13: pl_turn_set */
const Sint32 pl02_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   128,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   129,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   130,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl02_nml_16[] = {
	CG_FRAME(     2,  FRAME_END,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl02_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl02_nml_18[] = {
	CG_FRAME(    12,          0,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   105,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   110,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl02_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl02_nml_19[] = {
	CG_FRAME(     8,          0,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl02_nml_20[] = {
	CG_FRAME(    10,          0,    0,    0,   104,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   120,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   119,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl02_nml_32[] = {
	CG_FRAME(     2,          0,    0,    0,   143,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl02_catch2 */
const Sint32 pl02_nml_34[] = {
	CG_FRAME(     6,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl02_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   145,     -1,  14,    0,   3,     0,   0,     0,  20,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   147,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148,     -1,  14,    0,   3,     0,   0,     0,  20,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   150,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_37 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl02_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl02_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl02_catch2 */
const Sint32 pl02_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl02_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     1,   0,     76,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl02_nml_22[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     1, 160,     76,     0,      0,    0,     0 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl02_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     1,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     1,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     1,   0,     76,     0,      0,    0,     0 ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl02_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     2,   0,     76,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl02_nml_25[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,   138,     -1,   2,    0,   3,     0,   0,     2, 160,     76,     0,      0,    0,     0 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl02_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   2,    0,   3,     0,   0,     2,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     2,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   137,     -1,   2,    0,   3,     0,   0,     2,   0,     76,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_28[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl02_nml_29[] = {
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   3,    0,   3,     0,   0,     3,   0,     76,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_29_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl02_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   173,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   174,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   175,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_30_loop ),
};

/* nml 31: pl_dm46 */
const Sint32 pl02_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   5,    0,   3,     0,   0,     0, 168,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   172,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_31 ),
};

const Sint32 pl02_nml_66[] = {
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   169,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_nml_66 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl02_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   172,     -1,   5,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_31 ),
};

/* nml 36: type00_app */
const Sint32 pl02_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   196, 0xf000,   1,    0,   3,     0,   0,     0, 127,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0, 127,    100,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 64: type01_app */
const Sint32 pl02_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(   -84,          0,    0,    0,   245, 0xf001,   1,    0,   3,     0,   0,     0, 128,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    19,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 65: ty02_app00 */
const Sint32 pl02_nml_65[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
	CG_FRAME(    64,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 127,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207, 0x3013,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0, 168,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0, 168,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

const Sint32 pl02_nml_47[] = {
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0, 128,    100,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0, 103,    100,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0, 127,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x1023,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   293, 0x300a,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277, 0x300a,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x1023,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   293, 0x300a,   1,    0,   3,     0,   0,     0, 127,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220, 0x3012,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 43: plxx_lost2 */
const Sint32 pl02_nml_43[] = {
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck */
const Sint32 pl02_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0, 132,    100,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* nml 60: pl_delta_set */
const Sint32 pl02_nml_60[] = {
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   373,     -1,   3,    0,   3,     0,   0,     0,   0,    124,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_46[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    84,     -1,   0,    0,   3,     0,   0,     0,   0,    128,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   270, 0x1120,  38,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   271,     -1,  38,    1,   0,     0,   0,     0, 116,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   272,     -1,  38,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   271,     -1,  38,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,   -1,   270,     -1,  38,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_28[] = {
	CG_FRAME(     2,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288,     -1,  77,    0,   0,     0,   0,     0, 121,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,  78,    2,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   288,     -1,  77,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   273, 0x1221,   1,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   274,     -1,  39,    3,   0,     0,   0,     0, 119,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  40,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   291, 0x1221,  40,    0,   0,     0,   0,     0, 123,    148,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   292,     -1,  41,    5,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   291,     -1,  40,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276, 0x1123,  21,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277,     -1,  42,    6,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,  21,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_34[] = {
	CG_FRAME(     3,          0,    0,    0,   346,     -1,  79,    0,   0,     0,   0,     0,   5,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  79,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,  90,    7,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,  79,    8,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,  79,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,  90,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   347,     -1,  79,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,  79,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_27[] = {
	CG_FRAME(     3,          0,    0,    0,   275,     -1,  21,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1224,  21,    0,   0,     0,   0,     0,  35,    148,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   293,     -1,  43,   10,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,  21,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   278,     -1,  44,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  44,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,  97,    0,   0,     0,   0,     0,   0,    148,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   281, 0x3018,  44,   11,   4,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282, 0x1024,  44,   11,   4,     0,   0,     0,   0,    148,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,   283,     -1,  44,   11,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,  44,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,  44,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   294,     -1,  80,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295, 0x1224,  80,    0,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  81,   12,   4,     0,   0,     0, 120,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,  81,   12,   0,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   298,     -1,  80,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   299,     -1,   1,    0,   3,     0,   0,     0,   0,    148,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_08[] = {
	CG_FRAME(     1,          0,    0,    0,   300,     -1,   2,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   301, 0x1120,   2,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   302,     -1,  45,   13,   0,     0,   0,     0, 160,    172,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   301,     -1,  45,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   300,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_39[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   2,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,   2,    0,   0,     0,   0,     0,  16,    172,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  82,   14,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   351,     -1,  82,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   303,     -1,  29,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   304, 0x1221,  29,    0,   0,     0,   0,     0, 160,    172,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   305,     -1,  47,   15,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   304,     -1,  29,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,  29,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_10[] = {
	CG_FRAME(     1,          0,    0,    0,   306,     -1,  27,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307, 0x1123,  27,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  25,   16,   0,     0,   0,     0, 208,    172,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  27,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  27,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_25[] = {
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354, 0x1224,  30,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,  48,   17,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   356,     -1,  48,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   306,     -1,  28,    0,   3,     0,   0,     0,  11,    172,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   2,    0,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310, 0x1224,  31,    0,   0,     0,   0,     0,   1,    172,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   311,     -1,  32,   19,   0,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   312,     -1,  31,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   314,     -1,   2,    0,   3,     0,   0,     0,   0,    172,     0,      0,    0,     0 ),
};

/* atck 12: pl02_jatck_set */
const Sint32 pl02_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x1120,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   317,     -1,  34,   20,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_12_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_12_loop ),
};

const Sint32 pl02_atck_44[] = {
	CG_FRAME(     2,          0,    0,    0,   335,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   337,     -1,  83,   21,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_44_loop ),
};

/* atck 13: pl02_jatck_set */
const Sint32 pl02_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   318,     -1,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319, 0x1221,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,  54,   22,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_13_loop ),
};

/* atck 14: pl02_jatck_set */
const Sint32 pl02_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   342, 0x1123,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   343,     -1,  50,   23,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_14_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_14_loop ),
};

/* atck 15: pl02_jatck_set */
const Sint32 pl02_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   360,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362, 0x1224,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,  86,  153,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   322,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_15_loop ),
};

/* atck 26: pl02_jatck_set */
const Sint32 pl02_atck_26[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1224,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  84,   26,   0,     0,   0,     0,  41,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  84,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  85,   27,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_26_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_26_loop ),
};

/* atck 16: pl02_jatck_set */
const Sint32 pl02_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x1120,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   317,     -1,  34,   28,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_16_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_16_loop ),
};

const Sint32 pl02_atck_50[] = {
	CG_FRAME(     3,          0,    0,    0,   335,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   337,     -1,  83,   29,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   336,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   335,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_50_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_50_loop ),
};

/* atck 17: pl02_jatck_set */
const Sint32 pl02_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   318,     -1,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319, 0x1221,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   320,     -1,  50,   30,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_17_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_17_loop ),
};

/* atck 18: pl02_jatck_set */
const Sint32 pl02_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   321,     -1,  50,    0,   0,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322, 0x1123,  50,    0,   0,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   323,     -1,  52,   31,   0,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  50,    0,   3,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  50,    0,   3,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  50,    0,   3,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  50,    0,   3,    24,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_18_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_18_loop ),
};

const Sint32 pl02_atck_53[] = {
	CG_FRAME(     2,          0,    0,    0,   321,     -1,  50,    0,   0,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  50,    0,   0,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   323,     -1,  92,  154,   0,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,  50,    0,   3,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  50,    0,   3,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  50,    0,   3,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  50,    0,   3,    32,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_53_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_53_loop ),
};

/* atck 19: pl02_jatck_set */
const Sint32 pl02_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342, 0x1224,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   343,     -1,  55,   33,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   344, 0x1024,  50,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,  55,   34,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   344,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   110,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  50,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_19_loop ),
};

const Sint32 pl02_atck_20[] = {
	CG_FRAME(     3,          0,    0,   -1,   324,     -1,  91,    0,   0,     0,   0,     0,  11,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   325, 0x1224,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   326,     -1,  84,  151,   0,     0,   0,     0,  41,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   327,     -1,  84,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   328,     -1,  85,  152,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   331,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_20_loop ),
};

const Sint32 pl02_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   104, 0x133c,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115, 0x3008,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   366,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   367,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_21_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  56,   35,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   370,     -1,  56,   35,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_21_loop ),
};

/* atck 22: pl02_jatck_set */
const Sint32 pl02_atck_22[] = {
	CG_FRAME(     1,          0,    0,    0,   107,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   109, 0x1224,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  33,   36,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   365,     -1,  33,   36,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   110,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_22_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_22_loop ),
};

/* atck 23: pl02_jatck_set */
const Sint32 pl02_atck_23[] = {
	CG_FRAME(     1,          0,    0,    0,   107,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   108,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   109, 0x1224,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  33,   37,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   365,     -1,  33,   37,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   110,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

const Sint32 pl02_atck_23_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  91,    0,   0,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_NEXT( pl02_atck_23_loop ),
};

const Sint32 pl02_atck_24[] = {
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    196,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl02_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl02_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl02_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   159,     -1,  93,    0,   3,     0,   0,     0, 130,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   160,     -1,  93,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   161,     -1,  93,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl02_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,  93,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,  93,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,  93,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   104,     -1,  91,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 3: pl02_nage_int */
const Sint32 pl02_own_03[] = {
	CG_FRAME(    20,          0,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,  46,    220,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     3,      0,    0,     0 ),
	CG_FRAME(    30,          0,    0,    1,   437, 0x300c,   1,    0,   3,     0,   0,     0,   0,    220,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 4: pl02_nage_int */
const Sint32 pl02_own_04[] = {
	CG_FRAME(    10,          0,    0,    0,   434,     -1,   3,    0,   3,     0,   0,     0,   0,    220,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435,     -1,   3,    0,   3,     0,   0,     0,   0,    220,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,   3,    0,   3,     0,   0,     0,   0,    220,     3,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    1,   437, 0x300c,   3,    0,   3,     0,   0,     0,   0,    220,     4,      0,    0,     0 ),
};

const Sint32 pl02_own_04_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   3,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   3,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_04_loop ),
};

/* own 5: ryusei_mv00 */
const Sint32 pl02_own_05[] = {
	CG_FRAME(    20,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_06[] = {
	CG_FRAME(    15,          0,    0,    0,   133,     -1,  17,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  19,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,  57,    0,   0,     0,   0,     0,  47,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,  58,   38,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   356,     -1,  59,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   123,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_07[] = {
	CG_FRAME(    15,          0,    0,    0,   133,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,  67,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,  64,    0,   0,     0,   0,     0,  63,    220,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   416,     -1,  60,   39,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  60,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   418,     -1,  60,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_08[] = {
	CG_FRAME(     3,          0,    0,    0,   125,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   217, 0x3010,   1,    0,   0,     0,   0,     0,  35,    220,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   219,     -1,   1,   40,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 15: pl02_sp20 */
const Sint32 pl02_own_15[] = {
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0, 129,    100,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0, 133,    100,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0, 160,    100,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    100,     0,      0,    0,     0 ),
};

/* own 9: pl02_sp50 */
const Sint32 pl02_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 64: pl02_sp52 */
const Sint32 pl02_own_64[] = {
	CG_FRAME(     4,          0,    0,   60,   374, 0x300a,  24,   41,   0,     0,   0,     0,  66,    220,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,   80,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,  100,   376,     -1,  24,   42,   0,     0,   0,     0,   0,    220,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,  120,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0, -116,   378, 0x300a,  24,   43,   0,     0,   0,     0,   0,    220,     0,      0,    7,     0 ),
	CG_FRAME(     4,          0,    0,  -96,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,  -76,   379,     -1,  24,   44,   0,     0,   0,     0,   0,    220,     0,      0,    9,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,   40,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,   10,     0 ),
	CG_NEXT( pl02_own_64 ),
};

/* own 11: pl02_sp50 */
const Sint32 pl02_own_11[] = {
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 65: pl02_sp52 */
const Sint32 pl02_own_65[] = {
	CG_FRAME(     2,          0,    0,   60,   374, 0x300a,  24,   45,   0,     0,   0,     0,  66,    220,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,   80,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,  100,   376,     -1,  24,   46,   0,     0,   0,     0,   0,    220,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,  120,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0, -116,   378, 0x300a,  24,   47,   0,     0,   0,     0,   0,    220,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,  -96,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,  -76,   379,     -1,  24,   48,   0,     0,   0,     0,   0,    220,     0,      0,    9,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    1,   40,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,   10,     0 ),
	CG_NEXT( pl02_own_65 ),
};

const Sint32 pl02_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_66[] = {
	CG_FRAME(     1,          0,    0,   60,   374, 0x300a,  24,   49,   0,     0,   0,     0,  66,    220,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,   80,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,  100,   376,     -1,  24,   50,   0,     0,   0,     0,   0,    220,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,  120,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0, -116,   378, 0x300a,  24,   51,   0,     0,   0,     0,   0,    220,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,  -96,   375, 0x1023,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,  -76,   379,     -1,  24,   52,   0,     0,   0,     0,   0,    220,     0,      0,    9,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    1,   40,   377,     -1,  24,    0,   0,     0,   0,     0,   0,    220,     0,      0,   10,     0 ),
	CG_NEXT( pl02_own_66 ),
};

/* own 10: pl02_sp52 */
const Sint32 pl02_own_10[] = {
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 12: pl02_sp52 */
const Sint32 pl02_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_14[] = {
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 28: pl02_sp00 */
const Sint32 pl02_own_28[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  18,    0,   0,     0,   0,     0,   1,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115, 0x301b,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x1336,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  18,    0,   0,     0,   0,     0,   1,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392, 0x1336,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   393,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    1,   394,     -1,  36,  149,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 34: pl02_sp00 */
const Sint32 pl02_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  18,    0,   0,     0,   0,     0,   1,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115, 0x301b,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392, 0x1336,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   393,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    1,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 29: pl02_sp01 */
const Sint32 pl02_own_29[] = {
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  87,   57,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   56,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_29 ),
};

const Sint32 pl02_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   58,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   399,     -1,  87,   59,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_32 ),
};

/* own 35: pl02_sp01 */
const Sint32 pl02_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  87,   61,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   60,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_35 ),
};

/* own 74: pl02_sp00 */
const Sint32 pl02_own_74[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  18,    0,   0,     0,   0,     0,   1,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115, 0x301b,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x1336,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  36,  148,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 75: pl02_sp00 */
const Sint32 pl02_own_75[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  18,    0,   0,     0,   0,     0,   1,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115, 0x301b,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,  18,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392, 0x1336,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   393,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394,     -1,  36,  150,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    1,   394,     -1,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 76: pl02_sp01 */
const Sint32 pl02_own_76[] = {
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   56,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   399,     -1,  87,   57,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_76 ),
};

/* own 77: pl02_sp01 */
const Sint32 pl02_own_77[] = {
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   60,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   399,     -1,  87,   61,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_77 ),
};

/* own 30: pl02_sp04, pl02_sp14 */
const Sint32 pl02_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   403, 0x1336,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408, 0x1340,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 33: pl02_sp14 */
const Sint32 pl02_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   403, 0x1336,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408, 0x1340,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 36: pl02_sp04, pl02_sp14 */
const Sint32 pl02_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   403, 0x1336,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   2,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408, 0x1340,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 37: pl02_sp60 */
const Sint32 pl02_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   115, 0x301b,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   118,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   118,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 41: pl02_sp60 */
const Sint32 pl02_own_41[] = {
	CG_FRAME(     2,          0,    0,    0,   115, 0x301b,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   118,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 38: pl02_sp61 */
const Sint32 pl02_own_38[] = {
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   63,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_38_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  87,   62,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   395,     -1,  87,   63,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_38_loop ),
};

const Sint32 pl02_own_40[] = {
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  87,   64,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   395,     -1,  87,   65,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 42: pl02_sp61 */
const Sint32 pl02_own_42[] = {
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  87,   67,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   399,     -1,  87,   66,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   400,     -1,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   401,     -1,  88,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402, 0x1024,  87,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   395,     -1,  87,   67,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_42 ),
};

/* own 43: pl02_sp62 */
const Sint32 pl02_own_43[] = {
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_43_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   409,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   410,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_43_loop ),
};

/* own 44: pl02_sp62 */
const Sint32 pl02_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   114,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 45: pl02_sp64 */
const Sint32 pl02_own_45[] = {
	CG_FRAME(     2,          0,    0,    0,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   124,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   122,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 68: pl02_sp10 (68 + atck_level) */
const Sint32 pl02_own_68[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   116,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   391,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   392, 0x301e,  16,    0,   0,     0,   0,     0,   2,    220,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,    1,   393,     -1,  16,    0,   0,     0,   0,     0, 105,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x301c,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  36,  158,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_68_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  159,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   399,     -1,  95,  160,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_68_loop ),
};

const Sint32 pl02_own_69[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   116,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   391,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   392, 0x301e,  16,    0,   0,     0,   0,     0,   2,    220,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,    1,   393,     -1,  16,    0,   0,     0,   0,     0, 105,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x301c,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  36,  158,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_69_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  165,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   399,     -1,  95,  166,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_69_loop ),
};

const Sint32 pl02_own_70[] = {
	CG_FRAME(     2,          0,    0,    0,   104,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   116,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   391,     -1,  16,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   392, 0x301e,  16,    0,   0,     0,   0,     0,   2,    220,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    0,    1,   393,     -1,  16,    0,   0,     0,   0,     0, 105,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x301c,  36,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,  36,  158,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_70_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  167,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   399,     -1,  95,  168,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_70_loop ),
};

/* own 71: pl02_sp13 (71 + atck_level) */
const Sint32 pl02_own_71[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402, 0x300a,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  163,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  95,  164,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   399,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_69 ),
};

const Sint32 pl02_own_72[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402, 0x300a,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  169,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  95,  170,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   399,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_72 ),
};

const Sint32 pl02_own_73[] = {
	CG_FRAME(     1,          0,    0,    0,   400,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402, 0x300a,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1024,  95,  171,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   396,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  96,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   398, 0x1024,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  95,  172,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   399,     -1,  95,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_73 ),
};

const Sint32 pl02_own_16[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  63,  144,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x3019,  64,  144,   1,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   417, 0x3028,  64,  144,   1,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   419,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_17[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  63,  144,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416,     -1,  64,  144,   1,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   417,     -1,  64,  144,   1,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    27,          0,    0,    0,   419,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  63,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  63,  144,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   416, 0x3019,  64,  144,   1,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   417, 0x3028,  64,  144,   1,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    28,          0,    0,    0,   419,     -1,  64,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 19: pl02_sp70 */
const Sint32 pl02_own_19[] = {
	CG_FRAME(     4,          0,    0,    1,   122,     -1,  16,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380, 0x133c,  99,   68,   2,     0,   0,     0,   7,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x301a,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x302a,  91,    0,   2,     0,   1,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  91,   69,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302a,  91,    0,   2,     0,   2,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  91,   70,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_19_loop ),
};

const Sint32 pl02_own_21[] = {
	CG_FRAME(     3,          0,    0,    1,   122,     -1,  16,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380, 0x133c,  16,   71,   2,     0,   0,     0,   7,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x301a,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x302a,  91,    0,   2,     0,   1,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  91,   72,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302a,  91,    0,   2,     0,   2,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  91,   73,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302a,  91,    0,   2,     0,   1,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  91,   74,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_21_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_21_loop ),
};

/* own 23: pl02_sp70 */
const Sint32 pl02_own_23[] = {
	CG_FRAME(     2,          0,    0,    1,   122,     -1,  16,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380, 0x133c,  16,   75,   2,     0,   0,     0,   7,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x301a,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x302a,  91,    0,   2,     0,   1,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  91,   76,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302a,  91,    0,   2,     0,   2,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  91,   77,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x302a,  91,    0,   2,     0,   1,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,  91,   78,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  91,    0,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302a,  91,    0,   2,     0,   2,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  91,   79,   2,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_23_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,  89,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_NEXT( pl02_own_23_loop ),
};

/* own 20: pl02_sp73 */
const Sint32 pl02_own_20[] = {
	CG_FRAME(     3,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_22[] = {
	CG_FRAME(     5,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 24: pl02_sp73 */
const Sint32 pl02_own_24[] = {
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

/* own 25: pl02_sp40 (25 + atck_level) */
const Sint32 pl02_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   220, 0x301e,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   221,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   222,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   223,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   278, 0x301f,  23,    0,   0,     0,   0,     0,   1,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   279, 0x133c,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276, 0x1024,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  76,   80,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275, 0x1023,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   374,     -1,   1,   81,   0,     0,   0,     0,   0,    244,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376,     -1,   1,   82,   0,     0,   0,     0,   0,    244,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,   378,     -1,   1,   83,   0,     0,   0,     0,   0,    244,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   84,   0,     0,   0,     0,   0,    244,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,   10,     0 ),
	CG_FRAME(    10,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   220, 0x301e,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   221,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   222,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   223,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   278, 0x301f,  23,    0,   0,     0,   0,     0,   1,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   279, 0x133c,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276, 0x1024,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  76,   85,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1024,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,  76,   86,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275, 0x1023,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   374,     -1,   1,   87,   0,     0,   0,     0,   0,    244,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376,     -1,   1,   88,   0,     0,   0,     0,   0,    244,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,   378,     -1,   1,   89,   0,     0,   0,     0,   0,    244,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   90,   0,     0,   0,     0,   0,    244,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,   10,     0 ),
	CG_FRAME(     9,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   220, 0x301e,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   221,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   222,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   223,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   278, 0x301f,  23,    0,   0,     0,   0,     0,   1,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   279, 0x133c,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276, 0x1024,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  76,   91,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1024,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,  76,   92,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   278,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1023,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   277,     -1,  76,   93,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   276,     -1,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275, 0x1023,  23,    0,   0,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   374,     -1,   1,   94,   0,     0,   0,     0,   0,    244,     0,      0,    3,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    4,     0 ),
	CG_FRAME(     1,          0,    0,    0,   376,     -1,   1,   95,   0,     0,   0,     0,   0,    244,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   377, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    6,     0 ),
	CG_FRAME(     1,          0,    0,    0,   378,     -1,   1,   96,   0,     0,   0,     0,   0,    244,     0,      0,    7,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x1023,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,    8,     0 ),
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,   97,   0,     0,   0,     0,   0,    244,     0,      0,    9,     0 ),
	CG_FRAME(     3,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,   10,     0 ),
	CG_FRAME(     8,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_48[] = {
	CG_FRAME(     2,          0,    0,    1,   427,     -1,  67,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   429,     -1,  64,    0,   0,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  64,  155,   0,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  64,  155,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   419,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_49[] = {
	CG_FRAME(     3,          0,    0,    1,   427,     -1,  67,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   429,     -1,  64,    0,   0,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  64,  156,   0,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  64,  156,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    17,          0,    0,    0,   419,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_50[] = {
	CG_FRAME(     4,          0,    0,    1,   427,     -1,  67,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   429,     -1,  64,    0,   0,     0,   0,     0,  62,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  64,  157,   0,     0,   0,     0,  11,    220,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  64,  157,   0,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   419,     -1,  64,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    1,   129, 0x3020,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130, 0x301a,   1,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380, 0x133c,  65,   98,   2,     0,   0,     0,   7,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,   99,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  100,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  101,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  102,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  103,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  104,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   104,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    1,   129, 0x3020,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130, 0x301a,   1,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380, 0x133c,  65,  105,   2,     0,   0,     0,   7,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  106,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  107,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  108,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  109,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  110,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  111,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  112,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   104,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    1,   129, 0x3020,  16,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130, 0x301a,   1,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380, 0x133c,  65,  113,   2,     0,   0,     0,   7,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  114,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  115,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  116,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  117,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  118,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  119,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   381,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382, 0x302a,  65,    0,   2,     0,   1,     0,   0,    244,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,  120,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,  65,    0,   2,     0,   0,     0,   0,    244,     0,      0,   15,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x302a,  65,    0,   2,     0,   2,     0,   0,    244,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  65,  121,   2,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   104,     -1,  89,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_52[] = {
	CG_FRAME(     5,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

const Sint32 pl02_own_56[] = {
	CG_FRAME(     3,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

/* own 57: pl02_sp90 */
const Sint32 pl02_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   421,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   20,     0 ),
	CG_FRAME(    46,          0,    0,    1,   421, 0x301c,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    1,   422,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    1,   423,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   22,     0 ),
	CG_FRAME(     1,          0,    0,    1,   424,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   23,     0 ),
	CG_FRAME(     1,          0,    0,    1,   425,     -1,  16,    0,   0,     0,   0,     0,   0,    244,     0,      0,   24,     0 ),
	CG_FRAME(     1,          0,    0,    0,   425, 0x301d,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,   25,     0 ),
	CG_FRAME(     1,          0,    0,    0,   426,     -1,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,   26,     0 ),
	CG_FRAME(     1,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,   26,     0 ),
	CG_FRAME(     1,          0,    0,    0,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    244,     0,      0,   26,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   429, 0x3029,  94,    0,   0,     0,   0,     0,  63,    244,     0,      0,   27,     0 ),
};

/* own 58: pl02_sp93 */
const Sint32 pl02_own_58[] = {
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  122,   0,     0,   0,     0,   0,    244,     0,      0,   28,     1 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  123,   0,     0,   0,     0,   0,    244,     0,      0,   28,     2 ),
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  124,   0,     0,   0,     0,   0,    244,     0,      0,   28,     3 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   431,     -1,  94,  125,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_NEXT( pl02_own_58 ),
};

/* own 59: pl02_sp94 */
const Sint32 pl02_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,  126,   0,     0,   0,     0,   0,    244,     0,      0,   29,     6 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   30,     7 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   31,     8 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   32,     9 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    10 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    11 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    12 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

/* own 60: pl02_sp93 */
const Sint32 pl02_own_60[] = {
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  127,   0,     0,   0,     0,   0,    244,     0,      0,   28,     1 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  128,   0,     0,   0,     0,   0,    244,     0,      0,   28,     2 ),
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  129,   0,     0,   0,     0,   0,    244,     0,      0,   28,     3 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  130,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  131,   0,     0,   0,     0,   0,    244,     0,      0,   28,     5 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   431,     -1,  94,  132,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_NEXT( pl02_own_60 ),
};

/* own 61: pl02_sp94 */
const Sint32 pl02_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,  133,   0,     0,   0,     0,   0,    244,     0,      0,   29,     6 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   30,     7 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   31,     8 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   32,     9 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    10 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    11 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    12 ),
	CG_FRAME(     3,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

/* own 62: pl02_sp93 */
const Sint32 pl02_own_62[] = {
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  134,   0,     0,   0,     0,   0,    244,     0,      0,   28,     1 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  135,   0,     0,   0,     0,   0,    244,     0,      0,   28,     2 ),
	CG_FRAME(     4,          0,    1,    1,   430,     -1,  94,  136,   0,     0,   0,     0,   0,    244,     0,      0,   28,     3 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  137,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  138,   0,     0,   0,     0,   0,    244,     0,      0,   28,     5 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  139,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_FRAME(     4,          0,    1,    0,   430,     -1,  94,  140,   0,     0,   0,     0,   0,    244,     0,      0,   28,     5 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,  94,  141,   0,     0,   0,     0,   0,    244,     0,      0,   28,     4 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   430,     -1,  94,  142,   0,     0,   0,     0,   0,    244,     0,      0,   28,     5 ),
	CG_NEXT( pl02_own_62 ),
};

/* own 63: pl02_sp94 */
const Sint32 pl02_own_63[] = {
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,  143,   0,     0,   0,     0,   0,    244,     0,      0,   29,     6 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   30,     7 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   31,     8 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,   32,     9 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    10 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    11 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  94,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,    12 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,    244,     0,      0,    0,     0 ),
};

/* own 67: pl02_nage_int */
const Sint32 pl02_own_67[] = {
	CG_FRAME(     4,          0,    0,    0,   439, 0x300f,   0,    0,   3,     0,   0,     0,   0,    220,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   0,    0,   3,     0,   0,     0,  56,    220,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   0,    0,   3,     0,   0,     0,   0,    220,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   0,    0,   3,     0,   0,     0,   0,    220,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,   0,    0,   3,     0,   0,     0,   0,    220,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   0,    0,   3,     0,   0,     0,   0,    220,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   0,    0,   3,     0,   0,     0,   0,    220,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   0,    0,   3,     0,   0,     0,   0,    220,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   0,    0,   3,     0,   0,     0,   0,    220,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448, 0x1024,   0,    0,   3,     0,   0,     0,  98,    220,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   449, 0x300a,   0,    0,   3,     0,   0,     0,   0,    220,    15,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   450,     -1,   0,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   451,     -1,   0,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0,   0,    220,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   460,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   487,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   488,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   489,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   490,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   476,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   478,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   479,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   480,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   481,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_00 ),
};

const Sint32 pl02_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  66,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  67,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl02_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  66,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_01_loop ),
};

const Sint32 pl02_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   456,     -1,  67,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457,     -1,  68,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  67,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl02_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  66,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl02_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  68,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   458,     -1,  68,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   457,     -1,  68,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,  67,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl02_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  66,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_03_loop ),
};

const Sint32 pl02_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   459,     -1,  69,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  70,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl02_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   459,     -1,  69,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl02_dm_04_loop ),
};

const Sint32 pl02_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  70,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,  71,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  70,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl02_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   459,     -1,  69,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl02_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl02_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  71,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   462,     -1,  71,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   461,     -1,  71,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  70,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl02_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   459,     -1,  69,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl02_dm_06_loop ),
};

const Sint32 pl02_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      9,    0,     0 ),
};

const Sint32 pl02_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   464,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      8,    0,     0 ),
	CG_NEXT( pl02_dm_07_loop ),
};

const Sint32 pl02_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,  73,    0,   3,     0,   0,     0,   0,     52,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      9,    0,     0 ),
};

const Sint32 pl02_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   464,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      8,    0,     0 ),
	CG_NEXT( pl02_dm_08_loop ),
};

const Sint32 pl02_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  73,    0,   3,     0,   0,     0,   0,     52,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   467,     -1,  73,    0,   3,     0,   0,     0,   0,     52,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   466,     -1,  73,    0,   3,     0,   0,     0,   0,     52,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      9,    0,     0 ),
};

const Sint32 pl02_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   464,     -1,  72,    0,   3,     0,   0,     0,   0,     52,     0,      8,    0,     0 ),
	CG_NEXT( pl02_dm_09_loop ),
};

const Sint32 pl02_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   461,     -1,  71,    0,   3,     0,   0,     0,   0,     52,     0,      6,    0,     0 ),
};

const Sint32 pl02_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   476,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl02_dm_20[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   480,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl02_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   481,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl02_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   482,     -1,   8,    0,   3,     0,   0,    -1,   0,     52,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl02_dm_27[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,   482,     -1,   8,    0,   3,     0,   0,    -1, 160,     52,     0,     12,    0,     0 ),
};

const Sint32 pl02_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   463,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   476,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   116,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   115,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   112,     -1,   7,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_24_loop ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl02_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,   131,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl02_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0, 132,     52,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0, 128,     52,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0, 132,     52,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0, 128,     52,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_26 ),
};

const Sint32 pl02_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl02_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   478,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl02_dm_33_loop ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl02_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     13,    0,     0 ),
};

const Sint32 pl02_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   476,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     14,    0,     0 ),
};

const Sint32 pl02_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     15,    0,     0 ),
};

const Sint32 pl02_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   478,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     16,    0,     0 ),
};

const Sint32 pl02_dm_42[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   479,     -1,   4,    0,   3,     0,   0,     0,   0,     52,     0,     17,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl02_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   136,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl02_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   185,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   187,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   226,     -1,   3,    0,   5,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   3,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   228,     -1,   3,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_45_loop ),
};

const Sint32 pl02_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   469,     -1,   8,    0,   3,     0,   0,    -1,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   468,     -1,   8,    0,   3,     0,   0,    -1,   0,     52,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_27 ),
};

/* dm 47: dm_kuzure */
const Sint32 pl02_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   493, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   131,     -1,   6,    0,   3,     0,   0,     0, 160,     52,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     52,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   122,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl02_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   493, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl02_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl02_dm_48_loop ),
};

const Sint32 *const pl02_shot_tbl[] = {
	pl02_shot_00, pl02_shot_01, pl02_shot_02, pl02_shot_03, pl02_shot_04, pl02_shot_05,
	pl02_shot_06, pl02_shot_07, pl02_shot_08, 0,
};

const Sint32 pl02_shot_08[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_00[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_00_loop ),
};

const Sint32 pl02_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_01_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_01_loop ),
};

const Sint32 pl02_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_02_loop[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_02_loop ),
};

const Sint32 pl02_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_03_loop ),
};

const Sint32 pl02_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0,     1, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     0,          0,    0,    0, -32767, 0x0000, 255,  255, 255,   255,   1,     2,   0,      0,     0,      0,    0,     0 ),
	0x00000000,
	0x00007704,
};

const Sint32 pl02_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_05 ),
};

const Sint32 pl02_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    -1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_06 ),
};

const Sint32 pl02_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl02_shot_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl02_shot_07_loop ),
};

const Sint32 pl02_unused_00[] = {	/* nothing reaches it */
	0x00007a04,
	0x00000000,
	0x000040ff,
	0x00007e60,
	0x00000001,
	0x00000000,
	0x00000000,
};

const Sint32 *const pl02_ef_tbl[] = {
	pl02_ef_00, pl02_ef_01, pl02_ef_02, pl02_ef_03, pl02_ef_04, pl02_ef_05,
	pl02_ef_06, pl02_ef_07, pl02_ef_08, pl02_ef_09, pl02_ef_10, pl02_ef_11,
	pl02_ef_12, pl02_ef_13, pl02_ef_14, pl02_ef_15, pl02_ef_16, pl02_ef_17,
	pl02_ef_18, pl02_ef_19, pl02_ef_20, pl02_ef_21, pl02_ef_22, pl02_ef_23,
	pl02_ef_24, pl02_ef_25, pl02_ef_26, pl02_ef_27, pl02_ef_28, pl02_ef_29,
	pl02_ef_30, pl02_ef_31, pl02_ef_32, pl02_ef_33, pl02_ef_34, pl02_ef_35,
	pl02_ef_36, pl02_ef_37, pl02_ef_38, pl02_ef_39, pl02_ef_40, pl02_ef_41,
	pl02_ef_42, pl02_ef_43, pl02_ef_44, pl02_ef_45, pl02_ef_46, pl02_ef_47,
	pl02_ef_48, 0, pl02_ef_00, pl02_ef_01, pl02_ef_02, pl02_ef_03,
	pl02_ef_04, pl02_ef_05, pl02_ef_06, pl02_ef_07, pl02_ef_08, pl02_ef_09,
	pl02_ef_10, pl02_ef_11, pl02_ef_12, pl02_ef_13, pl02_ef_14, pl02_ef_15,
	pl02_ef_16, pl02_ef_17, pl02_ef_18, pl02_ef_19, pl02_ef_20, pl02_ef_21,
	pl02_ef_22, pl02_ef_23, pl02_ef_24, pl02_ef_25, pl02_ef_26, pl02_ef_27,
	pl02_ef_28, pl02_ef_29, pl02_ef_30, pl02_ef_31, pl02_ef_32, 0,
	pl02_ef_00, pl02_ef_33, pl02_ef_34, pl02_ef_35, pl02_ef_36, pl02_ef_37,
	pl02_ef_38, pl02_ef_39, pl02_ef_40, pl02_ef_41, pl02_ef_42, pl02_ef_43,
	pl02_ef_44, 0,
};

const Sint32 pl02_ef_00[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    83,     -1 ),
	CG_NEXT( pl02_ef_00 ),
};

const Sint32 pl02_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl02_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl02_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl02_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl02_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl02_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl02_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl02_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl02_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl02_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1 ),
};

const Sint32 pl02_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    10,     -1 ),
};

const Sint32 pl02_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl02_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    12,     -1 ),
};

const Sint32 pl02_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl02_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    14,     -1 ),
};

const Sint32 pl02_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    15,     -1 ),
};

const Sint32 pl02_ef_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    16,     -1 ),
};

const Sint32 pl02_ef_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    17,     -1 ),
};

const Sint32 pl02_ef_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0, 32352, 0x0000 ),
};

const Sint32 pl02_ef_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    50,     -1 ),
};

const Sint32 pl02_ef_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    51,     -1 ),
};

const Sint32 pl02_ef_22[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    52,     -1 ),
};

const Sint32 pl02_ef_23[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    53,     -1 ),
};

const Sint32 pl02_ef_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl02_ef_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    55,     -1 ),
};

const Sint32 pl02_ef_26[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    56,     -1 ),
};

const Sint32 pl02_ef_27[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    57,     -1 ),
};

const Sint32 pl02_ef_28[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    59,     -1 ),
	CG_NEXT( pl02_ef_28 ),
};

const Sint32 pl02_ef_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    58,     -1 ),
};

const Sint32 pl02_ef_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    59,     -1 ),
};

const Sint32 pl02_ef_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    60,     -1 ),
};

const Sint32 pl02_ef_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    61,     -1 ),
};

const Sint32 pl02_ef_33[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
};

const Sint32 pl02_ef_33_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    62,     -1 ),
	CG_NEXT( pl02_ef_33_loop ),
};

const Sint32 pl02_ef_34[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
};

const Sint32 pl02_ef_34_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    68,     -1 ),
	CG_NEXT( pl02_ef_34_loop ),
};

const Sint32 pl02_ef_35[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
};

const Sint32 pl02_ef_35_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1 ),
	CG_NEXT( pl02_ef_35_loop ),
};

const Sint32 pl02_ef_36[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
};

const Sint32 pl02_ef_36_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    62,     -1 ),
	CG_NEXT( pl02_ef_36_loop ),
};

const Sint32 pl02_ef_37[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
};

const Sint32 pl02_ef_37_loop[] = {
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    63,     -1 ),
	CG_NEXT( pl02_ef_37_loop ),
};

const Sint32 pl02_ef_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl02_ef_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl02_ef_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1 ),
};

const Sint32 pl02_ef_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl02_ef_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1 ),
};

const Sint32 pl02_ef_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl02_ef_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    77,     -1 ),
};

const Sint32 pl02_ef_45[] = {
	CG_FRAME(     8,          0,    0,    0,   260,     -1,   3,   64,   0,     0,   5,     1, 255,    255,   244,    125,    0,     0 ),
};

const Sint32 pl02_ef_46[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   262,     -1 ),
	CG_EF_FRAME(    40,          0,    0,    0,   263,     -1 ),
};

const Sint32 pl02_ef_46_loop[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   263,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   264,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   265,     -1 ),
	CG_NEXT( pl02_ef_46_loop ),
};

const Sint32 pl02_ef_47[] = {
	CG_EF_FRAME(     5,          0,    0,    0,   266,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(     5, FRAME_LOOP,    0,    0,   269,     -1 ),
	CG_NEXT( pl02_ef_47 ),
};

const Sint32 pl02_ef_48[] = {
	CG_FRAME(     5,  FRAME_END,    0,    0,   264,     -1,   2,    0,   1,     0, 255,    -1, 255,    255,     0,      0,    0,     0 ),
};
