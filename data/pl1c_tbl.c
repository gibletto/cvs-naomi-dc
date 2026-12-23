/* Yuri (fighter 28): the animations, PL1C_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl1c_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1c_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1c.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1c_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1c_shot_NN, pl1c_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl1c_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1c_hit.c)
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

extern const Sint32 pl1c_nml_00[], pl1c_nml_01[], pl1c_nml_02[], pl1c_nml_03[], pl1c_nml_04[], pl1c_nml_05[],
	pl1c_nml_06[], pl1c_nml_06_loop[], pl1c_nml_07[], pl1c_nml_08[], pl1c_nml_09[], pl1c_nml_09_loop[],
	pl1c_nml_10[], pl1c_nml_11[], pl1c_nml_12[], pl1c_nml_12_loop[], pl1c_nml_13[], pl1c_nml_14[],
	pl1c_nml_15[], pl1c_nml_15_loop[], pl1c_nml_16[], pl1c_nml_16_loop[], pl1c_nml_17[], pl1c_nml_17_loop[],
	pl1c_nml_18[], pl1c_nml_51[], pl1c_nml_19[], pl1c_nml_19_loop[], pl1c_nml_20[], pl1c_nml_20_loop[],
	pl1c_nml_32[], pl1c_nml_34[], pl1c_nml_37[], pl1c_nml_38[], pl1c_nml_33[], pl1c_nml_35[], pl1c_nml_21[],
	pl1c_nml_22[], pl1c_nml_23[], pl1c_nml_23_loop[], pl1c_nml_24[], pl1c_nml_25[], pl1c_nml_26[],
	pl1c_nml_26_loop[], pl1c_nml_30[], pl1c_nml_30_loop[], pl1c_nml_31[], pl1c_nml_31_loop[], pl1c_nml_44[],
	pl1c_nml_44_loop[], pl1c_nml_47[], pl1c_nml_47_loop[], pl1c_nml_45[], pl1c_nml_45_loop[], pl1c_nml_46[],
	pl1c_nml_46_loop[], pl1c_nml_42[], pl1c_nml_42_loop[], pl1c_nml_36[], pl1c_nml_66[], pl1c_nml_64[],
	pl1c_nml_65[], pl1c_nml_27[], pl1c_atck_00[], pl1c_atck_01[], pl1c_atck_04[], pl1c_atck_05[],
	pl1c_atck_05_loop[], pl1c_atck_02[], pl1c_atck_03[], pl1c_atck_06[], pl1c_atck_07[], pl1c_atck_08[],
	pl1c_atck_09[], pl1c_atck_10[], pl1c_atck_11[], pl1c_atck_12[], pl1c_atck_16[], pl1c_atck_13[],
	pl1c_atck_17[], pl1c_atck_14[], pl1c_atck_18[], pl1c_atck_15[], pl1c_atck_19[], pl1c_atck_20[],
	pl1c_nml_54[], pl1c_nml_55[], pl1c_nml_56[], pl1c_nml_39[], pl1c_nml_39_loop[], pl1c_nml_40[],
	pl1c_own_31[], pl1c_own_32[], pl1c_own_82[], pl1c_own_82_loop[], pl1c_own_83[], pl1c_own_33[],
	pl1c_own_33_loop[], pl1c_own_65[], pl1c_own_66[], pl1c_own_67[], pl1c_own_84[], pl1c_own_27[],
	pl1c_own_00[], pl1c_own_61[], pl1c_own_62[], pl1c_own_02[], pl1c_own_04[], pl1c_own_63[], pl1c_own_64[],
	pl1c_own_06[], pl1c_own_14[], pl1c_own_15[], pl1c_own_16[], pl1c_own_17[], pl1c_own_18[], pl1c_own_19[],
	pl1c_own_20[], pl1c_own_21[], pl1c_own_22[], pl1c_own_24[], pl1c_own_26[], pl1c_own_68[], pl1c_own_73[],
	pl1c_own_69[], pl1c_own_74[], pl1c_own_29[], pl1c_own_29_loop[], pl1c_own_88[], pl1c_own_88_loop[],
	pl1c_own_30[], pl1c_own_08[], pl1c_own_08_loop[], pl1c_own_09[], pl1c_own_09_loop[], pl1c_own_10[],
	pl1c_own_11[], pl1c_own_12[], pl1c_own_12_loop[], pl1c_own_85[], pl1c_own_34[], pl1c_own_37[],
	pl1c_own_37_loop[], pl1c_own_40[], pl1c_own_40_loop[], pl1c_own_43[], pl1c_own_44[], pl1c_own_76[],
	pl1c_own_58[], pl1c_own_59[], pl1c_own_60[], pl1c_own_46[], pl1c_own_79[], pl1c_own_49[], pl1c_own_52[],
	pl1c_own_70[], pl1c_own_70_loop[], pl1c_own_55[], pl1c_own_53[], pl1c_own_71[], pl1c_own_71_loop[],
	pl1c_own_56[], pl1c_own_54[], pl1c_own_72[], pl1c_own_72_loop[], pl1c_own_57[], pl1c_dm_00[], pl1c_dm_01[],
	pl1c_dm_01_loop[], pl1c_dm_02[], pl1c_dm_02_loop[], pl1c_dm_03[], pl1c_dm_03_loop[], pl1c_dm_04[],
	pl1c_dm_04_loop[], pl1c_dm_05[], pl1c_dm_05_loop[], pl1c_dm_06[], pl1c_dm_06_loop[], pl1c_dm_07[],
	pl1c_dm_07_loop[], pl1c_dm_08[], pl1c_dm_08_loop[], pl1c_dm_09[], pl1c_dm_09_loop[], pl1c_dm_34[],
	pl1c_dm_19[], pl1c_dm_19_loop[], pl1c_dm_20[], pl1c_dm_21[], pl1c_dm_22[], pl1c_dm_27[], pl1c_dm_32[],
	pl1c_dm_32_loop[], pl1c_dm_33[], pl1c_dm_33_loop[], pl1c_nml_52[], pl1c_dm_44[], pl1c_dm_23[],
	pl1c_dm_23_loop[], pl1c_dm_46[], pl1c_dm_36[], pl1c_dm_37[], pl1c_dm_39[], pl1c_dm_41[], pl1c_dm_42[],
	pl1c_dm_24[], pl1c_dm_24_loop[], pl1c_dm_26[], pl1c_dm_25[], pl1c_dm_25_loop[], pl1c_dm_47[],
	pl1c_dm_47_loop[], pl1c_dm_48[], pl1c_dm_48_loop[], pl1c_unused_00[], pl1c_shot_tbl[], pl1c_shot_00[],
	pl1c_shot_00_loop[], pl1c_shot_03[], pl1c_shot_04[], pl1c_shot_05[], pl1c_shot_06[], pl1c_shot_07[],
	pl1c_shot_08[], pl1c_shot_09[], pl1c_shot_10[], pl1c_shot_11[], pl1c_shot_12[], pl1c_ef_00[],
	pl1c_unused_01[], pl1c_ef_03[], pl1c_ef_04[], pl1c_ef_05[], pl1c_ef_06[], pl1c_ef_07[], pl1c_ef_08[],
	pl1c_ef_09[], pl1c_ef_10[], pl1c_ef_11[], pl1c_ef_12[], pl1c_ef_13[], pl1c_ef_14[], pl1c_ef_15[],
	pl1c_ef_16[], pl1c_ef_17[];
extern const Sint32 *const pl1c_unk_04[], *const pl1c_nml_tbl[], *const pl1c_own_tbl[], *const pl1c_atck_tbl[],
	*const pl1c_dm_tbl[], *const pl1c_ef_tbl[];
extern const Sint32 *const *const pl1c_grp_tbl[];
extern const void *const pl1c_char_head[];

const void *const pl1c_char_head[] = {
	pl1c_grp_tbl, pl1c_unk_04, pl1c_shot_tbl, pl1c_ef_tbl,
};

const Sint32 *const pl1c_unk_04[] = {
	pl1c_nml_00, pl1c_own_31, pl1c_own_32, pl1c_own_10, pl1c_own_33, pl1c_own_65,
	0,
};

const Sint32 *const *const pl1c_grp_tbl[] = {
	pl1c_nml_tbl, pl1c_dm_tbl, pl1c_own_tbl, pl1c_atck_tbl, pl1c_nml_tbl, pl1c_dm_tbl,
	pl1c_own_tbl, pl1c_atck_tbl, pl1c_nml_tbl, pl1c_dm_tbl, pl1c_own_tbl, pl1c_atck_tbl,
};

const Sint32 *const pl1c_nml_tbl[] = {
	pl1c_nml_00, pl1c_nml_01, pl1c_nml_02, pl1c_nml_03, pl1c_nml_04, pl1c_nml_05,
	pl1c_nml_06, pl1c_nml_07, pl1c_nml_08, pl1c_nml_09, pl1c_nml_10, pl1c_nml_11,
	pl1c_nml_12, pl1c_nml_13, pl1c_nml_14, pl1c_nml_15, pl1c_nml_16, pl1c_nml_17,
	pl1c_nml_18, pl1c_nml_19, pl1c_nml_20, pl1c_nml_21, pl1c_nml_22, pl1c_nml_23,
	pl1c_nml_24, pl1c_nml_25, pl1c_nml_26, pl1c_nml_27, pl1c_nml_27, pl1c_nml_27,
	pl1c_nml_30, pl1c_nml_31, pl1c_nml_32, pl1c_nml_33, pl1c_nml_34, pl1c_nml_35,
	pl1c_nml_36, pl1c_nml_37, pl1c_nml_38, pl1c_nml_39, pl1c_nml_40, pl1c_nml_02,
	pl1c_nml_42, pl1c_nml_42, pl1c_nml_44, pl1c_nml_45, pl1c_nml_46, pl1c_nml_47,
	pl1c_nml_45, pl1c_nml_46, pl1c_nml_27, pl1c_nml_51, pl1c_nml_52, pl1c_nml_52,
	pl1c_nml_54, pl1c_nml_55, pl1c_nml_56, pl1c_nml_56, pl1c_nml_27, pl1c_nml_27,
	pl1c_nml_00, pl1c_nml_00, pl1c_nml_00, pl1c_nml_00, pl1c_nml_64, pl1c_nml_65,
	pl1c_nml_66, 0,
};

const Sint32 *const pl1c_own_tbl[] = {
	pl1c_own_00, pl1c_own_00, pl1c_own_02, pl1c_own_02, pl1c_own_04, pl1c_own_04,
	pl1c_own_06, pl1c_own_06, pl1c_own_08, pl1c_own_09, pl1c_own_10, pl1c_own_11,
	pl1c_own_12, pl1c_own_12, pl1c_own_14, pl1c_own_15, pl1c_own_16, pl1c_own_17,
	pl1c_own_18, pl1c_own_19, pl1c_own_20, pl1c_own_21, pl1c_own_22, pl1c_own_22,
	pl1c_own_24, pl1c_own_24, pl1c_own_26, pl1c_own_27, pl1c_nml_00, pl1c_own_29,
	pl1c_own_30, pl1c_own_31, pl1c_own_32, pl1c_own_33, pl1c_own_34, pl1c_own_34,
	pl1c_own_34, pl1c_own_37, pl1c_own_37, pl1c_own_37, pl1c_own_40, pl1c_own_40,
	pl1c_own_40, pl1c_own_43, pl1c_own_44, pl1c_own_44, pl1c_own_46, pl1c_own_46,
	pl1c_own_46, pl1c_own_49, pl1c_own_49, pl1c_own_49, pl1c_own_52, pl1c_own_53,
	pl1c_own_54, pl1c_own_55, pl1c_own_56, pl1c_own_57, pl1c_own_58, pl1c_own_59,
	pl1c_own_60, pl1c_own_61, pl1c_own_62, pl1c_own_63, pl1c_own_64, pl1c_own_65,
	pl1c_own_66, pl1c_own_67, pl1c_own_68, pl1c_own_69, pl1c_own_70, pl1c_own_71,
	pl1c_own_72, pl1c_own_73, pl1c_own_74, pl1c_nml_00, pl1c_own_76, pl1c_own_76,
	pl1c_own_76, pl1c_own_79, pl1c_own_79, pl1c_own_79, pl1c_own_82, pl1c_own_83,
	pl1c_own_84, pl1c_own_85, pl1c_own_85, pl1c_own_29, pl1c_own_88, pl1c_own_88,
	0,
};

const Sint32 *const pl1c_atck_tbl[] = {
	pl1c_atck_00, pl1c_atck_01, pl1c_atck_02, pl1c_atck_03, pl1c_atck_04, pl1c_atck_05,
	pl1c_atck_06, pl1c_atck_07, pl1c_atck_08, pl1c_atck_09, pl1c_atck_10, pl1c_atck_11,
	pl1c_atck_12, pl1c_atck_13, pl1c_atck_14, pl1c_atck_15, pl1c_atck_16, pl1c_atck_17,
	pl1c_atck_18, pl1c_atck_19, pl1c_atck_20, pl1c_nml_00, pl1c_nml_00, pl1c_nml_00,
	pl1c_nml_00, pl1c_nml_00, pl1c_nml_00, pl1c_nml_00, pl1c_nml_00, pl1c_nml_00,
	pl1c_nml_00, pl1c_nml_00, 0,
};

const Sint32 *const pl1c_dm_tbl[] = {
	pl1c_dm_00, pl1c_dm_01, pl1c_dm_02, pl1c_dm_03, pl1c_dm_04, pl1c_dm_05,
	pl1c_dm_06, pl1c_dm_07, pl1c_dm_08, pl1c_dm_09, pl1c_nml_21, pl1c_nml_22,
	pl1c_nml_23, pl1c_nml_24, pl1c_nml_25, pl1c_nml_26, pl1c_nml_27, pl1c_nml_27,
	pl1c_nml_27, pl1c_dm_19, pl1c_dm_20, pl1c_dm_21, pl1c_dm_22, pl1c_dm_23,
	pl1c_dm_24, pl1c_dm_25, pl1c_dm_26, pl1c_dm_27, pl1c_dm_19, pl1c_dm_21,
	pl1c_nml_30, pl1c_nml_31, pl1c_dm_32, pl1c_dm_33, pl1c_dm_34, pl1c_nml_00,
	pl1c_dm_36, pl1c_dm_37, pl1c_dm_37, pl1c_dm_39, pl1c_dm_39, pl1c_dm_41,
	pl1c_dm_42, pl1c_nml_52, pl1c_dm_44, pl1c_nml_00, pl1c_dm_46, pl1c_dm_47,
	pl1c_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1c_win0, pl1c_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl1c_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1c_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1c_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    48,     -1,   1,    0,   3,     0,   0,     0,  11,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1c_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0, 105,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1c_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    95,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1c_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    94,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1c_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    98,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    99,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1c_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   101,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    94,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1c_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_16_loop ),
};

/* nml 17: pl1c_sp03, pl1c_sp06, pl_mv031, pl_mv033 */
const Sint32 pl1c_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl1c_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    65,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    66,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    67,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1c_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1c_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    82,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1c_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    85,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    87,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    88,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    89,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    90,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    91,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1c_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl1c_throw2 */
const Sint32 pl1c_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1c_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   114,     -1,  14,    0,   3,     0,   0,     0,  24,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116,     -1,  14,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   117,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   119,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_37 ),
};

/* nml 38: pl1c_spa1, pl_dash_ism1 */
const Sint32 pl1c_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1c_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl1c_throw2 */
const Sint32 pl1c_nml_35[] = {
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1c_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1c_nml_22[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1c_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_23_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1c_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1c_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1c_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_26_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1c_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   138,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   139,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   140,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    95,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl1c_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   143,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   147,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   148,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_31_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_31_loop ),
};

const Sint32 pl1c_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    7,   187,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_44_loop ),
};

const Sint32 pl1c_nml_47[] = {
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    8,   191, 0xf008,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_47_loop ),
};

const Sint32 pl1c_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   200,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_45_loop ),
};

/* nml 46: pl1c_win2 */
const Sint32 pl1c_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    5,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_46_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0, 162,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_46_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1c_nml_42[] = {
	CG_FRAME(     4,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_42_loop ),
};

/* nml 36: pl1c_appear0 */
const Sint32 pl1c_nml_36[] = {
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175, 0xf001,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 66: pl1c_appear0 */
const Sint32 pl1c_nml_66[] = {
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   174, 0xf000,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: pl1c_appear0 */
const Sint32 pl1c_nml_64[] = {
	CG_FRAME(    18,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223, 0xf003,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 65: pl1c_appear0 */
const Sint32 pl1c_nml_65[] = {
	CG_FRAME(     1,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228, 0xf004,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   232,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   233,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    3,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   236,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1c_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

const Sint32 pl1c_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   239, 0x1120,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   240,     -1,   1,    1,   4,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   241,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   239,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   257, 0x1120,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   258,     -1,  29,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   259,     -1,  29,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   257,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   257,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   249, 0x1123,  36,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   250,     -1,  36,    3,   0,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   251,     -1,  36,    3,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   252,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254, 0x1123,  37,    0,   0,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,  38,    4,   4,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   267,     -1,  38,    4,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,  37,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_05_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_atck_05_loop ),
};

const Sint32 pl1c_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   242,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243, 0x1221,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,  31,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,  32,   23,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,  32,   23,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   260,     -1,  33,    0,   0,     0,   0,     0, 146,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262, 0x1221,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  58,    6,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   264,     -1,  58,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254, 0x1224,  37,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255,     -1,  37,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,  37,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   254,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   269,     -1,  40,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270, 0x1224,  41,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271,     -1,  42,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,  42,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   273,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   274,     -1,  41,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   274,     -1,  41,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   275, 0x1120,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   276,     -1,  43,    9,   4,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   277,     -1,  43,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   275,     -1,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   275,     -1,  43,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   278, 0x1221,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   279,     -1,  44,   11,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280,     -1,  45,   24,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   281,     -1,  45,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   282,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   284,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   285, 0x1123,  46,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   286,     -1,  46,   10,   4,     0,   0,     0, 122,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   287,     -1,  46,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   288,     -1,  46,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   288,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl1c_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   289,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290, 0x1224,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  48,   12,   4,     0,   0,     0, 160,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   292,     -1,  48,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   293,     -1,  48,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   294,     -1,  48,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   296,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1c_jatck_set */
const Sint32 pl1c_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   298, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,  49,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  49,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  49,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 16: pl1c_jatck_set */
const Sint32 pl1c_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   298, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   299,     -1,  49,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  49,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  49,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  49,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 13: pl1c_jatck_set */
const Sint32 pl1c_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305, 0x1221,  49,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  49,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   307,     -1,  49,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 17: pl1c_jatck_set */
const Sint32 pl1c_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305, 0x1221,  49,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  49,   19,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   307,     -1,  49,   83,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  49,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 14: pl1c_jatck_set */
const Sint32 pl1c_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   309, 0x1123,  50,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  50,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  50,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  50,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    71,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 18: pl1c_jatck_set */
const Sint32 pl1c_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   309, 0x1123,  50,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   310,     -1,  50,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  50,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  50,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   311,     -1,  50,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    71,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 15: pl1c_jatck_set */
const Sint32 pl1c_atck_15[] = {
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,  51,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   318,     -1,  51,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   319,     -1,  51,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

/* atck 19: pl1c_jatck_set */
const Sint32 pl1c_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   314,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,  51,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   318,     -1,  51,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   319,     -1,  51,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_51 ),
};

const Sint32 pl1c_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   320,     -1,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321, 0x1023,  59,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   322, 0x300c,  59,   27,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   323,     -1,  59,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1c_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1c_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl1c_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1c_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   130,     -1,  28,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,  28,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   135,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1c_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_nml_00 ),
};

/* own 31: pl1c_nage0 */
const Sint32 pl1c_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   355, 0x300c,   1,    0,   0,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   356, 0x302b,   1,    0,   0,     0,   0,     0, 160,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   358,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   359,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   361,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 32: pl1c_nage0 */
const Sint32 pl1c_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     8,          0,    8,    0,   407, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    8,    0,   409, 0x1333,   1,    0,   3,     0,   0,     0, 168,    208,    12,      0,    0,     0 ),
	CG_FRAME(    15,          0,   16,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 82: pl1c_nage4 */
const Sint32 pl1c_own_82[] = {
	CG_FRAME(     6,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   412, 0x133a,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_82_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   416,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_82_loop ),
};

/* own 83: pl1c_nage5 */
const Sint32 pl1c_own_83[] = {
	CG_FRAME(     2,          0,    0,    0,   417, 0x300a,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 33: pl1c_jnage0 */
const Sint32 pl1c_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   421, 0x3008,   1,    0,   1,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
};

const Sint32 pl1c_own_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   425,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_NEXT( pl1c_own_33_loop ),
};

/* own 65: pl1c_jnage1 */
const Sint32 pl1c_own_65[] = {
	CG_FRAME(     8,          0,    0,    1,   426,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   426,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
};

/* own 66: pl1c_jnage2 */
const Sint32 pl1c_own_66[] = {
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_67[] = {
	CG_FRAME(     4,          0,    0,    0,   430,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   435,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   439,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 84: pl1c_jnage3 */
const Sint32 pl1c_own_84[] = {
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   420,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 27: pl1c_sp60 */
const Sint32 pl1c_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   157, 0x3011,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   326, 0x3019,  52,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    5,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(    28,          0,    0,    1,   330, 0x3028,  53,    0,   1,     0,   0,     0, 160,    136,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  53,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   333,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 61: pl1c_sp10 (61 + atck_level) */
const Sint32 pl1c_own_61[] = {
	CG_FRAME(     3,          0,    0,    0,   326, 0x3019,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0, 160,    136,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,   328,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  53,    0,   0,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(    13,          0,    0,    1,   330, 0x3028,  53,    0,   0,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(     9,          0,    0,    0,   331,     -1,  53,    0,   3,     0,   0,     0, 160,    136,     0,      0,    7,     0 ),
	CG_FRAME(     8,          0,    0,    0,   332,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   333,     -1,  53,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   333,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_62[] = {
	CG_FRAME(     3,          0,    0,    0,   326, 0x3019,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0, 160,    136,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  53,    0,   0,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(    15,          0,    0,    1,   330, 0x3028,  53,    0,   0,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(     9,          0,    0,    0,   331,     -1,  53,    0,   3,     0,   0,     0, 160,    136,     0,      0,    7,     0 ),
	CG_FRAME(     8,          0,    0,    0,   332,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   333,     -1,  53,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   333,     -1,  53,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 2: pl1c_sp00, pl1c_sp00 (2 + atck_level) */
const Sint32 pl1c_own_02[] = {
	CG_FRAME(    10,  FRAME_END,    0,    0,    64,     -1,   3,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_04[] = {
	CG_FRAME(     1,          0,    0,    0,   303, 0x3018,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   345,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    1,   346, 0x3028,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   347,     -1,  60,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 63: pl1c_sp04 (63 + atck_level) */
const Sint32 pl1c_own_63[] = {
	CG_FRAME(     1,          0,    0,    0,   303, 0x3018,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   345, 0x3028,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  60,   47,   4,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,    0,   3,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,    0,   3,     0,   0,     0,   0,    136,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   347,     -1,  60,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_64[] = {
	CG_FRAME(     1,          0,    0,    0,   303, 0x3018,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   13,     0 ),
	CG_FRAME(     3,          0,    0,    0,   345, 0x3028,  60,    0,   0,     0,   0,     0,   0,    136,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  60,   48,   4,     0,   0,     0,   0,    136,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,   48,   4,     0,   0,     0,   0,    136,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,   347,     -1,  60,   48,   4,     0,   0,     0,   0,    136,     0,      0,   17,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   347,     -1,  60,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_06[] = {
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 14: pl1c_sp40 (14 + atck_level) */
const Sint32 pl1c_own_14[] = {
	CG_FRAME(     2,          0,    0,    0,   392, 0x301c,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x133a,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,  62,   28,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   389, 0x133c,  55,   29,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   389,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_15[] = {
	CG_FRAME(     2,          0,    0,    0,   392, 0x301c,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   387, 0x133a,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   388,     -1,   9,   30,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    1,   389, 0x133c,  55,   31,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   389,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 16: pl1c_sp41 (16 + atck_level) */
const Sint32 pl1c_own_16[] = {
	CG_FRAME(     4,          0,    0,    1,   390,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   391,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_17[] = {
	CG_FRAME(     8,          0,    0,    1,   390,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   391,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 18: pl1c_sp42 (18 + atck_level) */
const Sint32 pl1c_own_18[] = {
	CG_FRAME(     4,          0,    0,    1,   392, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_19[] = {
	CG_FRAME(     5,          0,    0,    2,   392, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    2,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_20[] = {
	CG_FRAME(     2,          0,    0,    0,   393, 0x301d,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,   9,   32,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   395, 0x133c,  55,   33,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   395,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_21[] = {
	CG_FRAME(     2,          0,    0,    0,   393, 0x301d,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,   9,   34,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   395, 0x133c,  55,   35,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   395,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_22[] = {
	CG_FRAME(     4,          0,    0,    1,   396,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   398,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   399, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   401,     -1,   9,    0,   0,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   402, 0x3021,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    1,   403,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    1,   403,     -1,   9,    0,   0,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   403,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 68: pl1c_sp20 (68 + atck_level) */
const Sint32 pl1c_own_68[] = {
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337, 0x301b,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   338, 0x302a,  61,    0,   0,     0,   1,     0, 152,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   342,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 73: pl1c_sp22 (73 + atck_level) */
const Sint32 pl1c_own_73[] = {
	CG_FRAME(     6,          0,    0,    0,   342,     -1,  61,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   344,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_69[] = {
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337, 0x301b,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   338, 0x302a,  61,    0,   0,     0,   1,     0, 152,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   342,     -1,  61,    0,   3,     0,   1,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_74[] = {
	CG_FRAME(     7,          0,    0,    0,   342,     -1,  61,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   343,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   344,     -1,   1,    0,   3,     0, 255,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 87: pl1c_sp70 (87 + atck_level) */
const Sint32 pl1c_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   365, 0x3020,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   365,     -1,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   366,     -1,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   334,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   335,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   335,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  56,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   368, 0x302d,  57,    0,   1,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_29_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  57,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  57,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,  57,    0,   1,     0,   0,     0, 162,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_29_loop ),
};

const Sint32 pl1c_own_88[] = {
	CG_FRAME(     4,          0,    0,    0,   365, 0x3020,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    1,    0,   365,     -1,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   366,     -1,   9,    0,   1,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   334,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   335,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   9,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   367,     -1,  56,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   368, 0x302d,  57,    0,   1,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_88_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  57,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,  57,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,  57,    0,   1,     0,   0,     0, 162,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_88_loop ),
};

/* own 30: pl1c_sp74 */
const Sint32 pl1c_own_30[] = {
	CG_FRAME(     5,          0,    0,    0,   372,     -1,  57,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,  57,    0,   3,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 8: pl1c_sp30 (8 + atck_level) */
const Sint32 pl1c_own_08[] = {
	CG_FRAME(     4,          0,    0,    1,   344, 0x3029,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   116, 0x301a,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   348,     -1,  54,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   349,     -1,  54,   21,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_08_loop ),
};

const Sint32 pl1c_own_09[] = {
	CG_FRAME(     9,          0,    0,    1,   344, 0x3029,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   116, 0x301a,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_09_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   348,     -1,  54,   22,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   349,     -1,  54,   22,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_09_loop ),
};

/* own 10: pl1c_sp31 (10 + atck_level) */
const Sint32 pl1c_own_10[] = {
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0, 160,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    14,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   355, 0x300c,   1,    0,   3,     0,   0,     0, 160,    136,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356, 0x302c,   1,    0,   3,     0,   0,     0,   0,    136,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0, 160,    136,    17,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_11[] = {
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    22,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0, 160,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0,   0,    136,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   352, 0x302b,   1,    0,   3,     0,   0,     0, 160,    136,     2,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    14,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   355, 0x300c,   1,    0,   3,     0,   0,     0, 160,    136,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356, 0x302c,   1,    0,   3,     0,   0,     0,   0,    136,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0, 160,    136,    17,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    136,    18,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 12: pl1c_sp31 (12 + atck_level) */
const Sint32 pl1c_own_12[] = {
	CG_FRAME(    13,          0,    0,    0,   362, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	0x00000004,
};

const Sint32 pl1c_own_12_loop[] = {
	CG_FRAME(   107,          1,   -1,   -1,     1, 0x0003,   0,    0,   0,   136,   0,     0,   0,      0,     4,      0,    0,     0 ),
	CG_FRAME(   108,          1,   -1,   -1,     1, 0x0003,   0,    0,   0,   136,   0,     0,   0,      0,     4,      0,    0,     1 ),
	CG_FRAME(    88,          1,   -1,   -1,     1, 0x0003,   0,    0,   0,   136,   0,     0,   0,      0,     4,     64,    0,     1 ),
	0xffff0158,
	0x00030001,
	0x88000000,
	0x00000000,
};

/* own 85: pl1c_sp31 (85 + atck_level) */
const Sint32 pl1c_own_85[] = {
	CG_FRAME(    14,          0,    0,    0,   362, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 34: pl1c_sp90 (34 + atck_level) */
const Sint32 pl1c_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   365, 0x300f,   9,    0,   0,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   366,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   9,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   134,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   136,     -1,   9,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   116,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 37: pl1c_sp92 (37 + atck_level) */
const Sint32 pl1c_own_37[] = {
	CG_FRAME(     4,          0,    0,    1,   116,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_37_loop[] = {
	CG_FRAME(     7,          0,    0,    0,   114,     -1,  14,   38,   0,     0,   0,     0,  24,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,  14,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116, 0x1336,  14,   38,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   117,     -1,  14,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,  14,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   119, 0x1337,  14,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_37_loop ),
};

/* own 40: pl1c_sp93 (40 + atck_level) */
const Sint32 pl1c_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,   375, 0x301f,   1,   40,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_40_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   378,     -1,   1,   41,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   380,     -1,   1,   42,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   381,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_40_loop ),
};

/* own 43: pl1c_sp94 (43 + atck_level) */
const Sint32 pl1c_own_43[] = {
	CG_FRAME(     4,          0,    0,    1,   382,     -1,   1,   43,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_44[] = {
	CG_FRAME(     4,          0,    0,    1,   382,     -1,   1,   78,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 76: pl1c_sp95 (76 + atck_level) */
const Sint32 pl1c_own_76[] = {
	CG_FRAME(     4,          0,    0,    0,    92, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 58: pl1c_sp94 */
const Sint32 pl1c_own_58[] = {
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   1,   82,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   382,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   383,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   384,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   385,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   386,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    90,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_59[] = {
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x3009,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   346,     -1,   1,   44,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,   44,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 60: pl1c_sp99 */
const Sint32 pl1c_own_60[] = {
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    72,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 46: pl1c_sp93 (46 + atck_level) */
const Sint32 pl1c_own_46[] = {
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   32,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 79: pl1c_sp96 (79 + atck_level) */
const Sint32 pl1c_own_79[] = {
	CG_FRAME(     4,          0,    0,    0,    92, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 49: pl1c_sp93 (49 + atck_level) */
const Sint32 pl1c_own_49[] = {
	CG_FRAME(     6,          0,    0,    0,   250, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   252,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 52: pl1c_sp80 (52 + atck_level) */
const Sint32 pl1c_own_52[] = {
	CG_FRAME(     4,          0,    0,    0,   400, 0x3021,   9,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   401,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   402,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   403,     -1,   9,    0,   2,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392, 0x3022,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x133a,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,   49,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1021,  55,   50,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   392,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   51,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   392,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   394,     -1,   1,   52,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   395,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   396,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 70: pl1c_sp84 (70 + atck_level) */
const Sint32 pl1c_own_70[] = {
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_70_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   398,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_70_loop ),
};

/* own 55: pl1c_sp85 (55 + atck_level) */
const Sint32 pl1c_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   399, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   400, 0x3021,   9,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   401,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   402,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   403,     -1,   9,    0,   2,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392, 0x3022,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x133a,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,   53,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1021,  55,   54,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   392,     -1,   1,    0,   2,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   55,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   56,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   392,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   394,     -1,   1,   57,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   395,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   396,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_71[] = {
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_71_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   398,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_71_loop ),
};

const Sint32 pl1c_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   399, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,   400, 0x3021,   9,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   401,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   402,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   403,     -1,   9,    0,   2,     0,   0,     0, 161,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392, 0x3022,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,   58,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1021,  55,   59,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   392,     -1,   1,    0,   2,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   60,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   2,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   61,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   392,     -1,   1,    0,   2,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   393, 0x3022,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394,     -1,   1,   62,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   395, 0x1021,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   399,     -1,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   392,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   393, 0x133a,   1,    0,   2,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   394,     -1,   1,   63,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   395,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   396,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_own_72_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   398,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_own_72_loop ),
};

const Sint32 pl1c_own_57[] = {
	CG_FRAME(     4,          0,    0,    0,   399, 0x1340,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   441,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   442,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   443,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   444,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   445,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   446,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   447,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   448,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   473,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   460,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_00 ),
};

const Sint32 pl1c_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1c_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_01_loop ),
};

const Sint32 pl1c_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1c_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1c_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   442,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   443,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1c_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   440,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_03_loop ),
};

const Sint32 pl1c_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1c_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1c_dm_04_loop ),
};

const Sint32 pl1c_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1c_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1c_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1c_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   447,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   446,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1c_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   444,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1c_dm_06_loop ),
};

const Sint32 pl1c_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1c_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1c_dm_07_loop ),
};

const Sint32 pl1c_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   451,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   450,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1c_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1c_dm_08_loop ),
};

const Sint32 pl1c_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   452,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   451,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1c_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   449,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1c_dm_09_loop ),
};

const Sint32 pl1c_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1c_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1c_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1c_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1c_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1c_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1c_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   464,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1c_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   465,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1c_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   467,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1c_dm_27 ),
};

const Sint32 pl1c_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   448,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_32_loop ),
};

const Sint32 pl1c_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   446,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1c_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1c_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl1c_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1c_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   155,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   156,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   155,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   154,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   454,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   456,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_23_loop ),
};

const Sint32 pl1c_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   453,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   466,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1c_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1c_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1c_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1c_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   460,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1c_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   461,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1c_dm_42 ),
};

const Sint32 pl1c_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   458,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   459,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    91,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1c_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1c_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   103,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   105,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1c_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   478,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   479,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   480,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   465, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   103,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   105,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1c_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   440,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   478,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   479,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   480,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   481, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   482,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   483,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   484,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   465, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   466,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_dm_48_loop ),
};

const Sint32 pl1c_unused_00[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

const Sint32 pl1c_shot_tbl[] = {
	( Sint32 )pl1c_shot_00,
	( Sint32 )pl1c_shot_00,
	( Sint32 )pl1c_shot_00,
	( Sint32 )pl1c_shot_03,
	( Sint32 )pl1c_shot_04,
	( Sint32 )pl1c_shot_05,
	( Sint32 )pl1c_shot_06,
	( Sint32 )pl1c_shot_07,
	( Sint32 )pl1c_shot_08,
	( Sint32 )pl1c_shot_09,
	( Sint32 )pl1c_shot_10,
	( Sint32 )pl1c_shot_11,
	( Sint32 )pl1c_shot_12,
	( Sint32 )0,
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_00[] = {
	CG_FRAME(     4,          0,    0,    0,     0,     -1,   1,    1,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     1,     -1,   1,    1,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1c_shot_00_loop ),
};

const Sint32 pl1c_shot_03[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_04[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_05[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   3,    5,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_06[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   3,    7,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,    8,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_07[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,    9,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_08[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,   11,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    -1,     -1,   2,   12,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_09[] = {
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,   13,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    -1,     -1,   2,   14,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    -1,     -1,   2,   14,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_10[] = {
	CG_FRAME(    12,          0,    0,    0,    -1,     -1,   2,   15,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    -1,     -1,   2,   16,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    -1,     -1,   2,   16,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_11[] = {
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   3,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   3,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   3,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    17,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    24,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1c_shot_12[] = {
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   3,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   3,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   3,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    13,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    14,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    15,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    17,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    24,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 *const pl1c_ef_tbl[] = {
	pl1c_ef_00, pl1c_ef_00, pl1c_ef_00, pl1c_ef_03, pl1c_ef_04, pl1c_ef_05,
	pl1c_ef_06, pl1c_ef_07, pl1c_ef_08, pl1c_ef_09, pl1c_ef_10, pl1c_ef_11,
	pl1c_ef_12, pl1c_ef_13, pl1c_ef_14, pl1c_ef_15, pl1c_ef_16, pl1c_ef_17,
	0,
};

const Sint32 pl1c_ef_00[] = {
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   3,    0,   0,     0,  25,     0, 255,    255,     3,      0,    0,     0 ),
};

const Sint32 pl1c_unused_01[] = {	/* nothing reaches it */
	0xffff001a,
	0x00000003,
	0xffff001b,
	0x00000003,
	0xffff001c,
	0x00000003,
	0xffff001d,
	0x00000003,
	0xffff001e,
	0x00004003,
	0xffff001f,
	0x00000003,
	0xffff0020,
	0x00000003,
	0xffff0021,
	0x00000003,
	0xffff0022,
	0x00000003,
	0xffff0023,
	0x00000003,
	0xffff0024,
	0x00000003,
	0xffff0025,
	0x00000003,
	0xffff0026,
	0x00004003,
	0xffff0027,
};

const Sint32 pl1c_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl1c_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    26,     -1 ),
};

const Sint32 pl1c_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    27,     -1 ),
};

const Sint32 pl1c_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    28,     -1 ),
};

const Sint32 pl1c_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    30,     -1 ),
};

const Sint32 pl1c_ef_08[] = {
	0x00000003,
	0xffff001e,
};

const Sint32 pl1c_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl1c_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl1c_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    33,     -1 ),
};

const Sint32 pl1c_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl1c_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    35,     -1 ),
};

const Sint32 pl1c_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl1c_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl1c_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    38,     -1 ),
};

const Sint32 pl1c_ef_17[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    39,     -1 ),
};
