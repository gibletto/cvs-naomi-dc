/* King (fighter 29): the animations, PL1D_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl1d_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1d_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1d.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1d_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1d_shot_NN, pl1d_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl1d_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1d_hit.c)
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

extern const Sint32 pl1d_nml_00[], pl1d_nml_01[], pl1d_nml_02[], pl1d_nml_03[], pl1d_own_81[], pl1d_nml_07[],
	pl1d_nml_08[], pl1d_nml_09[], pl1d_nml_09_loop[], pl1d_nml_10[], pl1d_nml_11[], pl1d_nml_12[],
	pl1d_nml_12_loop[], pl1d_nml_13[], pl1d_nml_14[], pl1d_nml_15[], pl1d_nml_15_loop[], pl1d_nml_16[],
	pl1d_nml_16_loop[], pl1d_nml_17[], pl1d_nml_17_loop[], pl1d_nml_19[], pl1d_nml_19_loop[], pl1d_nml_18[],
	pl1d_nml_51[], pl1d_nml_21[], pl1d_nml_22[], pl1d_nml_23[], pl1d_nml_23_loop[], pl1d_nml_24[],
	pl1d_nml_25[], pl1d_nml_26[], pl1d_nml_26_loop[], pl1d_nml_37[], pl1d_nml_32[], pl1d_nml_32_loop[],
	pl1d_nml_34[], pl1d_nml_38[], pl1d_nml_33[], pl1d_nml_33_loop[], pl1d_nml_35[], pl1d_nml_36[],
	pl1d_nml_64[], pl1d_nml_44[], pl1d_nml_44_loop[], pl1d_nml_45[], pl1d_nml_45_loop[], pl1d_nml_27[],
	pl1d_nml_30[], pl1d_nml_30_loop[], pl1d_nml_31[], pl1d_nml_31_loop[], pl1d_nml_39[], pl1d_nml_39_loop[],
	pl1d_nml_40[], pl1d_dm_00[], pl1d_dm_01[], pl1d_dm_01_loop[], pl1d_dm_02[], pl1d_dm_02_loop[],
	pl1d_dm_03[], pl1d_dm_03_loop[], pl1d_dm_04[], pl1d_dm_04_loop[], pl1d_dm_05[], pl1d_dm_05_loop[],
	pl1d_dm_06[], pl1d_dm_06_loop[], pl1d_dm_07[], pl1d_dm_07_loop[], pl1d_dm_08[], pl1d_dm_08_loop[],
	pl1d_dm_09[], pl1d_dm_09_loop[], pl1d_dm_34[], pl1d_dm_19[], pl1d_dm_19_loop[], pl1d_dm_20[], pl1d_dm_21[],
	pl1d_dm_29[], pl1d_dm_22[], pl1d_dm_27[], pl1d_dm_32[], pl1d_dm_32_loop[], pl1d_dm_33[], pl1d_dm_33_loop[],
	pl1d_nml_52[], pl1d_dm_44[], pl1d_dm_23[], pl1d_dm_23_loop[], pl1d_dm_46[], pl1d_dm_36[], pl1d_dm_37[],
	pl1d_dm_39[], pl1d_dm_41[], pl1d_dm_42[], pl1d_dm_24[], pl1d_dm_24_loop[], pl1d_dm_26[], pl1d_dm_25[],
	pl1d_dm_25_loop[], pl1d_dm_47[], pl1d_dm_47_loop[], pl1d_dm_48[], pl1d_dm_48_loop[], pl1d_own_00[],
	pl1d_own_00_loop[], pl1d_own_01[], pl1d_own_01_loop[], pl1d_own_02[], pl1d_own_02_loop[], pl1d_own_04[],
	pl1d_own_04_loop[], pl1d_own_05[], pl1d_own_05_loop[], pl1d_own_73[], pl1d_own_74[], pl1d_nml_54[],
	pl1d_nml_55[], pl1d_nml_56[], pl1d_own_07[], pl1d_own_07_loop[], pl1d_own_08[], pl1d_own_08_loop[],
	pl1d_own_29[], pl1d_own_29_loop[], pl1d_own_30[], pl1d_own_14[], pl1d_own_09[], pl1d_own_10[],
	pl1d_own_27[], pl1d_own_12[], pl1d_own_13[], pl1d_own_23[], pl1d_own_23_loop[], pl1d_own_24[],
	pl1d_own_24_loop[], pl1d_own_25[], pl1d_own_25_loop[], pl1d_own_26[], pl1d_own_26_loop[], pl1d_own_15[],
	pl1d_own_15_loop[], pl1d_own_17[], pl1d_own_17_loop[], pl1d_own_18[], pl1d_own_18_loop[], pl1d_own_19[],
	pl1d_own_19_loop[], pl1d_own_20[], pl1d_own_20_loop[], pl1d_own_21[], pl1d_own_31[], pl1d_own_31_loop[],
	pl1d_own_33[], pl1d_own_35[], pl1d_own_35_loop[], pl1d_own_37[], pl1d_own_32[], pl1d_own_32_loop[],
	pl1d_own_34[], pl1d_own_36[], pl1d_own_36_loop[], pl1d_own_54[], pl1d_own_55[], pl1d_own_56[],
	pl1d_own_57[], pl1d_own_57_loop[], pl1d_own_58[], pl1d_own_58_loop[], pl1d_own_59[], pl1d_own_59_loop[],
	pl1d_own_75[], pl1d_own_76[], pl1d_own_77[], pl1d_own_39[], pl1d_own_78[], pl1d_own_79[], pl1d_own_80[],
	pl1d_nml_04[], pl1d_nml_05[], pl1d_nml_06[], pl1d_nml_06_loop[], pl1d_own_41[], pl1d_own_60[],
	pl1d_own_61[], pl1d_own_42[], pl1d_own_62[], pl1d_own_63[], pl1d_own_43[], pl1d_own_64[], pl1d_own_65[],
	pl1d_own_44[], pl1d_own_66[], pl1d_own_67[], pl1d_own_45[], pl1d_own_68[], pl1d_own_69[], pl1d_own_46[],
	pl1d_unused_00[], pl1d_own_47[], pl1d_own_48[], pl1d_own_49[], pl1d_own_71[], pl1d_own_72[], pl1d_own_40[],
	pl1d_own_50[], pl1d_atck_00[], pl1d_atck_01[], pl1d_atck_02[], pl1d_atck_03[], pl1d_atck_04[],
	pl1d_atck_05[], pl1d_atck_06[], pl1d_atck_07[], pl1d_atck_08[], pl1d_atck_09[], pl1d_atck_10[],
	pl1d_atck_11[], pl1d_atck_12[], pl1d_atck_16[], pl1d_atck_13[], pl1d_atck_17[], pl1d_atck_14[],
	pl1d_atck_18[], pl1d_atck_15[], pl1d_atck_19[], pl1d_atck_20[], pl1d_nml_42[], pl1d_nml_42_loop[],
	pl1d_nml_50[], pl1d_unused_01[], pl1d_shot_00[], pl1d_shot_01[], pl1d_shot_02[], pl1d_shot_03[],
	pl1d_shot_04[], pl1d_shot_07[], pl1d_shot_08[], pl1d_ef_00[], pl1d_ef_01[], pl1d_ef_02[], pl1d_ef_03[],
	pl1d_ef_04[], pl1d_ef_05[], pl1d_ef_08[], pl1d_ef_06[];
extern const Sint32 *const pl1d_unk_04[], *const pl1d_nml_tbl[], *const pl1d_own_tbl[], *const pl1d_atck_tbl[],
	*const pl1d_dm_tbl[], *const pl1d_shot_tbl[], *const pl1d_ef_tbl[];
extern const Sint32 *const *const pl1d_grp_tbl[];
extern const void *const pl1d_char_head[];

const void *const pl1d_char_head[] = {
	pl1d_grp_tbl, pl1d_unk_04, pl1d_shot_tbl, pl1d_ef_tbl,
};

const Sint32 *const pl1d_unk_04[] = {
	pl1d_nml_00, pl1d_own_07, pl1d_own_08, 0,
};

const Sint32 *const *const pl1d_grp_tbl[] = {
	pl1d_nml_tbl, pl1d_dm_tbl, pl1d_own_tbl, pl1d_atck_tbl, pl1d_nml_tbl, pl1d_dm_tbl,
	pl1d_own_tbl, pl1d_atck_tbl, pl1d_nml_tbl, pl1d_dm_tbl, pl1d_own_tbl, pl1d_atck_tbl,
};

const Sint32 *const pl1d_nml_tbl[] = {
	pl1d_nml_00, pl1d_nml_01, pl1d_nml_02, pl1d_nml_03, pl1d_nml_04, pl1d_nml_05,
	pl1d_nml_06, pl1d_nml_07, pl1d_nml_08, pl1d_nml_09, pl1d_nml_10, pl1d_nml_11,
	pl1d_nml_12, pl1d_nml_13, pl1d_nml_14, pl1d_nml_15, pl1d_nml_16, pl1d_nml_17,
	pl1d_nml_18, pl1d_nml_19, pl1d_nml_18, pl1d_nml_21, pl1d_nml_22, pl1d_nml_23,
	pl1d_nml_24, pl1d_nml_25, pl1d_nml_26, pl1d_nml_27, pl1d_nml_27, pl1d_nml_27,
	pl1d_nml_30, pl1d_nml_31, pl1d_nml_32, pl1d_nml_33, pl1d_nml_34, pl1d_nml_35,
	pl1d_nml_36, pl1d_nml_37, pl1d_nml_38, pl1d_nml_39, pl1d_nml_40, pl1d_nml_02,
	pl1d_nml_42, pl1d_nml_42, pl1d_nml_44, pl1d_nml_45, pl1d_nml_44, pl1d_nml_45,
	pl1d_nml_44, pl1d_nml_45, pl1d_nml_50, pl1d_nml_51, pl1d_nml_52, pl1d_nml_52,
	pl1d_nml_54, pl1d_nml_55, pl1d_nml_56, pl1d_nml_56, pl1d_nml_50, pl1d_nml_50,
	pl1d_nml_00, pl1d_nml_00, pl1d_nml_00, pl1d_nml_00, pl1d_nml_64, 0,
};

const Sint32 *const pl1d_own_tbl[] = {
	pl1d_own_00, pl1d_own_01, pl1d_own_02, pl1d_own_02, pl1d_own_04, pl1d_own_05,
	pl1d_nml_54, pl1d_own_07, pl1d_own_08, pl1d_own_09, pl1d_own_10, pl1d_nml_00,
	pl1d_own_12, pl1d_own_13, pl1d_own_14, pl1d_own_15, pl1d_own_15, pl1d_own_17,
	pl1d_own_18, pl1d_own_19, pl1d_own_20, pl1d_own_21, pl1d_own_21, pl1d_own_23,
	pl1d_own_24, pl1d_own_25, pl1d_own_26, pl1d_own_27, pl1d_own_27, pl1d_own_29,
	pl1d_own_30, pl1d_own_31, pl1d_own_32, pl1d_own_33, pl1d_own_34, pl1d_own_35,
	pl1d_own_36, pl1d_own_37, pl1d_own_37, pl1d_own_39, pl1d_own_40, pl1d_own_41,
	pl1d_own_42, pl1d_own_43, pl1d_own_44, pl1d_own_45, pl1d_own_46, pl1d_own_47,
	pl1d_own_48, pl1d_own_49, pl1d_own_50, pl1d_own_50, pl1d_own_50, pl1d_nml_00,
	pl1d_own_54, pl1d_own_55, pl1d_own_56, pl1d_own_57, pl1d_own_58, pl1d_own_59,
	pl1d_own_60, pl1d_own_61, pl1d_own_62, pl1d_own_63, pl1d_own_64, pl1d_own_65,
	pl1d_own_66, pl1d_own_67, pl1d_own_68, pl1d_own_69, pl1d_own_46, pl1d_own_71,
	pl1d_own_72, pl1d_own_73, pl1d_own_74, pl1d_own_75, pl1d_own_76, pl1d_own_77,
	pl1d_own_78, pl1d_own_79, pl1d_own_80, pl1d_own_81, pl1d_own_81, pl1d_own_81,
	0,
};

const Sint32 *const pl1d_atck_tbl[] = {
	pl1d_atck_00, pl1d_atck_01, pl1d_atck_02, pl1d_atck_03, pl1d_atck_04, pl1d_atck_05,
	pl1d_atck_06, pl1d_atck_07, pl1d_atck_08, pl1d_atck_09, pl1d_atck_10, pl1d_atck_11,
	pl1d_atck_12, pl1d_atck_13, pl1d_atck_14, pl1d_atck_15, pl1d_atck_16, pl1d_atck_17,
	pl1d_atck_18, pl1d_atck_19, pl1d_atck_20, pl1d_nml_00, pl1d_nml_00, pl1d_nml_00,
	pl1d_nml_00, pl1d_nml_00, pl1d_nml_00, pl1d_nml_00, pl1d_nml_00, pl1d_nml_00,
	pl1d_nml_00, pl1d_nml_00, 0,
};

const Sint32 *const pl1d_dm_tbl[] = {
	pl1d_dm_00, pl1d_dm_01, pl1d_dm_02, pl1d_dm_03, pl1d_dm_04, pl1d_dm_05,
	pl1d_dm_06, pl1d_dm_07, pl1d_dm_08, pl1d_dm_09, pl1d_nml_21, pl1d_nml_22,
	pl1d_nml_23, pl1d_nml_24, pl1d_nml_25, pl1d_nml_26, pl1d_nml_27, pl1d_nml_27,
	pl1d_nml_27, pl1d_dm_19, pl1d_dm_20, pl1d_dm_21, pl1d_dm_22, pl1d_dm_23,
	pl1d_dm_24, pl1d_dm_25, pl1d_dm_26, pl1d_dm_27, pl1d_dm_19, pl1d_dm_29,
	pl1d_nml_30, pl1d_nml_31, pl1d_dm_32, pl1d_dm_33, pl1d_dm_34, pl1d_nml_00,
	pl1d_dm_36, pl1d_dm_37, pl1d_dm_37, pl1d_dm_39, pl1d_dm_39, pl1d_dm_41,
	pl1d_dm_42, pl1d_nml_52, pl1d_dm_44, pl1d_nml_00, pl1d_dm_46, pl1d_dm_47,
	pl1d_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1d_win0, pl1d_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl1d_nml_00[] = {
	CG_FRAME(     7,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0, 144,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    10,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    11,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    13,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    14,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1d_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1d_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    16,     -1,   1,    0,   3,     0,   0,     0,  12,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    17,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    18,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    19,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    20,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    21,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    22,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    23,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1d_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    24,     -1,   1,    0,   3,     0,   0,     0, 113,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    25,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    26,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    27,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    28,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    29,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    30,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    31,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_03 ),
};

/* own 81: pl1d_sp87 (81 + atck_level) */
const Sint32 pl1d_own_81[] = {
	CG_FRAME(     6,          0,    0,    0,   437, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1d_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    58,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1d_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     9,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1d_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    65,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    66,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1d_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_16_loop ),
};

/* nml 17: pl1d_sp74, pl_mv031, pl_mv033 */
const Sint32 pl1d_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_17_loop ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1d_nml_19[] = {
	CG_FRAME(    10,          0,    0,    0,    40,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    43,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    45,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    47,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    48,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_19_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1d_nml_18[] = {
	CG_FRAME(    10,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1d_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1d_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1d_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1d_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1d_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    74,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1d_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1d_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    74,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    74,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_26_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1d_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,    79,     -1,  14,    0,   3,     0,   0,     0,  13,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    80, 0x1336,  14,    0,   3,     0,   0,     0, 159,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    82,     -1,  14,    0,   3,     0,   0,     0,  13,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83, 0x1337,  14,    0,   3,     0,   0,     0, 159,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    84,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_37 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1d_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    0,   3,     0,   0,     0,  40,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_32_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_32_loop ),
};

/* nml 34: pl1d_throw2, pl1d_dash1, pl1d_dash2 */
const Sint32 pl1d_nml_34[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    57, 0x1336,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 38: pl1d_spd1, pl1d_run1, pl_dash_ism1 */
const Sint32 pl1d_nml_38[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1d_nml_33[] = {
	CG_FRAME(     8,          0,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0, 100,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_33_loop ),
};

/* nml 35: pl1d_throw2, pl1d_dash2 */
const Sint32 pl1d_nml_35[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    57, 0x1337,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 36: pl1d_appear0 */
const Sint32 pl1d_nml_36[] = {
	CG_FRAME(     1,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   128, 0xf000,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    23,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 64: pl1d_appear0 */
const Sint32 pl1d_nml_64[] = {
	CG_FRAME(    16,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   173, 0x1024,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    1,    0,   175, 0x302a,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

const Sint32 pl1d_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   132, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_44_loop ),
};

const Sint32 pl1d_nml_45[] = {
	CG_FRAME(     5,          0,    0,    0,   143,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   144,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   150, 0x3013,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_45_loop ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1d_nml_27[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1d_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,    39,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   100,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   101,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   102,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   103,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl1d_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,    39,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   106,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    1,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    1,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1d_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0, 144,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0, 144,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1d_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

const Sint32 pl1d_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   496,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   497,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   498,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   499,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   500,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   501,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   502,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   531,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   534,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   533,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   532,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   514,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   515,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   516,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   517,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   518,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   519,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   520,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   521,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   522,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   523,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   524,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   512,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   513,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   513,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   508,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   509,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   510,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_00 ),
};

const Sint32 pl1d_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1d_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   495,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_01_loop ),
};

const Sint32 pl1d_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1d_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   495,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1d_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   497,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   498,     -1,  19,    0,   3,     0,   0,     0,  22,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   497,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1d_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   495,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_03_loop ),
};

const Sint32 pl1d_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   499,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1d_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1d_dm_04_loop ),
};

const Sint32 pl1d_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   501,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1d_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1d_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1d_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   501,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   502,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   501,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   500,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1d_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   499,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1d_dm_06_loop ),
};

const Sint32 pl1d_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1d_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   504,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1d_dm_07_loop ),
};

const Sint32 pl1d_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   506,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1d_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   504,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1d_dm_08_loop ),
};

const Sint32 pl1d_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   506,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   507,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   506,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1d_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   504,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1d_dm_09_loop ),
};

const Sint32 pl1d_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   501,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1d_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   515,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1d_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   516,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1d_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1d_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   519,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1d_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1d_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

const Sint32 pl1d_dm_29[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   521,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1d_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   522,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   523,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1d_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   524,     -1,   8,    0,   3,     0,   0,    -1, 145,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1d_dm_27 ),
};

const Sint32 pl1d_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   503,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   503,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_32_loop ),
};

const Sint32 pl1d_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   531,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   516,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1d_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   517,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1d_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl1d_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   8,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1d_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   115,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   116,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   117,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   118,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   119,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   512,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   513,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_23_loop ),
};

const Sint32 pl1d_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   509,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   510,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   511,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1d_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   514,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1d_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   515,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1d_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   516,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1d_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   517,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1d_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   518,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1d_dm_42 ),
};

const Sint32 pl1d_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   515,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   516,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    36,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    37,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    38,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1d_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   530,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   529,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1d_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,    67,     -1,   6,    0,   3,     0,   0,     0,  22,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,  22,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1d_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   535,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   536,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   537,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   538,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   539,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   522,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   524,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    67,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    70,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1d_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   535,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   536,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   537,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   538,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   539,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   540, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   520,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   522,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1d_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   524,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_dm_48_loop ),
};

const Sint32 pl1d_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375, 0x301f,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379, 0x3020,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_00_loop ),
};

const Sint32 pl1d_own_01[] = {
	CG_FRAME(     2,          0,    0,    0,   374, 0x301f,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379, 0x3020,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_01_loop ),
};

/* own 2: pl1d_sp10 (2 + atck_level) */
const Sint32 pl1d_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,    57, 0x301c,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    58,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_02_loop ),
};

const Sint32 pl1d_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   384, 0x133d,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387, 0x1024,  46,   40,   4,     0,   0,     0,   0,    112,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    0,   388,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x3029,  46,   41,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
};

const Sint32 pl1d_own_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   395,     -1,  46,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_04_loop ),
};

const Sint32 pl1d_own_05[] = {
	CG_FRAME(     4,          0,    0,    0,   384, 0x133d,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387, 0x1024,  46,   42,   4,     0,   0,     0,   0,    112,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x3029,  46,   43,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
};

const Sint32 pl1d_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   395,     -1,  46,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_05_loop ),
};

/* own 73: pl1d_sp13 (73 + atck_level) */
const Sint32 pl1d_own_73[] = {
	CG_FRAME(    10,          0,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_74[] = {
	CG_FRAME(     9,          0,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1d_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1d_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl1d_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 7: pl1d_nage0 */
const Sint32 pl1d_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470, 0x301d,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   471, 0x1004,   1,    0,   3,     0,   0,     0, 160,    112,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477, 0x301e,   1,    0,   3,     0,   0,     0,   0,    112,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   478, 0x1001,   1,    0,   3,     0,   0,     0,   0,    112,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,   -1,   479,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,   11,    0,   480,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    3,    0,   481,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_07_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   481,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_07_loop ),
};

/* own 8: pl1d_nage0 */
const Sint32 pl1d_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485, 0x300b,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,   35,    0,   486, 0x1024,   1,    0,   3,     0,   0,     0,   0,    112,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,   17,    0,   487, 0x1336,   1,    0,   3,     0,   0,     0, 168,    112,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    7,   -1,   488,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    8,    0,   489,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   24,    0,   491, 0x1340,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    5,    0,   492,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_08_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_08_loop ),
};

const Sint32 pl1d_own_29[] = {
	CG_FRAME(     8,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_29_loop[] = {
	CG_FRAME(     8,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0, 144,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_29_loop ),
};

const Sint32 pl1d_own_30[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* own 14: pl1d_spa0 */
const Sint32 pl1d_own_14[] = {
	CG_FRAME(     8,          0,    0,    0,   120, 0x3010,   1,    0,   3,     0,   0,     0, 144,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 144,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_09[] = {
	CG_FRAME(     4,          0,    0,    0,   309, 0x3018,   1,    0,   1,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   312, 0x3028,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   316, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   317,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   318,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   309, 0x3018,   1,    0,   1,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   312, 0x3028,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   316, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   317,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   318,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_27[] = {
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310, 0x3019,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   312, 0x3028,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   310, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   312, 0x3028,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,  49,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   316, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   317,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   318,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   320,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_12[] = {
	CG_FRAME(     2,          0,    0,    1,   356,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   357, 0x3006,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   358, 0x1023,  52,   44,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,  52,   45,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x3006,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,  52,   44,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,  52,   45,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,  52,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367, 0x300a,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368, 0x1024,  53,   46,   4,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  53,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  52,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

const Sint32 pl1d_own_13[] = {
	CG_FRAME(     4,          0,    0,    1,   356,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   357, 0x3006,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   358, 0x1023,  52,   47,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,  52,   48,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x3006,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,  52,   47,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,  52,   48,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357, 0x3006,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,  52,   47,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,  52,   48,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   364,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,  52,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367, 0x300a,  52,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368, 0x1024,  53,   49,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  53,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  52,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

/* own 23: pl1d_sp40 (23 + atck_level) */
const Sint32 pl1d_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   322, 0x301b,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324, 0x3029,  48,   25,   0,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   328, 0x1340,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_23_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_23_loop ),
};

const Sint32 pl1d_own_24[] = {
	CG_FRAME(     6,          0,    0,    0,   321,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   322, 0x301b,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324, 0x3029,  48,   83,   0,     0,   0,     0, 160,    112,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   328, 0x1340,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   329,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   330,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_24_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   332,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_24_loop ),
};

/* own 25: pl1d_sp42 (25 + atck_level) */
const Sint32 pl1d_own_25[] = {
	CG_FRAME(     2,          0,    0,    0,   333, 0x300f,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1023,  48,   34,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1023,  48,   35,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  48,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   36,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   37,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349, 0x300a,  48,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350, 0x1024,  48,   26,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,  48,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  48,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_25_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_25_loop ),
};

const Sint32 pl1d_own_26[] = {
	CG_FRAME(     2,          0,    0,    0,   333, 0x300f,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1023,  48,   77,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1023,  48,   78,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  48,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   79,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   80,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1023,  48,   81,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1023,  48,   82,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   79,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339, 0x1023,  48,   80,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  48,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348,     -1,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349, 0x300a,  48,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350, 0x1024,  48,   84,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,  48,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  48,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_26_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_26_loop ),
};

const Sint32 pl1d_own_15[] = {
	CG_FRAME(     3,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_15_loop ),
};

const Sint32 pl1d_own_17[] = {
	CG_FRAME(     2,          0,    0,    0,   374, 0x133d,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375, 0x301f,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   376,     -1,  47,   23,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_17_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   379,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_17_loop ),
};

const Sint32 pl1d_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   374, 0x133d,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375, 0x301f,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   376,     -1,  47,   75,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   378,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   379,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_18_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   379,     -1,  47,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_18_loop ),
};

const Sint32 pl1d_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   380, 0x3020,  47,   24,   4,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  47,    0,   0,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_19_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   382,     -1,  47,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_19_loop ),
};

const Sint32 pl1d_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   380, 0x3020,  47,   76,   4,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,  47,    0,   0,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_20_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   382,     -1,  47,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_20_loop ),
};

/* own 21: pl1d_sp23, pl1d_sp25; own 22: pl1d_sp23, pl1d_sp25 */
const Sint32 pl1d_own_21[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   383,     -1,  47,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_21 ),
};

/* own 31: pl1d_sp60 (31 + atck_level) */
const Sint32 pl1d_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   396, 0x301a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   397, 0x133d,  50,  112,   0,     0,   0,     0,   7,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  50,   67,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_31_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   402, 0x1024,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404, 0x1024,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   405,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_31_loop ),
};

/* own 33: pl1d_sp62 (33 + atck_level) */
const Sint32 pl1d_own_33[] = {
	CG_FRAME(     6,          0,    0,    0,   406,     -1,  51,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  51,   30,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   408,     -1,  51,   30,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  51,   31,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408,     -1,  51,  110,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   408,     -1,  51,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 35: pl1d_sp63 (35 + atck_level), pl1d_sp66 (35 + atck_level) */
const Sint32 pl1d_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   412, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_35_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_35_loop ),
};

/* own 37: pl1d_sp65 (37 + atck_level) */
const Sint32 pl1d_own_37[] = {
	CG_FRAME(     6,          0,    0,    0,   399,     -1,  50,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   400,     -1,  50,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  50,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   402,     -1,  50,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   403,     -1,  50,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

const Sint32 pl1d_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   396, 0x301a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   397, 0x133d,  50,  113,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   398,     -1,  50,   85,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_32_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   402, 0x1024,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   403,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404, 0x1024,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   405,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_32_loop ),
};

const Sint32 pl1d_own_34[] = {
	CG_FRAME(     6,          0,    0,    0,   406,     -1,  51,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,  51,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   408,     -1,  51,   86,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  51,   87,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   407,     -1,  51,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   408,     -1,   3,  111,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   408,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   412, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_36_loop ),
};

/* own 54: pl1d_sp70 (54 + atck_level) */
const Sint32 pl1d_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   440, 0x3021,   9,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   440,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   441,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   1,   50,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   440, 0x3021,   9,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   440,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   441,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   1,  115,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   9,    0,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   9,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   1,  116,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   440, 0x3021,   9,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   440,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   441,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,  117,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   9,    0,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1,   9,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,  118,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   9,    0,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1,   9,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,  119,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   440,     -1,   9,    0,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   441,     -1,   9,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   442,     -1,   1,  120,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443, 0x3029,   1,    0,   4,     0,   0,     0, 168,    112,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   447,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 57: pl1d_sp72 (57 + atck_level) */
const Sint32 pl1d_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x3008,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   452,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   453,     -1,   1,    0,   0,     0,   0,     0,   4,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   1,  114,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    2,    0,   457,     -1,   3,   51,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   459,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   463,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_57_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   466,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_57_loop ),
};

const Sint32 pl1d_own_58[] = {
	CG_FRAME(     2,          0,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x3008,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   452,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   453,     -1,   1,    0,   0,     0,   0,     0,   4,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   1,   52,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   456,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   457,     -1,   3,   53,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   3,   54,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   457,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   457,     -1,   3,  121,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   459,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   463,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_58_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   466,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_58_loop ),
};

const Sint32 pl1d_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   448,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x3008,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   452,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   453,     -1,   1,    0,   0,     0,   0,     0,   4,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   1,   69,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   456,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   458,     -1,   3,   70,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   459,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   460,     -1,   3,  122,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   461,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   462,     -1,   3,  123,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   464,     -1,   3,  124,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   466,     -1,   3,  125,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   457,     -1,   3,   71,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   459,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   461,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   462,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   463,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_59_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   466,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_own_59_loop ),
};

/* own 75: pl1d_sp72 (75 + atck_level) */
const Sint32 pl1d_own_75[] = {
	CG_FRAME(     9,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_76[] = {
	CG_FRAME(     8,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_77[] = {
	CG_FRAME(     7,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 39: pl1d_sp80 */
const Sint32 pl1d_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   415, 0x3022,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   415,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   416,     -1,   1,    0,   0,     0,   0,     0,  96,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   417,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   418,     -1,   1,    0,   0,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   419,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   420,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   421,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   422, 0x133f,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   391, 0x1056,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   392,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   393,     -1,  46,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   394, 0x3029,  46,   74,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   395,     -1,  46,   74,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 78: pl1d_sp84 (78 + atck_level) */
const Sint32 pl1d_own_78[] = {
	CG_FRAME(    10,          0,    0,    0,   437, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_79[] = {
	CG_FRAME(     9,          0,    0,    0,   437, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_80[] = {
	CG_FRAME(     8,          0,    0,    0,   437, 0x1340,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1d_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    15,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_06_loop ),
};

const Sint32 pl1d_own_41[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,   1,   55,   4,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,   1,   56,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1024,   1,   57,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   373,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_60[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,   1,   89,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,   1,   90,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1024,   1,   91,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   373,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_61[] = {
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   358, 0x1023,   1,   92,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361, 0x1023,   1,   93,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1024,   1,   94,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   373,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_42[] = {
	CG_FRAME(     1,          0,    0,    0,   234, 0x300f,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   236, 0x1021,   1,    0,   0,     0,   0,     0, 158,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,   58,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,   58,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_62[] = {
	CG_FRAME(     1,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   236, 0x1021,   1,    0,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,   95,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,   95,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_63[] = {
	CG_FRAME(     1,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   236, 0x1021,   1,    0,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   1,   96,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,   1,   96,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_43[] = {
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   1,   59,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   1,   59,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   254,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_64[] = {
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250, 0x1024,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   1,   97,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   1,   97,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   254,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_65[] = {
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250, 0x1024,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   251,     -1,   1,   98,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   1,   98,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   254,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   255,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_44[] = {
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,   1,   60,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,   60,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_66[] = {
	CG_FRAME(     1,          0,    0,    0,   242, 0x300f,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,   1,   99,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,   99,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_67[] = {
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,   1,  100,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,  100,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   248,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_45[] = {
	CG_FRAME(     1,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,   61,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,   61,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_68[] = {
	CG_FRAME(     1,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212, 0x1023,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,  101,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_69[] = {
	CG_FRAME(     1,          0,    0,    0,   211, 0x300f,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212, 0x1023,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   213,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   214,     -1,   1,  102,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   216,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 70: pl1d_sp85 (70 + atck_level) */
const Sint32 pl1d_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   369,     -1,   1,   62,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   373,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,  103,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   373,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   309,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,   1,    0,   0,     0,   0,     0,   3,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,   1,   63,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x1340,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   320,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   415,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,   1,    0,   0,     0,   0,     0,  96,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,   1,    0,   0,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419,     -1,   1,   64,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   420,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   425,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_49[] = {
	CG_FRAME(     3,          0,    0,    0,   384, 0x133d,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385, 0x3008,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387, 0x1024,   1,   65,   4,     0,   0,     0,   0,    112,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393, 0x300a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x3029,   1,   66,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_71[] = {
	CG_FRAME(     3,          0,    0,    0,   384, 0x133d,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385, 0x3008,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387, 0x1024,   1,  104,   4,     0,   0,     0,   0,    112,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393, 0x300a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x3029,   1,  105,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_own_72[] = {
	CG_FRAME(     3,          0,    0,    0,   384, 0x133d,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   385, 0x3008,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   386,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387, 0x1024,   1,  106,   4,     0,   0,     0,   0,    112,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393, 0x300a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x3029,   1,  107,   4,     0,   0,     0,   0,    112,     0,      0,    4,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 40: pl1d_sp84 */
const Sint32 pl1d_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437, 0x1340,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   439,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 50: pl1d_sp90 (50 + atck_level) */
const Sint32 pl1d_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   309,     -1,   9,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    1,   310, 0x300f,   9,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,   9,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   312, 0x3019,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   313, 0x302b,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   316, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1,   9,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1,   9,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   313, 0x302b,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   316, 0x1340,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   317,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   318,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   320,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

const Sint32 pl1d_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   198, 0x1120,   1,    0,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   199,     -1,  28,    1,   0,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   200,     -1,  28,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   201,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   203,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   229, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   230,     -1,  29,    2,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   231,     -1,  29,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   232,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   233,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   204,     -1,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   206,     -1,  30,    5,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   207,     -1,  30,   22,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  30,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236, 0x1221,   1,    0,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  31,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,  31,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   239,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   212, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   1,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,  32,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_05[] = {
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,  33,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,  33,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,  34,    7,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,  34,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   222,     -1,  34,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   223, 0x1024,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224,     -1,  34,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,  34,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   227,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_07[] = {
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   250, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   253,     -1,  35,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl1d_sit_p00 */
const Sint32 pl1d_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   256, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   257,     -1,  36,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   258,     -1,  36,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   259,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   260,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   260,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl1d_sit_p00 */
const Sint32 pl1d_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   262,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x1221,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   264,     -1,  37,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   267,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   268, 0x1123,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   269,     -1,  38,   10,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   270,     -1,  38,   10,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   271,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   272,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   272,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   273,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274, 0x1224,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,  39,   12,   0,     0,   0,     0, 162,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,  39,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   277,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   278,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   278,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1d_jatck_set */
const Sint32 pl1d_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  40,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  40,   13,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  40,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  40,   13,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  40,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   282,     -1,  40,   13,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 16: pl1d_jatck_set */
const Sint32 pl1d_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  40,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  40,   17,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  40,   17,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  40,   17,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  40,   17,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   282,     -1,  40,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 13: pl1d_jatck_set */
const Sint32 pl1d_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   284,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   285, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,  41,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   287,     -1,  41,   28,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   288,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    37,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 17: pl1d_jatck_set */
const Sint32 pl1d_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   284,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   285, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,  41,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   287,     -1,  41,   28,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   288,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    37,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 14: pl1d_jatck_set */
const Sint32 pl1d_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   290, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  42,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    37,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 18: pl1d_jatck_set */
const Sint32 pl1d_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   290, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  42,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    37,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_51 ),
};

/* atck 15: pl1d_jatck_set */
const Sint32 pl1d_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  43,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    38,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

/* atck 19: pl1d_jatck_set */
const Sint32 pl1d_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  43,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297,     -1,  43,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  43,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    38,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1d_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   301,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   303,     -1,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   308, 0x1330,  45,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307, 0x1224,  45,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  45,   29,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  45,   29,   0,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  45,   29,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  45,   29,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  45,   29,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   307,     -1,  45,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   308,     -1,  45,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   308,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1d_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1d_nml_42_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_42_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl1d_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1d_nml_00 ),
};

const Sint32 pl1d_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	0x00006a80,
};

const Sint32 *const pl1d_shot_tbl[] = {
	pl1d_shot_00, pl1d_shot_01, pl1d_shot_02, pl1d_shot_03, pl1d_shot_04, pl1d_shot_04,
	pl1d_shot_04, pl1d_shot_07, pl1d_shot_08, 0,
};

const Sint32 pl1d_shot_00[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_01[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_02[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    5,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    6,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_03[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    7,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    8,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_04[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_07[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    9,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1d_shot_08[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 *const pl1d_ef_tbl[] = {
	pl1d_ef_00, pl1d_ef_01, pl1d_ef_02, pl1d_ef_03, pl1d_ef_04, pl1d_ef_05,
	pl1d_ef_06, pl1d_ef_00, pl1d_ef_08, 0,
};

const Sint32 pl1d_ef_00[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    1,     6,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl1d_ef_01[] = {
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl1d_ef_02[] = {
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl1d_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl1d_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl1d_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(    10,          0,    1,    0,   157,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(    10,  FRAME_END,    1,    0,   160,     -1 ),
};

const Sint32 pl1d_ef_08[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   164,     -1 ),
};

const Sint32 pl1d_ef_06[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   181,     -1 ),
};
