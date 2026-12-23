/* Rugal (fighter 25): the animations, PL19_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl19_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl19_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl19.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl19_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl19_shot_NN, pl19_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl19_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl19_hit.c)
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

extern const Sint32 pl19_nml_00[], pl19_nml_01[], pl19_nml_02[], pl19_nml_03[], pl19_nml_04[], pl19_nml_05[],
	pl19_nml_06[], pl19_nml_06_loop[], pl19_nml_07[], pl19_nml_08[], pl19_nml_09[], pl19_nml_09_loop[],
	pl19_nml_10[], pl19_nml_11[], pl19_nml_12[], pl19_nml_12_loop[], pl19_nml_13[], pl19_nml_14[],
	pl19_nml_15[], pl19_nml_15_loop[], pl19_nml_16[], pl19_nml_16_loop[], pl19_nml_17[], pl19_nml_17_loop[],
	pl19_own_70[], pl19_own_70_loop[], pl19_nml_18[], pl19_nml_51[], pl19_nml_19[], pl19_nml_19_loop[],
	pl19_nml_32[], pl19_nml_34[], pl19_nml_37[], pl19_nml_33[], pl19_nml_35[], pl19_nml_21[], pl19_nml_22[],
	pl19_nml_23[], pl19_nml_23_loop[], pl19_nml_24[], pl19_nml_25[], pl19_nml_26[], pl19_nml_26_loop[],
	pl19_nml_30[], pl19_nml_30_loop[], pl19_nml_31[], pl19_nml_31_loop[], pl19_nml_39[], pl19_nml_39_loop[],
	pl19_nml_40[], pl19_nml_36[], pl19_nml_68[], pl19_nml_67[], pl19_nml_64[], pl19_nml_66[], pl19_nml_44[],
	pl19_nml_45[], pl19_nml_42[], pl19_dm_00[], pl19_dm_01[], pl19_dm_01_loop[], pl19_dm_02[],
	pl19_dm_02_loop[], pl19_dm_03[], pl19_dm_03_loop[], pl19_dm_04[], pl19_dm_04_loop[], pl19_dm_05[],
	pl19_dm_05_loop[], pl19_dm_06[], pl19_dm_06_loop[], pl19_dm_07[], pl19_dm_07_loop[], pl19_dm_08[],
	pl19_dm_08_loop[], pl19_dm_09[], pl19_dm_09_loop[], pl19_dm_34[], pl19_dm_19[], pl19_dm_19_loop[],
	pl19_dm_20[], pl19_dm_21[], pl19_dm_22[], pl19_dm_27[], pl19_dm_32[], pl19_dm_32_loop[], pl19_dm_33[],
	pl19_dm_33_loop[], pl19_nml_52[], pl19_dm_44[], pl19_dm_23[], pl19_dm_23_loop[], pl19_dm_46[],
	pl19_dm_36[], pl19_dm_37[], pl19_dm_39[], pl19_dm_41[], pl19_dm_42[], pl19_dm_24[], pl19_dm_24_loop[],
	pl19_dm_26[], pl19_dm_25[], pl19_dm_25_loop[], pl19_dm_47[], pl19_dm_47_loop[], pl19_dm_48[],
	pl19_dm_48_loop[], pl19_atck_00[], pl19_atck_02[], pl19_atck_03[], pl19_atck_04[], pl19_atck_05[],
	pl19_atck_06[], pl19_atck_07[], pl19_atck_08[], pl19_atck_09[], pl19_atck_10[], pl19_atck_11[],
	pl19_atck_12[], pl19_atck_16[], pl19_atck_13[], pl19_atck_17[], pl19_atck_14[], pl19_atck_18[],
	pl19_atck_15[], pl19_atck_19[], pl19_nml_27[], pl19_own_00[], pl19_own_00_loop[], pl19_own_02[],
	pl19_own_02_loop[], pl19_own_03[], pl19_own_03_loop[], pl19_own_04[], pl19_own_04_loop[], pl19_own_06[],
	pl19_own_07[], pl19_own_08[], pl19_own_08_loop[], pl19_own_10[], pl19_own_12[], pl19_unused_00[],
	pl19_own_14[], pl19_own_14_loop[], pl19_own_16[], pl19_own_16_loop[], pl19_own_18[], pl19_own_18_loop[],
	pl19_own_20[], pl19_nml_54[], pl19_nml_55[], pl19_nml_56[], pl19_own_23[], pl19_own_23_loop[],
	pl19_own_24[], pl19_own_24_loop[], pl19_own_25[], pl19_own_31[], pl19_own_26[], pl19_own_27[],
	pl19_own_27_loop[], pl19_own_59[], pl19_own_59_loop[], pl19_own_28[], pl19_own_28_loop[], pl19_own_29[],
	pl19_own_29_loop[], pl19_own_30[], pl19_own_30_loop[], pl19_own_65[], pl19_own_67[], pl19_own_68[],
	pl19_own_60[], pl19_own_61[], pl19_own_61_loop[], pl19_own_71[], pl19_own_71_loop[], pl19_own_69[],
	pl19_own_69_loop[], pl19_own_66[], pl19_own_66_loop[], pl19_own_62[], pl19_own_62_loop[], pl19_own_63[],
	pl19_own_63_loop[], pl19_own_64[], pl19_own_64_loop[], pl19_own_32[], pl19_own_33[], pl19_own_34[],
	pl19_own_35[], pl19_own_35_loop[], pl19_own_36[], pl19_own_36_loop[], pl19_own_37[], pl19_own_37_loop[],
	pl19_own_38[], pl19_own_38_loop[], pl19_own_39[], pl19_own_40[], pl19_own_41[], pl19_own_41_loop[],
	pl19_own_42[], pl19_own_42_loop[], pl19_own_43[], pl19_own_43_loop[], pl19_own_45[], pl19_own_45_loop[],
	pl19_own_46[], pl19_own_46_loop[], pl19_own_47[], pl19_own_47_loop[], pl19_own_48[], pl19_own_48_loop[],
	pl19_own_49[], pl19_own_51[], pl19_own_52[], pl19_own_53[], pl19_own_54[], pl19_own_55[],
	pl19_own_55_loop[], pl19_own_56[], pl19_own_56_loop[], pl19_unused_01[], pl19_own_57[], pl19_own_58[],
	pl19_unused_02[], pl19_ef_00[], pl19_ef_02[], pl19_ef_03[], pl19_ef_04[], pl19_ef_05[], pl19_ef_06[],
	pl19_ef_07[], pl19_ef_09[], pl19_ef_10[], pl19_ef_08[], pl19_ef_11[], pl19_ef_12[], pl19_ef_12_loop[],
	pl19_ef_13[], pl19_ef_13_loop[], pl19_ef_14[], pl19_ef_15[], pl19_ef_16[], pl19_ef_17[], pl19_ef_18[],
	pl19_ef_19[], pl19_ef_20[], pl19_ef_21[], pl19_ef_22[], pl19_ef_23[], pl19_ef_24[], pl19_ef_25[],
	pl19_ef_26[], pl19_ef_27[], pl19_ef_28[], pl19_ef_29[], pl19_ef_30[], pl19_ef_31[], pl19_ef_32[],
	pl19_ef_33[], pl19_ef_34[], pl19_ef_35[], pl19_ef_36[], pl19_ef_37[], pl19_ef_38[], pl19_ef_39[],
	pl19_ef_40[], pl19_ef_41[], pl19_ef_42[], pl19_ef_43[], pl19_ef_44[], pl19_ef_45[], pl19_ef_46[],
	pl19_ef_47[], pl19_shot_00[], pl19_shot_00_loop[], pl19_shot_02[], pl19_shot_02_loop[], pl19_shot_03[],
	pl19_shot_03_loop[], pl19_shot_04[], pl19_shot_04_loop[], pl19_shot_15[], pl19_shot_06[],
	pl19_shot_06_loop[], pl19_shot_07[], pl19_shot_07_loop[], pl19_shot_08[], pl19_shot_10[], pl19_shot_11[];
extern const Sint32 *const pl19_unk_04[], *const pl19_nml_tbl[], *const pl19_own_tbl[], *const pl19_atck_tbl[],
	*const pl19_dm_tbl[], *const pl19_ef_tbl[], *const pl19_shot_tbl[];
extern const Sint32 *const *const pl19_grp_tbl[];
extern const void *const pl19_char_head[];

const void *const pl19_char_head[] = {
	pl19_grp_tbl, pl19_unk_04, pl19_shot_tbl, pl19_ef_tbl,
};

const Sint32 *const pl19_unk_04[] = {
	pl19_nml_00, pl19_own_23, pl19_own_24, pl19_own_61, pl19_own_66, pl19_own_67,
	pl19_own_68, pl19_own_27, pl19_own_59, pl19_own_57, pl19_own_28, 0,
};

const Sint32 *const *const pl19_grp_tbl[] = {
	pl19_nml_tbl, pl19_dm_tbl, pl19_own_tbl, pl19_atck_tbl, pl19_nml_tbl, pl19_dm_tbl,
	pl19_own_tbl, pl19_atck_tbl, pl19_nml_tbl, pl19_dm_tbl, pl19_own_tbl, pl19_atck_tbl,
};

const Sint32 *const pl19_nml_tbl[] = {
	pl19_nml_00, pl19_nml_01, pl19_nml_02, pl19_nml_03, pl19_nml_04, pl19_nml_05,
	pl19_nml_06, pl19_nml_07, pl19_nml_08, pl19_nml_09, pl19_nml_10, pl19_nml_11,
	pl19_nml_12, pl19_nml_13, pl19_nml_14, pl19_nml_15, pl19_nml_16, pl19_nml_17,
	pl19_nml_18, pl19_nml_19, pl19_nml_18, pl19_nml_21, pl19_nml_22, pl19_nml_23,
	pl19_nml_24, pl19_nml_25, pl19_nml_26, pl19_nml_27, pl19_nml_27, pl19_nml_27,
	pl19_nml_30, pl19_nml_31, pl19_nml_32, pl19_nml_33, pl19_nml_34, pl19_nml_35,
	pl19_nml_36, pl19_nml_37, pl19_nml_34, pl19_nml_39, pl19_nml_40, pl19_nml_02,
	pl19_nml_42, pl19_nml_42, pl19_nml_44, pl19_nml_45, pl19_nml_44, pl19_nml_45,
	pl19_nml_44, pl19_nml_45, pl19_nml_27, pl19_nml_51, pl19_nml_52, pl19_nml_52,
	pl19_nml_54, pl19_nml_55, pl19_nml_56, pl19_nml_56, pl19_nml_27, pl19_nml_27,
	pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_64, pl19_nml_36,
	pl19_nml_66, pl19_nml_67, pl19_nml_68, 0,
};

const Sint32 *const pl19_own_tbl[] = {
	pl19_own_00, pl19_own_00, pl19_own_02, pl19_own_03, pl19_own_04, pl19_own_04,
	pl19_own_06, pl19_own_07, pl19_own_08, pl19_own_08, pl19_own_10, pl19_own_10,
	pl19_own_12, pl19_own_12, pl19_own_14, pl19_own_14, pl19_own_16, pl19_own_16,
	pl19_own_18, pl19_own_18, pl19_own_20, pl19_own_20, pl19_nml_54, pl19_own_23,
	pl19_own_24, pl19_own_25, pl19_own_26, pl19_own_27, pl19_own_28, pl19_own_29,
	pl19_own_30, pl19_own_31, pl19_own_32, pl19_own_33, pl19_own_34, pl19_own_35,
	pl19_own_36, pl19_own_37, pl19_own_38, pl19_own_39, pl19_own_40, pl19_own_41,
	pl19_own_42, pl19_own_43, pl19_own_43, pl19_own_45, pl19_own_46, pl19_own_47,
	pl19_own_48, pl19_own_49, pl19_own_49, pl19_own_51, pl19_own_52, pl19_own_53,
	pl19_own_54, pl19_own_55, pl19_own_56, pl19_own_57, pl19_own_58, pl19_own_59,
	pl19_own_60, pl19_own_61, pl19_own_62, pl19_own_63, pl19_own_64, pl19_own_65,
	pl19_own_66, pl19_own_67, pl19_own_68, pl19_own_69, pl19_own_70, pl19_own_71,
	0,
};

const Sint32 *const pl19_atck_tbl[] = {
	pl19_atck_00, pl19_atck_00, pl19_atck_02, pl19_atck_03, pl19_atck_04, pl19_atck_05,
	pl19_atck_06, pl19_atck_07, pl19_atck_08, pl19_atck_09, pl19_atck_10, pl19_atck_11,
	pl19_atck_12, pl19_atck_13, pl19_atck_14, pl19_atck_15, pl19_atck_16, pl19_atck_17,
	pl19_atck_18, pl19_atck_19, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00,
	pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00, pl19_nml_00,
	pl19_nml_00, pl19_nml_00, 0,
};

const Sint32 *const pl19_dm_tbl[] = {
	pl19_dm_00, pl19_dm_01, pl19_dm_02, pl19_dm_03, pl19_dm_04, pl19_dm_05,
	pl19_dm_06, pl19_dm_07, pl19_dm_08, pl19_dm_09, pl19_nml_21, pl19_nml_22,
	pl19_nml_23, pl19_nml_24, pl19_nml_25, pl19_nml_26, pl19_nml_27, pl19_nml_27,
	pl19_nml_27, pl19_dm_19, pl19_dm_20, pl19_dm_21, pl19_dm_22, pl19_dm_23,
	pl19_dm_24, pl19_dm_25, pl19_dm_26, pl19_dm_27, pl19_dm_19, pl19_dm_21,
	pl19_nml_30, pl19_nml_31, pl19_dm_32, pl19_dm_33, pl19_dm_34, pl19_nml_00,
	pl19_dm_36, pl19_dm_37, pl19_dm_37, pl19_dm_39, pl19_dm_39, pl19_dm_41,
	pl19_dm_42, pl19_nml_52, pl19_dm_44, pl19_nml_00, pl19_dm_46, pl19_dm_47,
	pl19_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl19_win0, pl19_appear1, vs03_appear1, vs0a_appear1, vs0a_appear3, vs1a_appear1, pl_init,
   pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl19_nml_00[] = {
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl19_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl19_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,  17,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,  13,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl19_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0, 103,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0, 107,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl19_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   110,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl19_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   134,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl19_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    79,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl19_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   138,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   139,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   134,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   110,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl19_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl19_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_17_loop ),
};

/* own 70: pl19_sp62 */
const Sint32 pl19_own_70[] = {
	CG_FRAME(     2,          0,    0,    0,   132, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_70_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_70_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl19_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl19_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   130,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl19_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   123,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   124,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   129,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_19_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl19_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl19_spb2; nml 38: pl19_escape1, pl_dash_ism1 */
const Sint32 pl19_nml_34[] = {
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl19_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   157,     -1,  14,    0,   3,     0,   0,     0,  29,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   158,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   160,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   161,     -1,  14,    0,   3,     0,   0,     0,  29,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   164,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl19_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl19_spb2 */
const Sint32 pl19_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl19_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl19_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     1, 148,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     1, 157,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl19_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl19_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl19_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl19_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   149,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl19_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   182,     -1,  12,    0,   3,     0,   0,     0,   5,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   184,     -1,  12,    0,   3,     0,   0,     0, 123,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   186,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl19_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   151,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl19_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl19_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

/* nml 36: pl19_appear0; nml 65: vs0a_appear2 */
const Sint32 pl19_nml_36[] = {
	CG_FRAME(    88,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0xf000,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 68: pl19_appear0 */
const Sint32 pl19_nml_68[] = {
	CG_FRAME(    88,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0xf001,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 67: vs0a_appear0 */
const Sint32 pl19_nml_67[] = {
	CG_FRAME(   -80,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225, 0xf003,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(    52,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228, 0xf002,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: vs1a_appear0 */
const Sint32 pl19_nml_64[] = {
	CG_FRAME(  -124,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226, 0xf004,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    68,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 66: vs03_appear0 */
const Sint32 pl19_nml_66[] = {
	CG_FRAME(     1,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(   124,          0,    0,    0,   224, 0xf001,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   224, 0x102b,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   224, 0x1227,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   148, 0x102e,   1,    0,   3,     0,   0,     1,  21,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     1, 115,     64,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   224, 0x1330,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    21,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   224, 0x1334,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389, 0x3018,   1,    0,   1,     0,   0,     0,  25,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   396, 0x3028,   1,    0,   1,     0,   0,     0,   9,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   402, 0x1053,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   404,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    4,   224, 0x1053,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   239, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0, 103,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   245, 0x3013,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   247, 0x1337,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   247, 0x1337,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl19_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   680,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   681,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   682,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   683,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   684,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   685,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   686,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   687,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   688,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   718,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   717,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   720,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   719,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   697,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   698,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   699,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   700,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   701,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   702,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   703,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   704,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   705,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   706,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   707,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   694,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   695,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   696,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   693,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   693,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   693,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_00 ),
};

const Sint32 pl19_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   680,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   681,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   680,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_01_loop ),
};

const Sint32 pl19_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   681,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   682,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   681,     -1,  17,    0,  22,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   680,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl19_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   682,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   683,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   682,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   681,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl19_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   680,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_03_loop ),
};

const Sint32 pl19_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   684,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   684,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_04_loop ),
};

const Sint32 pl19_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   685,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   686,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   684,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl19_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   686,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   687,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   686,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl19_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   684,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl19_dm_06_loop ),
};

const Sint32 pl19_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   689,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   689,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_07_loop ),
};

const Sint32 pl19_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   691,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   689,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_08_loop ),
};

const Sint32 pl19_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   691,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   692,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   691,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   690,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl19_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   689,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl19_dm_09_loop ),
};

const Sint32 pl19_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   686,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl19_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   698,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl19_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   699,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl19_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl19_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   702,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   703,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl19_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   704,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl19_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl19_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   705,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   706,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl19_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   707,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl19_dm_27 ),
};

const Sint32 pl19_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   688,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   688,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_32_loop ),
};

const Sint32 pl19_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   686,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   718,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   717,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   720,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   719,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   699,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl19_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   700,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl19_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl19_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   148,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,  17,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl19_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   150,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   204,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   206,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   694,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   695,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   696,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_23_loop ),
};

const Sint32 pl19_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   693,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   705,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   706,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl19_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   697,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl19_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   698,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl19_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   699,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl19_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   700,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl19_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   701,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl19_dm_42 ),
};

const Sint32 pl19_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   698,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   699,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   700,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   708,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   709,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   710,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   711,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   129,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   130,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl19_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   712,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   713,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   714,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   715,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   716,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   715,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   714,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   713,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl19_dm_25[] = {
	CG_FRAME(     3,          0,    0,    0,   140,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   141,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   142,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   144,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   145,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   146,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl19_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   680,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   721,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   722,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   723,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   724,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   725,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   727,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   728, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   729,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   730,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   731,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   732,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   705, 0x1332,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   704,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   705,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   706,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   707,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   140,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   141,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   142,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   144,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   145,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   146,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_47_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   151,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl19_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   680,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   721,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   722,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   723,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   724,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   725,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   727,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   728, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   729,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   730,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   731,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   732,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   705, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   704,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   705,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   706,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl19_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   707,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl19_dm_48_loop ),
};

const Sint32 pl19_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271, 0x1120,   1,    0,   0,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,  28,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   273,     -1,  28,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277, 0x1221,   1,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,  29,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,  29,    0,   3,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   281,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,  16,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   305,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   306,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307, 0x1221,   1,    0,   0,     0,   0,     0, 107,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   19,    0,   308,     -1,  30,    6,   0,     0,   0,     0,  21,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  30,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,   312,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0,  99,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  32,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   1,    0,   0,     0,   0,     0, 107,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,  33,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  33,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 107,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,   1,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297,     -1,  34,   21,   4,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  34,   21,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   301,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   303,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_atck_07[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,   1,    0,   0,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  36,   22,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  36,   22,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   330,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl19_sit_p00 */
const Sint32 pl19_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1120,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  37,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  37,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   339,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl19_sit_p00 */
const Sint32 pl19_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348, 0x1221,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   349,     -1,  38,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,  38,    0,   3,     0,   0,     0,   9,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   352,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   354,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl19_sit_k00 */
const Sint32 pl19_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   341, 0x1123,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   342,     -1,  39,   10,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   343,     -1,  39,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   344,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   345,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   345,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl19_sit_k00 */
const Sint32 pl19_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1224,   2,    0,   0,     0,   0,     0,  17,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,  40,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   361,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   362,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   364,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl19_jatck_set */
const Sint32 pl19_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   3,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   366,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 16: pl19_jatck_set */
const Sint32 pl19_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   3,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   3,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   3,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   3,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   366,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 13: pl19_jatck_set */
const Sint32 pl19_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   376,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 17: pl19_jatck_set */
const Sint32 pl19_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   372, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  41,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,  41,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   375,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   376,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 14: pl19_jatck_set */
const Sint32 pl19_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   377,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   3,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 18: pl19_jatck_set */
const Sint32 pl19_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   377,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   3,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   3,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   3,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 15: pl19_jatck_set */
const Sint32 pl19_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   382,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385,     -1,  42,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  42,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  42,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* atck 19: pl19_jatck_set */
const Sint32 pl19_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   382,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385,     -1,  42,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,  42,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,  42,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   388,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_51 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl19_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl19_nml_00 ),
};

const Sint32 pl19_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   389, 0x3018,   1,    0,   1,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   396, 0x3028,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  43,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   405,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_00_loop ),
};

const Sint32 pl19_own_02[] = {
	CG_FRAME(     4,          0,    0,    1,   406, 0x301a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   9,    0,   0,     0,   0,     0,   5,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   408, 0x1024,  44,   59,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  55,   60,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x133c,  56,   61,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3029,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_02_loop ),
};

const Sint32 pl19_own_03[] = {
	CG_FRAME(     2,          0,    0,    1,   406, 0x301a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   9,    0,   0,     0,   0,     0,   5,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   408, 0x1024,   9,   62,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  45,   63,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x133c,  56,   64,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3029,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  56,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_03_loop ),
};

/* own 4: pl19_sp31 (4 + atck_level) */
const Sint32 pl19_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   416,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_04_loop ),
};

const Sint32 pl19_own_06[] = {
	CG_FRAME(     8,          0,    0,    0,   132, 0x1341,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_07[] = {
	CG_FRAME(     7,          0,    0,    0,   132, 0x1341,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   270, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   417, 0x302a,  46,    0,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   418,     -1,  46,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,  46,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   420,     -1,  46,    0,   0,     0,   0,     0, 159,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_08_loop ),
};

/* own 10: pl19_sp22 (10 + atck_level) */
const Sint32 pl19_own_10[] = {
	CG_FRAME(    16,          0,    0,    0,   418,     -1,  46,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_12[] = {
	CG_FRAME(     4,          0,    0,    0,   421, 0x301d,   1,    0,   1,     0,   0,     0, 103,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   426,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   1,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_unused_00 ),
};

/* own 14: pl19_sp11 (14 + atck_level) */
const Sint32 pl19_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_14_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   1,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_14_loop ),
};

const Sint32 pl19_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   431, 0x300f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_16_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   1,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_16_loop ),
};

const Sint32 pl19_own_18[] = {
	CG_FRAME(     1,          0,    0,    0,   436,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_18_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   1,     0,   0,     0, 161,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   439,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_18_loop ),
};

/* own 20: pl19_sp12 (20 + atck_level) */
const Sint32 pl19_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   440, 0x301e,  47,    0,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   441, 0x302c,  48,    0,   1,     0,   0,     0, 123,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   453,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl19_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl19_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl19_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 23: pl19_nage0 */
const Sint32 pl19_own_23[] = {
	CG_FRAME(    15,          0,    0,    0,   585, 0x102d,   1,    0,   3,     0,   0,     0, 123,    208,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    36,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   588, 0x300c,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   588, 0x100e,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   588, 0x100c,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    38,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0, 146,    208,    39,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   588,     -1,   1,    0,   3,     0,   0,     0, 158,    208,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   588,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0, 146,    208,    42,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   588,     -1,   1,    0,   3,     0,   0,     0, 158,    208,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   589,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   590,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   587,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    36,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   591,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    44,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   592,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    45,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   593, 0x1001,   1,    0,   3,     0,   0,     0,   9,    208,    46,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   593, 0x3009,   1,    0,   3,     0,   0,     0,   0,    208,    46,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   594,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   595,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   596,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   597,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_23_loop ),
};

/* own 24: pl19_nage0 */
const Sint32 pl19_own_24[] = {
	CG_FRAME(    15,          0,    0,    0,   598, 0x102d,   1,    0,   3,     0,   0,     0,   0,    208,    47,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   599, 0x3006,   1,    0,   3,     0,   0,     0,   0,    208,    48,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600,     -1,   1,    0,   3,     0,   0,     0,  13,    208,    43,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   601, 0x1021,   1,    0,   3,     0,   0,     0, 115,    208,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   602,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   603,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   604,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    3,    0,   605,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   606,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   607,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   608,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   609,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   609,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_24_loop ),
};

/* own 25: pl19_spa0 */
const Sint32 pl19_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   5,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 31: pl19_sp40 */
const Sint32 pl19_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   1,    0,   1,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   455,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   456, 0x3008,   1,    0,   1,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
};

/* own 26: pl19_sp41 */
const Sint32 pl19_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  49,   24,   1,     0,   0,     0,  25,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459, 0x1336,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  49,   24,   1,     0,   0,     0,  25,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463, 0x1336,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   464,     -1,  49,   24,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_26 ),
};

/* own 27: pl19_sp42 */
const Sint32 pl19_own_27[] = {
	CG_FRAME(    10,          0,    0,    1,   460, 0x301b,   1,    0,   1,     0,   0,     0,   0,    208,    17,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
};

const Sint32 pl19_own_27_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   461,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_NEXT( pl19_own_27_loop ),
};

/* own 59: pl19_sp45 */
const Sint32 pl19_own_59[] = {
	CG_FRAME(     1,          0,    0,    0,   465, 0x1330,   1,    0,   1,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465, 0x3032,   1,    0,   1,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
};

const Sint32 pl19_own_59_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   465,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    21,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   466,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_NEXT( pl19_own_59_loop ),
};

/* own 28: pl19_sp45 */
const Sint32 pl19_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,  21,    208,    31,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   468, 0x1335,   1,    0,   1,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   468, 0x1009,   1,    0,   1,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   469,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_28_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_28_loop ),
};

/* own 29: pl19_sp42 */
const Sint32 pl19_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_29_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_29_loop ),
};

/* own 30: pl19_sp42 */
const Sint32 pl19_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   467, 0x1021,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_30_loop ),
};

/* own 65: pl19_sp70 */
const Sint32 pl19_own_65[] = {
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   455, 0x301c,   9,    0,   0,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   455,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456, 0x300d,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   456,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 67: pl19_sp77 */
const Sint32 pl19_own_67[] = {
	CG_FRAME(     3,          0,    0,    0,   467,     -1,   1,    0,   1,     0,   0,     0,  21,    208,     4,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   468, 0x1335,   1,    0,   1,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   468, 0x1009,   1,    0,   1,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   469,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   470,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   473,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   474,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
};

/* own 68: pl19_sp78 */
const Sint32 pl19_own_68[] = {
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   600, 0x300a,   1,    0,   1,     0,   0,     0, 115,    208,    14,      0,    0,     0 ),
};

/* own 60: pl19_sp73 */
const Sint32 pl19_own_60[] = {
	CG_FRAME(     4,          0,    0,    0,   457,     -1,  49,   30,   0,     0,   0,     0,  29,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459, 0x1336,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  49,   30,   0,     0,   0,     0,  29,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463, 0x1336,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   464,     -1,  49,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_60 ),
};

/* own 61: pl19_sp74 */
const Sint32 pl19_own_61[] = {
	CG_FRAME(     6,          0,    0,    1,   460, 0x300f,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   461, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_61_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_61_loop ),
};

/* own 71: pl19_sp74 */
const Sint32 pl19_own_71[] = {
	CG_FRAME(     6,          0,    0,    1,   460,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   461, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461, 0x300a,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_71_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_71_loop ),
};

/* own 69: pl19_sp79 */
const Sint32 pl19_own_69[] = {
	CG_FRAME(     6,          0,    0,    1,   460, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
};

const Sint32 pl19_own_69_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   461,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_NEXT( pl19_own_69_loop ),
};

/* own 66: pl19_sp77, pl19_sp7a */
const Sint32 pl19_own_66[] = {
	CG_FRAME(     1,          0,    0,    0,   465, 0x3032,   1,    0,   0,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465, 0x1330,   1,    0,   0,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
};

const Sint32 pl19_own_66_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   466,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   466,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   466,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   465,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   466,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_NEXT( pl19_own_66_loop ),
};

/* own 62: pl19_sp7a */
const Sint32 pl19_own_62[] = {
	CG_FRAME(     4,          0,    0,    0,   467, 0x133c,   1,    0,   0,     0,   0,     0,  21,    208,    31,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468, 0x1335,   1,    0,   0,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   469,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_62_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   473,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_62_loop ),
};

/* own 63: pl19_sp74 */
const Sint32 pl19_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   1,    0,   0,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_63_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_63_loop ),
};

/* own 64: pl19_sp74 */
const Sint32 pl19_own_64[] = {
	CG_FRAME(     4,          0,    0,    0,   467, 0x1024,   1,    0,   0,     0,   0,     0,  21,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_64_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_64_loop ),
};

/* own 32: pl19_sp90 (32 + atck_level) */
const Sint32 pl19_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   9,    0,   0,     0,   0,     0,  17,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   565,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   566,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   567,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x3020,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   18,    18 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x3029,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   18,    18 ),
	CG_FRAME(     2,          0,    0,    0,   538, 0x1024,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   19,    19 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   20,    20 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   21,    21 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,   40,   4,     0,   0,     0,   0,    136,     0,      0,   22,    22 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  35,    0,   4,     0,   0,     0,   0,    136,     0,      0,   23,    23 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,   24,    24 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,   25,    25 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  51,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,    26 ),
	CG_FRAME(     2,          0,    0,    0,   546,     -1,  51,   42,   4,     0,   0,     0,   0,    136,     0,      0,   27,    27 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x3029,  51,   42,   4,     0,   0,     0,   0,    136,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x1024,  50,    0,   4,     0,   0,     0,   0,    136,     0,      0,   28,    28 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,  50,    0,   4,     0,   0,     0,   0,    136,     0,      0,   29,    29 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,   30,    30 ),
	CG_FRAME(     1,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   31,    31 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   9,    0,   0,     0,   0,     0,  17,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   565,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   566,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   567,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x3020,  36,   46,   4,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x1024,  36,   46,   4,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538, 0x3029,  36,   46,   0,     0,   0,     0,   0,    136,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  35,   47,   0,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  51,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   546,     -1,  51,   48,   0,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547,     -1,  50,   49,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x1024,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x3029,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   564,     -1,   9,    0,   0,     0,   0,     0,  17,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   564, 0x301f,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   565,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   566,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    44,          0,    0,    3,   567,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   567,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x3020,  36,   52,   4,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537, 0x1024,  36,   52,   4,     0,   0,     0,   0,    136,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538, 0x3029,  36,   52,   0,     0,   0,     0,   0,    136,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  35,   53,   0,     0,   0,     0,   0,    136,     0,      0,   20,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   21,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   22,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     2,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     2,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,  51,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   546,     -1,  51,   54,   0,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547,     -1,  50,   55,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547, 0x1024,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548, 0x3029,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   30,     0 ),
	CG_FRAME(     1,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,   31,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 35: pl19_sp93 (35 + atck_level) */
const Sint32 pl19_own_35[] = {
	CG_FRAME(     6,          0,    0,    1,   406,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   408,     -1,  45,   43,   4,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x133c,  45,   43,   4,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x133c,  45,   43,   4,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3029,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_35_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_35_loop ),
};

const Sint32 pl19_own_36[] = {
	CG_FRAME(     4,          0,    0,    1,   406,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   407,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   408,     -1,  45,   50,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  45,   51,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x133c,  45,   51,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3029,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_36_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_36_loop ),
};

const Sint32 pl19_own_37[] = {
	CG_FRAME(     4,          0,    0,    1,   406,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   407,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   28,    1,   408,     -1,  45,   56,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409, 0x133c,  45,   57,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x133c,  45,   57,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3029,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_37_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_37_loop ),
};

/* own 38: pl19_sp94 */
const Sint32 pl19_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   413,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_38_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   416,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_38_loop ),
};

/* own 39: pl19_sp95 */
const Sint32 pl19_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   132, 0x1341,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 40: pl19_sp94 */
const Sint32 pl19_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,   33,     0 ),
	CG_FRAME(     1,          0,    0,    0,   478, 0x3029,  45,   58,   0,     0,   0,     0,   0,    136,     0,      0,   34,     0 ),
	CG_FRAME(     1,          0,    0,    0,   478, 0x1024,  45,   58,   0,     0,   0,     0,   0,    136,     0,      0,   34,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,  45,   58,   0,     0,   0,     0,   0,    136,     0,      0,   35,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,  45,   58,   0,     0,   0,     0,   0,    136,     0,      0,   36,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,   37,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,   38,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,   39,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,   40,     0 ),
	CG_FRAME(     2,          0,    0,    0,   485,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   486,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_41[] = {
	CG_FRAME(     2,          0,    0,    1,   406,     -1,  45,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   407,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    1,   408,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl19_own_41_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   411,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_41_loop ),
};

const Sint32 pl19_own_42[] = {
	CG_FRAME(     5,          0,    0,    0,   477,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   478,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   479,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_42_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   486,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_42_loop ),
};

const Sint32 pl19_own_43[] = {
	CG_FRAME(     5,          0,    0,    0,   477,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   478,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   479,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   481,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   482,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_43_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   486,     -1,  45,    0,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_NEXT( pl19_own_43_loop ),
};

/* own 45: pl19_sp50 (45 + atck_level) */
const Sint32 pl19_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   421, 0x300f,   1,    0,   3,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   423, 0x1054,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426, 0x302d,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_45_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_45_loop ),
};

const Sint32 pl19_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   421, 0x300f,   1,    0,   3,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   423, 0x1054,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426, 0x302d,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_46_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_46_loop ),
};

/* own 47: pl19_sp51 (47 + atck_level) */
const Sint32 pl19_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   5,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   495, 0x300a,  53,    0,   3,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   495, 0x302c,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_47_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   496,     -1,  53,   34,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,  53,   34,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   498,     -1,  53,   34,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_47_loop ),
};

const Sint32 pl19_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   5,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   495, 0x300a,  53,    0,   3,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   495, 0x302c,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_48_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   496,     -1,  53,   35,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   497,     -1,  53,   35,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   498,     -1,  53,   35,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_48_loop ),
};

/* own 49: pl19_sp52 (49 + atck_level) */
const Sint32 pl19_own_49[] = {
	CG_FRAME(     1,          0,    0,    0,   450,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   453,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 51: pl19_sp60 (51 + atck_level) */
const Sint32 pl19_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x300f,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   502, 0x1054,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   505, 0x302d,  52,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   505, 0x300a,  52,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   505, 0x302c,  52,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   506,     -1,  52,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   507,     -1,  52,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   507,     -1,  52,   36,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x300f,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   502, 0x1054,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   505, 0x300a,  52,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   506, 0x302d,  52,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   506, 0x302c,  52,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   507,     -1,  52,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   507,     -1,  52,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 53: pl19_sp80 (53 + atck_level) */
const Sint32 pl19_own_53[] = {
	CG_FRAME(     1,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   512,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   513,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   515,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   516, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   516, 0x300c,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_54[] = {
	CG_FRAME(     2,          0,    0,    0,   511,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   512,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   514,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   516, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   516, 0x300c,   1,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   516,     -1,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
};

/* own 55: pl19_sp81 (55 + atck_level) */
const Sint32 pl19_own_55[] = {
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  64,   38,   0,     0,   0,     0, 176,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  65,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  66,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  67,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  68,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  69,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  70,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   517,     -1,  71,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   517,     -1,  71,   38,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_55_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   517,     -1,  71,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_55_loop ),
};

const Sint32 pl19_own_56[] = {
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  64,   39,   0,     0,   0,     0, 176,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  65,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  66,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  67,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  68,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  69,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  70,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  71,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   517,     -1,  71,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl19_own_56_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   517,     -1,  71,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl19_own_56_loop ),
};

const Sint32 pl19_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  64,    0,   3,     0,   0,     0, 176,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  65,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  66,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   517,     -1,  67,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  69,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,  70,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   517,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   517,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   517,     -1,   1,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	0x000065c4,
};

/* own 57: pl19_sp82 */
const Sint32 pl19_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   518,     -1,   1,    0,   3,     0,   0,     0, 111,    136,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519, 0x300f,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   520, 0x3030,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   522, 0x3031,   1,    0,   3,     0,   0,     0,   0,    136,    28,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   523, 0x1053,   1,    0,   3,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523, 0x3008,   1,    0,   3,     0,   0,     0,   0,    136,    29,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   523,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 58: pl19_sp82 */
const Sint32 pl19_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   518, 0x300e,   1,    0,   3,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519, 0x1021,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   521,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   524,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   525,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl19_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 *const pl19_ef_tbl[] = {
	pl19_ef_00, pl19_ef_00, pl19_ef_02, pl19_ef_03, pl19_ef_04, pl19_ef_05,
	pl19_ef_06, pl19_ef_07, pl19_ef_08, pl19_ef_09, pl19_ef_10, pl19_ef_11,
	pl19_ef_12, pl19_ef_13, pl19_ef_14, pl19_ef_15, pl19_ef_16, pl19_ef_17,
	pl19_ef_18, pl19_ef_19, pl19_ef_20, pl19_ef_21, pl19_ef_22, pl19_ef_23,
	pl19_ef_24, pl19_ef_25, pl19_ef_26, pl19_ef_27, pl19_ef_28, pl19_ef_29,
	pl19_ef_30, pl19_ef_31, pl19_ef_32, pl19_ef_33, pl19_ef_34, pl19_ef_35,
	pl19_ef_36, pl19_ef_37, pl19_ef_38, pl19_ef_39, pl19_ef_40, pl19_ef_41,
	pl19_ef_42, pl19_ef_43, pl19_ef_44, pl19_ef_45, pl19_ef_46, pl19_ef_47,
	0,
};

const Sint32 pl19_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    20,     -1 ),
};

const Sint32 pl19_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    21,     -1 ),
};

const Sint32 pl19_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    23,     -1 ),
};

const Sint32 pl19_ef_04[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   549,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   550,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   551,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   552,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   553,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   554,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   555,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   556,     -1 ),
};

const Sint32 pl19_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   557,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   558,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   559,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   560,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   561,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   562,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   563,     -1 ),
};

const Sint32 pl19_ef_07[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   487,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   488,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   489,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   490,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   491,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   492,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   493,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   494,     -1 ),
};

const Sint32 pl19_ef_09[] = {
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
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_10[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    59,     -1 ),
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
	CG_EF_FRAME(     2,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_08[] = {
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   2,    0,   0,     0,  17,     0, 255,    255,     2,      0,    0,     0 ),
	CG_FRAME(    18,          0,   -1,   -1, 16386, 0x0000,  19,    0, 255,   255,   2,     0,   0,      0,    14,      2,  255,   255 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,   2,    0,   0,     0,  19,     2, 255,    255,     2,     64,    0,     0 ),
	CG_FRAME(    20,          2,   -1,   -1,     2, 0x0000,  16,    2, 255,   255,   2,     0,   0,      0,    17,      2,  255,   255 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   530,     -1 ),
};

const Sint32 pl19_ef_11[] = {
	CG_EF_FRAME(   -96,          0,    0,    0,   259,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   260,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   261,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   262,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   263,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   264,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   265,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   266,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(    88,          0,    0,    0,   269,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_12[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_12_loop[] = {
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1 ),
	CG_NEXT( pl19_ef_12_loop ),
};

const Sint32 pl19_ef_13[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   652,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   653,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   654,     -1 ),
};

const Sint32 pl19_ef_13_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   610,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   611,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   612,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   613,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   614,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   615,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   616,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   617,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   618,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   619,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   620,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   621,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   622,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   623,     -1 ),
	CG_NEXT( pl19_ef_13_loop ),
};

const Sint32 pl19_ef_14[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   632,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   633,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   634,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   635,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   635,     -1 ),
};

const Sint32 pl19_ef_15[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   636,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   637,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   638,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   639,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   640,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   641,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   642,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   643,     -1 ),
	CG_NEXT( pl19_ef_15 ),
};

const Sint32 pl19_ef_16[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   656,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   657,     -1 ),
	CG_EF_FRAME(  -128,          0,    0,    0,   658,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   659,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   660,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   661,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    2,   662,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   663,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   664,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   666,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   667,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   668,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   671,     -1 ),
};

const Sint32 pl19_ef_17[] = {
	CG_FRAME(     4,          0,    0,    0,   624,     -1,   4,    0,   0,     0, 113,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   114,          2,   -1,   -1,     4, 0x0000, 115,    2, 255,   255,   4,     0,   0,      0,   116,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   4,    0,   0,     0, 118,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   119,          2,   -1,   -1,     4, 0x0000, 118,    2, 255,   255,   4,     0,   0,      0,   117,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   628,     -1,   4,    0,   0,     0, 115,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(   114,          2,   -1,   -1,     4, 0x0000, 113,    2, 255,   255,   4,  -128,   0,      0,   112,      2,  255,   255 ),
	0x00006d94,
};

const Sint32 pl19_ef_18[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   549,     -1 ),
};

const Sint32 pl19_ef_19[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   550,     -1 ),
};

const Sint32 pl19_ef_20[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   551,     -1 ),
};

const Sint32 pl19_ef_21[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   552,     -1 ),
};

const Sint32 pl19_ef_22[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   553,     -1 ),
};

const Sint32 pl19_ef_23[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   554,     -1 ),
};

const Sint32 pl19_ef_24[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   555,     -1 ),
};

const Sint32 pl19_ef_25[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   556,     -1 ),
};

const Sint32 pl19_ef_26[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   557,     -1 ),
};

const Sint32 pl19_ef_27[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   558,     -1 ),
};

const Sint32 pl19_ef_28[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   559,     -1 ),
};

const Sint32 pl19_ef_29[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   560,     -1 ),
};

const Sint32 pl19_ef_30[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   561,     -1 ),
};

const Sint32 pl19_ef_31[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   562,     -1 ),
};

const Sint32 pl19_ef_32[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   563,     -1 ),
};

const Sint32 pl19_ef_33[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   487,     -1 ),
};

const Sint32 pl19_ef_34[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   488,     -1 ),
};

const Sint32 pl19_ef_35[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   489,     -1 ),
};

const Sint32 pl19_ef_36[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   490,     -1 ),
};

const Sint32 pl19_ef_37[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   491,     -1 ),
};

const Sint32 pl19_ef_38[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   492,     -1 ),
};

const Sint32 pl19_ef_39[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   493,     -1 ),
};

const Sint32 pl19_ef_40[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   494,     -1 ),
};

const Sint32 pl19_ef_41[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   528,     -1 ),
};

const Sint32 pl19_ef_42[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   529,     -1 ),
};

const Sint32 pl19_ef_43[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   530,     -1 ),
};

const Sint32 pl19_ef_44[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   530,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   528,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   529,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   530,     -1 ),
};

const Sint32 pl19_ef_45[] = {
	CG_EF_FRAME(     4,          0,    0,    2,   526,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,   527,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   531,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_46[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   532,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl19_ef_47[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   656,     -1 ),
};

const Sint32 *const pl19_shot_tbl[] = {
	pl19_shot_00, pl19_shot_00, pl19_shot_02, pl19_shot_03, pl19_shot_04, pl19_shot_04,
	pl19_shot_06, pl19_shot_07, pl19_shot_08, pl19_shot_08, pl19_shot_10, pl19_shot_11,
	pl19_shot_11, pl19_shot_11, pl19_shot_11, pl19_shot_15, pl19_shot_15, 0,
};

const Sint32 pl19_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   4,   16,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   4,    9,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_00_loop ),
};

const Sint32 pl19_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   4,   17,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   4,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   4,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   4,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   4,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   4,   10,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_02_loop ),
};

const Sint32 pl19_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   4,   18,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   4,   13,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   4,   14,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   4,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   4,   13,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   4,   14,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   4,   12,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   4,   13,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     0,     -1,   4,   14,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_03_loop ),
};

const Sint32 pl19_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    15,     -1,   2,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_04_loop ),
};

const Sint32 pl19_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_15 ),
};

const Sint32 pl19_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_06_loop ),
};

const Sint32 pl19_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_07_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_07_loop ),
};

const Sint32 pl19_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    35,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    37,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    54,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    55,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    59,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl19_shot_11[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl19_shot_11 ),
};
