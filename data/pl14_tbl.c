/* Mai Shiranui (fighter 20): the animations, PL14_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl14_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl14_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl14.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl14_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl14_shot_NN, pl14_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl14_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl14_hit.c)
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

extern const Sint32 pl14_nml_00[], pl14_nml_01[], pl14_nml_02[], pl14_nml_03[], pl14_nml_04[], pl14_nml_05[],
	pl14_nml_06[], pl14_nml_06_loop[], pl14_nml_07[], pl14_nml_08[], pl14_nml_09[], pl14_nml_09_loop[],
	pl14_nml_10[], pl14_nml_11[], pl14_nml_12[], pl14_nml_12_loop[], pl14_nml_13[], pl14_nml_14[],
	pl14_nml_15[], pl14_nml_15_loop[], pl14_nml_16[], pl14_nml_16_loop[], pl14_nml_17[], pl14_nml_17_loop[],
	pl14_nml_18[], pl14_nml_51[], pl14_nml_19[], pl14_nml_19_loop[], pl14_nml_20[], pl14_nml_20_loop[],
	pl14_nml_30[], pl14_nml_30_loop[], pl14_nml_31[], pl14_nml_31_loop[], pl14_nml_32[], pl14_nml_34[],
	pl14_nml_36[], pl14_nml_64[], pl14_nml_42[], pl14_nml_44[], pl14_nml_45[], pl14_nml_47[], pl14_nml_37[],
	pl14_nml_38[], pl14_nml_33[], pl14_nml_35[], pl14_nml_60[], pl14_nml_21[], pl14_nml_22[], pl14_nml_23[],
	pl14_nml_23_loop[], pl14_nml_24[], pl14_nml_25[], pl14_nml_26[], pl14_nml_26_loop[], pl14_dm_00[],
	pl14_dm_01[], pl14_dm_01_loop[], pl14_dm_02[], pl14_dm_02_loop[], pl14_dm_03[], pl14_dm_03_loop[],
	pl14_dm_04[], pl14_dm_04_loop[], pl14_dm_05[], pl14_dm_05_loop[], pl14_dm_06[], pl14_dm_06_loop[],
	pl14_dm_07[], pl14_dm_07_loop[], pl14_dm_08[], pl14_dm_08_loop[], pl14_dm_09[], pl14_dm_09_loop[],
	pl14_dm_34[], pl14_dm_19[], pl14_dm_19_loop[], pl14_dm_20[], pl14_dm_21[], pl14_dm_22[], pl14_dm_27[],
	pl14_dm_32[], pl14_dm_32_loop[], pl14_dm_33[], pl14_dm_33_loop[], pl14_dm_43[], pl14_dm_44[],
	pl14_nml_52[], pl14_dm_23[], pl14_dm_23_loop[], pl14_dm_46[], pl14_dm_36[], pl14_dm_37[], pl14_dm_39[],
	pl14_dm_41[], pl14_dm_42[], pl14_dm_24[], pl14_dm_24_loop[], pl14_dm_26[], pl14_dm_25[], pl14_dm_25_loop[],
	pl14_dm_47[], pl14_dm_47_loop[], pl14_dm_48[], pl14_dm_48_loop[], pl14_nml_39[], pl14_nml_39_loop[],
	pl14_nml_40[], pl14_own_00[], pl14_own_00_loop[], pl14_unused_00[], pl14_unused_01[], pl14_own_05[],
	pl14_own_05_loop[], pl14_own_42[], pl14_own_42_loop[], pl14_own_43[], pl14_own_43_loop[], pl14_own_07[],
	pl14_own_44[], pl14_own_41[], pl14_own_03[], pl14_own_50[], pl14_unused_02[], pl14_own_08[], pl14_own_09[],
	pl14_own_09_loop[], pl14_own_11[], pl14_own_11_loop[], pl14_own_10[], pl14_own_10_loop[], pl14_own_33[],
	pl14_own_45[], pl14_own_34[], pl14_own_34_loop[], pl14_own_36[], pl14_own_36_loop[], pl14_own_46[],
	pl14_own_46_loop[], pl14_own_47[], pl14_own_47_loop[], pl14_own_48[], pl14_own_48_loop[], pl14_own_35[],
	pl14_own_35_loop[], pl14_own_02[], pl14_own_20[], pl14_own_20_loop[], pl14_own_21[], pl14_own_21_loop[],
	pl14_own_22[], pl14_own_22_loop[], pl14_own_37[], pl14_own_37_loop[], pl14_own_38[], pl14_own_38_loop[],
	pl14_own_39[], pl14_own_40[], pl14_own_13[], pl14_own_13_loop[], pl14_nml_54[], pl14_nml_55[],
	pl14_nml_56[], pl14_own_15[], pl14_own_15_loop[], pl14_nml_58[], pl14_nml_58_loop[], pl14_own_17[],
	pl14_own_18[], pl14_own_18_loop[], pl14_own_19[], pl14_own_19_loop[], pl14_own_23[], pl14_own_23_loop[],
	pl14_own_24[], pl14_own_24_loop[], pl14_own_25[], pl14_own_25_loop[], pl14_own_27[], pl14_own_27_loop[],
	pl14_own_28[], pl14_own_28_loop[], pl14_own_30[], pl14_own_29[], pl14_own_29_loop[], pl14_own_32[],
	pl14_own_32_loop[], pl14_atck_00[], pl14_atck_01[], pl14_atck_02[], pl14_atck_03[], pl14_atck_04[],
	pl14_atck_05[], pl14_atck_06[], pl14_atck_07[], pl14_atck_08[], pl14_atck_09[], pl14_atck_10[],
	pl14_atck_11[], pl14_atck_12[], pl14_atck_16[], pl14_atck_13[], pl14_atck_17[], pl14_atck_14[],
	pl14_atck_18[], pl14_atck_15[], pl14_atck_19[], pl14_own_53[], pl14_own_54[], pl14_shot_00[],
	pl14_shot_00_loop[], pl14_shot_02[], pl14_shot_02_loop[], pl14_shot_03[], pl14_shot_04[], pl14_shot_06[],
	pl14_shot_06_loop[], pl14_shot_07[], pl14_shot_07_loop[], pl14_shot_08[], pl14_shot_08_loop[],
	pl14_shot_13[], pl14_shot_13_loop[], pl14_shot_14[], pl14_shot_14_loop[], pl14_shot_15[],
	pl14_shot_15_loop[], pl14_shot_10[], pl14_shot_12[], pl14_ef_23[], pl14_ef_25[], pl14_ef_27[],
	pl14_ef_01[], pl14_ef_02[], pl14_ef_03[], pl14_ef_04[], pl14_ef_05[], pl14_ef_06[], pl14_ef_07[],
	pl14_ef_00[], pl14_ef_09[], pl14_ef_10[], pl14_ef_11[], pl14_ef_12[], pl14_ef_13[], pl14_ef_14[],
	pl14_ef_15[], pl14_ef_16[], pl14_ef_17[], pl14_ef_18[], pl14_ef_19[], pl14_ef_20[], pl14_ef_20_loop[],
	pl14_ef_22[], pl14_ef_21[];
extern const Sint32 *const pl14_unk_04[], *const pl14_nml_tbl[], *const pl14_own_tbl[], *const pl14_atck_tbl[],
	*const pl14_dm_tbl[], *const pl14_shot_tbl[], *const pl14_ef_tbl[];
extern const Sint32 *const *const pl14_grp_tbl[];
extern const void *const pl14_char_head[];

const void *const pl14_char_head[] = {
	pl14_grp_tbl, pl14_unk_04, pl14_shot_tbl, pl14_ef_tbl,
};

const Sint32 *const pl14_unk_04[] = {
	pl14_own_13, pl14_own_15, pl14_nml_58, pl14_own_17, 0,
};

const Sint32 *const *const pl14_grp_tbl[] = {
	pl14_nml_tbl, pl14_dm_tbl, pl14_own_tbl, pl14_atck_tbl, pl14_nml_tbl, pl14_dm_tbl,
	pl14_own_tbl, pl14_atck_tbl, pl14_nml_tbl, pl14_dm_tbl, pl14_own_tbl, pl14_atck_tbl,
};

const Sint32 *const pl14_nml_tbl[] = {
	pl14_nml_00, pl14_nml_01, pl14_nml_02, pl14_nml_03, pl14_nml_04, pl14_nml_05,
	pl14_nml_06, pl14_nml_07, pl14_nml_08, pl14_nml_09, pl14_nml_10, pl14_nml_11,
	pl14_nml_12, pl14_nml_13, pl14_nml_14, pl14_nml_15, pl14_nml_16, pl14_nml_17,
	pl14_nml_18, pl14_nml_19, pl14_nml_20, pl14_nml_21, pl14_nml_22, pl14_nml_23,
	pl14_nml_24, pl14_nml_25, pl14_nml_26, pl14_nml_00, pl14_nml_00, pl14_nml_00,
	pl14_nml_30, pl14_nml_31, pl14_nml_32, pl14_nml_33, pl14_nml_34, pl14_nml_35,
	pl14_nml_36, pl14_nml_37, pl14_nml_38, pl14_nml_39, pl14_nml_40, pl14_nml_02,
	pl14_nml_42, pl14_nml_42, pl14_nml_44, pl14_nml_45, pl14_nml_44, pl14_nml_47,
	pl14_nml_44, pl14_nml_45, pl14_nml_00, pl14_nml_51, pl14_nml_52, pl14_nml_52,
	pl14_nml_54, pl14_nml_55, pl14_nml_56, pl14_nml_56, pl14_nml_58, pl14_nml_58,
	pl14_nml_60, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_64, 0,
};

const Sint32 *const pl14_own_tbl[] = {
	pl14_own_00, pl14_own_00, pl14_own_02, pl14_own_03, pl14_own_03, pl14_own_05,
	pl14_own_05, pl14_own_07, pl14_own_08, pl14_own_09, pl14_own_10, pl14_own_11,
	pl14_nml_54, pl14_own_13, pl14_nml_54, pl14_own_15, pl14_nml_58, pl14_own_17,
	pl14_own_18, pl14_own_19, pl14_own_20, pl14_own_21, pl14_own_22, pl14_own_23,
	pl14_own_24, pl14_own_25, pl14_own_25, pl14_own_27, pl14_own_28, pl14_own_29,
	pl14_own_30, pl14_own_30, pl14_own_32, pl14_own_33, pl14_own_34, pl14_own_35,
	pl14_own_36, pl14_own_37, pl14_own_38, pl14_own_39, pl14_own_40, pl14_own_41,
	pl14_own_42, pl14_own_43, pl14_own_44, pl14_own_45, pl14_own_46, pl14_own_47,
	pl14_own_48, pl14_own_35, pl14_own_50, pl14_own_50, pl14_nml_00, pl14_own_53,
	pl14_own_54, 0,
};

const Sint32 *const pl14_atck_tbl[] = {
	pl14_atck_00, pl14_atck_01, pl14_atck_02, pl14_atck_03, pl14_atck_04, pl14_atck_05,
	pl14_atck_06, pl14_atck_07, pl14_atck_08, pl14_atck_09, pl14_atck_10, pl14_atck_11,
	pl14_atck_12, pl14_atck_13, pl14_atck_14, pl14_atck_15, pl14_atck_16, pl14_atck_17,
	pl14_atck_18, pl14_atck_19, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00,
	pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00, pl14_nml_00,
	pl14_nml_00, pl14_nml_00, 0,
};

const Sint32 *const pl14_dm_tbl[] = {
	pl14_dm_00, pl14_dm_01, pl14_dm_02, pl14_dm_03, pl14_dm_04, pl14_dm_05,
	pl14_dm_06, pl14_dm_07, pl14_dm_08, pl14_dm_09, pl14_nml_21, pl14_nml_22,
	pl14_nml_23, pl14_nml_24, pl14_nml_25, pl14_nml_26, pl14_nml_00, pl14_nml_00,
	pl14_nml_00, pl14_dm_19, pl14_dm_20, pl14_dm_21, pl14_dm_22, pl14_dm_23,
	pl14_dm_24, pl14_dm_25, pl14_dm_26, pl14_dm_27, pl14_dm_19, pl14_dm_21,
	pl14_nml_30, pl14_nml_31, pl14_dm_32, pl14_dm_33, pl14_dm_34, pl14_nml_00,
	pl14_dm_36, pl14_dm_37, pl14_dm_37, pl14_dm_39, pl14_dm_39, pl14_dm_41,
	pl14_dm_42, pl14_dm_43, pl14_dm_44, pl14_nml_00, pl14_dm_46, pl14_dm_47,
	pl14_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl14_win0, pl14_appear1, pl14_appear021, pl_init, pl_mv000, plxx_lost0, pl_win_set,
   pl_time_over, pl_to_normal; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl14_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl14_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   217,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl14_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   218,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   219,     -1,  28,    0,   3,     0,   0,     0,  17,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   220,     -1,  28,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   221,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   225,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl14_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   226,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,  28,    0,   3,     0,   0,     0, 115,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,  28,    0,   3,     0,   0,     0,  99,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   232,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   233,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl14_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   217,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl14_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   257,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   217,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   217,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl14_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl14_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   263,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   257,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   217,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl14_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_16_loop ),
};

/* nml 17: pl14_sp84, pl14_spa4, pl_mv031, pl_mv033 */
const Sint32 pl14_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl14_nml_18[] = {
	CG_FRAME(     9,          0,    0,    0,   234,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl14_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   243,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl14_nml_19[] = {
	CG_FRAME(     3,          0,    0,    0,   234,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   241,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   243,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl14_nml_20[] = {
	CG_FRAME(     3,          0,    0,    0,   245,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   250,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   254,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_20_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl14_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   298,     -1,  12,    0,   3,     0,   0,     0, 171,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   300,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   301,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl14_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   298,     -1,  13,    0,   3,     0,   0,     0, 171,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   299,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   300,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   301,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   259,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_31_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_31_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl14_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   270,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl14_catch1 */
const Sint32 pl14_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 36: pl14_appear0 */
const Sint32 pl14_nml_36[] = {
	CG_FRAME(    22,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329, 0xf001,   1,    0,   3,     0,   0,     0, 151,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331, 0x0020,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: pl14_appear020 */
const Sint32 pl14_nml_64[] = {
	CG_FRAME(    48,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0, 137,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0, 150,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0, 150,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402, 0x1055,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   1,    0,   3,     0,   0,     0,   5,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410, 0xf000,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   412,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl14_nml_42[] = {
	CG_FRAME(    12,          0,    0,    0,   319,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   320,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   321,     -1,   1,    0,   3,     0,   0,     0, 170,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   322,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   323,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   324,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   325,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   326,     -1,   1,    0,   3,     0,   0,     0, 161,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_44[] = {
	CG_FRAME(     7,          0,    0,    0,   335, 0x3014,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0, 103,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   356, 0x3013,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_47[] = {
	CG_FRAME(     4,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   356, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   360,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   363,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl14_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   276, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   278,     -1,  14,    0,   3,     0,   0,     0,  21,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   280,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   281,     -1,  14,    0,   3,     0,   0,     0,  21,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_37 ),
};

/* nml 38: pl14_escape1, pl_dash_ism1 */
const Sint32 pl14_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl14_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl14_catch1 */
const Sint32 pl14_nml_35[] = {
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,  -10,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

/* nml 60: pl_delta_set */
const Sint32 pl14_nml_60[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   681,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl14_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl14_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     1, 148,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     1, 155,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl14_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl14_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl14_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl14_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_26_loop ),
};

const Sint32 pl14_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   704,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   705,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   706,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   707,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   708,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   709,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   710,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   711,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   712,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   735,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   738,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   737,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   736,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   721,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   722,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   723,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   724,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   725,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   726,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   727,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   728,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   729,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   730,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   731,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   719,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   720,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   720,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   717,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   718,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   718,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_00 ),
};

const Sint32 pl14_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   704,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   704,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_01_loop ),
};

const Sint32 pl14_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   706,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,  17,    0,  22,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   704,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl14_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   706,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   707,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   706,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   705,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl14_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   704,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_03_loop ),
};

const Sint32 pl14_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   708,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   709,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   708,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_04_loop ),
};

const Sint32 pl14_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   709,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   710,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   709,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   708,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl14_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   710,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   711,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   710,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   709,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl14_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   708,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl14_dm_06_loop ),
};

const Sint32 pl14_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   713,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   714,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   713,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_07_loop ),
};

const Sint32 pl14_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   714,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   715,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   714,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   713,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_08_loop ),
};

const Sint32 pl14_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   715,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   716,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   715,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   714,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl14_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   713,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_09_loop ),
};

const Sint32 pl14_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   710,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl14_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   722,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl14_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   723,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl14_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl14_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   726,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl14_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl14_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   727,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   728,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl14_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   729,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   730,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl14_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   731,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl14_dm_27 ),
};

const Sint32 pl14_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   712,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   712,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_32_loop ),
};

const Sint32 pl14_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   710,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   735,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   723,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl14_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   724,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl14_dm_33_loop ),
};

/* dm 43: pl_dm10 */
const Sint32 pl14_dm_43[] = {
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl14_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   269,     -1,   2,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   310,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   313,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl14_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,  17,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   307,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   308,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   719,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   720,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_23_loop ),
};

const Sint32 pl14_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   717,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   718,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   730,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl14_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   721,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl14_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   722,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl14_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   723,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl14_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   724,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl14_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   725,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl14_dm_42 ),
};

const Sint32 pl14_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   722,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   723,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   254,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl14_dm_26[] = {
	CG_FRAME(    14,          0,    0,    0,   732,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   734,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   733,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl14_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   265,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   262,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl14_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   739,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   741, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   742,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   743,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   744,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   745, 0x1332,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   746,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   747,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   264,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   265,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   262,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   256,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl14_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   704,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   739,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   740,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   741, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   742,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   743,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   744,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   745, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   746,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl14_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   747,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl14_dm_48_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl14_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl14_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   296,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl14_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_00 ),
};

const Sint32 pl14_own_00[] = {
	CG_FRAME(     2,          0,    0,    0,   547, 0x3018,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   549,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   551, 0x3029,  46,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   553,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   557,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   558,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_00_loop ),
};

const Sint32 pl14_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,   217,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   246, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   246,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   249,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   250,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   251,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   252,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	0x000023a0,
};

const Sint32 pl14_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   570, 0x3021,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_unused_01 ),
};

/* own 5: pl14_sp81, pl14_spa1; own 6: pl14_sp81, pl14_spa1 */
const Sint32 pl14_own_05[] = {
	CG_FRAME(     4,          0,    0,    1,   571, 0x3021,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   572,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   573, 0x3028,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x1031,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_05_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   574,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   576,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_05_loop ),
};

/* own 42: pl14_sp83 */
const Sint32 pl14_own_42[] = {
	CG_FRAME(     4,          0,    0,    1,   571, 0x3021,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   572,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   573, 0x3028,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x1031,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_42_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   574,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   576,     -1,  48,   37,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_42_loop ),
};

/* own 43: pl14_sp83 */
const Sint32 pl14_own_43[] = {
	CG_FRAME(     4,          0,    0,    1,   571, 0x3021,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   572,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   573, 0x3028,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x1031,  48,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_43_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   574,     -1,  48,   38,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,  48,   38,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   576,     -1,  48,   38,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_43_loop ),
};

/* own 7: pl14_sp82, pl14_spa2 */
const Sint32 pl14_own_07[] = {
	CG_FRAME(     3,          0,    0,    0,   577, 0x1341,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217, 0x1340,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 44: pl14_sp85 */
const Sint32 pl14_own_44[] = {
	CG_FRAME(     3,          0,    0,    0,   577, 0x1340,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
};

/* own 41: pl14_sp81, pl14_sp83, pl14_spa1 */
const Sint32 pl14_own_41[] = {
	CG_FRAME(     3,          0,    0,    1,   578,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   579,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   580,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   581,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   582,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   583,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   243,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* own 3: pl14_sp80 (3 + atck_level), pl14_spa0 (3 + atck_level) */
const Sint32 pl14_own_03[] = {
	CG_FRAME(     2,          0,    0,    1,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   244,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246, 0x133c,   3,    0,   0,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   249,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 50: pl14_sp80 (50 + atck_level), pl14_spa0 (50 + atck_level) */
const Sint32 pl14_own_50[] = {
	CG_FRAME(     2,          0,    0,    1,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   244,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235, 0x133c,   3,    0,   0,     0,   0,     0,   9,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   236,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   238,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   570,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   570,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     5,          0,    0,    0,   234, 0x3021,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   235,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   236,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   238,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   239,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   240,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   241,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	0x000028a4,
};

/* own 8: pl14_sp60 */
const Sint32 pl14_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   578, 0x3021,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   584,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 9: pl14_sp61 */
const Sint32 pl14_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_09_loop ),
};

const Sint32 pl14_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_11_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  48,   33,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_11_loop ),
};

/* own 10: pl14_sp62 */
const Sint32 pl14_own_10[] = {
	CG_FRAME(     5,          0,    0,    0,   585,     -1,   3,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   217, 0x1340,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_10_loop ),
};

/* own 33: pl14_slide0 */
const Sint32 pl14_own_33[] = {
	CG_FRAME(     8,          0,    0,    0,   578, 0x301f,  11,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   579,     -1,  11,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   582,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   583,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   584,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 45: pl14_sp90 */
const Sint32 pl14_own_45[] = {
	CG_FRAME(     4,          0,    0,    0,   578, 0x301f,  11,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   579,     -1,  11,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   580,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   582,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   583,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   584,     -1,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 34: pl14_slide1 */
const Sint32 pl14_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x302b,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_34_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  52,   35,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  52,   36,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  52,   35,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_34_loop ),
};

const Sint32 pl14_own_36[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x302b,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_36_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  52,   49,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  52,   50,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  52,   49,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_36_loop ),
};

/* own 46: pl14_sp93 (46 + atck_level) */
const Sint32 pl14_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x302b,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_46_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  52,   35,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  52,   36,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  52,   35,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_46_loop ),
};

const Sint32 pl14_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x302b,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_47_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  52,   49,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  52,   50,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  52,   49,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_47_loop ),
};

const Sint32 pl14_own_48[] = {
	CG_FRAME(     2,          0,    0,    0,   585, 0x3028,  52,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   574, 0x302b,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
};

const Sint32 pl14_own_48_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   574,     -1,  52,   51,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,  52,   52,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   576,     -1,  52,   51,   0,     0,   0,     0,   0,    208,     0,      0,   18,     0 ),
	CG_NEXT( pl14_own_48_loop ),
};

/* own 35: pl14_slide2; own 49: pl14_sp94 */
const Sint32 pl14_own_35[] = {
	CG_FRAME(     5,          0,    0,    0,   585, 0x1341,  52,    0,   3,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     5,          0,    0,    0,   217, 0x1340,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
};

const Sint32 pl14_own_35_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   2,     0,   0,     0,   0,    208,     0,      0,   19,     0 ),
	CG_NEXT( pl14_own_35_loop ),
};

/* own 2: pl14_sp10 */
const Sint32 pl14_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   314, 0x3010,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   318,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 20: pl14_sp30 (20 + atck_level) */
const Sint32 pl14_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   633,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   634,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   637, 0x3029,  46,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637, 0x301c,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  47,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   641, 0x3029,   1,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641, 0x301d,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   643,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   644,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   645,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   646,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   648, 0x3029,  49,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   648, 0x301e,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   649,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   650,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   651,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   652,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   653,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   654,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   655,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   656,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   657,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   658,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   1,    0,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   661,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_20_loop ),
};

const Sint32 pl14_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   633,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   634,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   637, 0x3029,  46,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   637, 0x1050,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637, 0x301c,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   641, 0x3029,   1,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   641, 0x1050,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   641, 0x301d,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   643,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   644,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   645,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   646,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   647,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   648, 0x3029,  49,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   648, 0x1050,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   648, 0x301e,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   649,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   650,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   651,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   652,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   653,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   654,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   655,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   656,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   657,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   658,     -1,   1,    0,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   661,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_21_loop ),
};

const Sint32 pl14_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   633,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   634,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   635,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   637, 0x3029,  46,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   637, 0x1050,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   637, 0x301c,  46,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   639,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   640,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   641, 0x3029,   1,    0,   1,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   641, 0x1050,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   641, 0x301d,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   642,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   644,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   645,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   646,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   647,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    3,   648, 0x3029,  49,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   648, 0x1050,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   648, 0x301e,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    4,   649,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   650,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   651,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   652,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   653,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   654,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   655,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   656,     -1,  49,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   657,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   658,     -1,   1,    0,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   661,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_22_loop ),
};

/* own 37: pl14_sp70 (37 + atck_level) */
const Sint32 pl14_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   598, 0x301a,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   599,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   600,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   601,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   602,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   603,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604, 0x1051,   1,   41,   1,     0,   0,     0,   0,    208,     0,      0,   21,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   1,   41,   0,     0,   0,     0,   0,    208,     0,      0,   21,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,   41,   0,     0,   0,     0,   0,    208,     0,      0,   21,     0 ),
};

const Sint32 pl14_own_37_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,   41,   0,     0,   0,     0, 160,    208,     0,      0,   21,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,   41,   0,     0,   0,     0,   0,    208,     0,      0,   21,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   609,     -1,   1,   41,   0,     0,   0,     0,   0,    208,     0,      0,   21,     0 ),
	CG_NEXT( pl14_own_37_loop ),
};

const Sint32 pl14_own_38[] = {
	CG_FRAME(     5,          0,    0,    0,   598, 0x301a,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   600,     -1,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   601,     -1,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   602,     -1,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   604, 0x1051,  51,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   605,     -1,  51,   42,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   605,     -1,   1,   42,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   606,     -1,   1,   42,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_38_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,   42,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,   42,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   609,     -1,   1,   42,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_38_loop ),
};

/* own 39: pl14_sp71 (39 + atck_level) */
const Sint32 pl14_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,   607,     -1,   1,   43,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   1,   44,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   610,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   611,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   612,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   613,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   614,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   615,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   616,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   617,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   618,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   598,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 13: pl14_nage0 */
const Sint32 pl14_own_13[] = {
	CG_FRAME(    10,          0,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   664, 0x133c,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   667,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   668,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   669, 0x1340,   1,    0,   3,     0,   0,     0, 168,    208,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   670, 0x300c,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   671,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   672,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   673,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   674,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   675,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   676,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   677,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   678,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   679,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   680,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
};

const Sint32 pl14_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_13_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl14_nml_54[] = {
	CG_FRAME(     2,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl14_nml_55[] = {
	CG_FRAME(     4,          0,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   662,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl14_nml_56[] = {
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 15: pl14_nage0 */
const Sint32 pl14_own_15[] = {
	CG_FRAME(    10,          0,    0,    0,   681,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   682,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   683, 0x300a,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   684,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   685, 0x1334,   1,    0,   3,     0,   0,     0, 168,    208,    13,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   685, 0x1004,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   685,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   686,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   687,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   688,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   689,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   690,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   691,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   692,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   693,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   694,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   695,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
};

const Sint32 pl14_own_15_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   696,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_15_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl14_nml_58[] = {
	CG_FRAME(     7,          0,    0,    1,   697, 0x102d,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   698,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   699,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   700,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   701,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   702, 0x300a,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
};

const Sint32 pl14_nml_58_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   702,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_NEXT( pl14_nml_58_loop ),
};

/* own 17: pl14_jnage1 */
const Sint32 pl14_own_17[] = {
	CG_FRAME(     1,          0,    0,    0,   703, 0x1004,   1,    0,   0,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   703, 0x1334,   3,    0,   0,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   703,     -1,   3,    0,   0,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   570, 0x133a,   3,    0,   0,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   250,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   251,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   252,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   253,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   254,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 18: pl14_sp20 (18 + atck_level) */
const Sint32 pl14_own_18[] = {
	CG_FRAME(     3,          0,    0,    0,   560, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    1,   564, 0x302a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   565,     -1,   1,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   566,     -1,   1,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567, 0x1340,   1,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_18_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_18_loop ),
};

const Sint32 pl14_own_19[] = {
	CG_FRAME(     3,          0,    0,    0,   560, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   561,     -1,   1,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   561,     -1,   1,   48,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    1,   564, 0x302a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   565,     -1,   1,   46,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    6,    0,   566,     -1,   1,   46,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567, 0x1340,   1,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   569,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_19_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   261,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_19_loop ),
};

/* own 23: pl14_sp40 (23 + atck_level) */
const Sint32 pl14_own_23[] = {
	CG_FRAME(     1,          0,    0,    1,   589, 0x133f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   589, 0x301b,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,   1,    0,   1,     0,   0,     0, 171,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   1,   23,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_23_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   595,     -1,  50,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   596,     -1,  50,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   597,     -1,  50,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_23_loop ),
};

const Sint32 pl14_own_24[] = {
	CG_FRAME(     1,          0,    0,    1,   589, 0x133f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   589, 0x301b,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,   1,    0,   1,     0,   0,     0, 171,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   1,   24,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   594, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_24_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   595,     -1,  50,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   596,     -1,  50,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   597,     -1,  50,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_24_loop ),
};

/* own 25: pl14_sp42 (25 + atck_level); own 26: pl14_jnage3 */
const Sint32 pl14_own_25[] = {
	CG_FRAME(     5,          0,    0,    0,   217, 0x1341,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_25_loop ),
};

/* own 27: pl14_sp50 (27 + atck_level) */
const Sint32 pl14_own_27[] = {
	CG_FRAME(     4,          0,    0,    1,   217, 0x300f,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   217,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589, 0x133f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   590, 0x3020,   1,    0,   1,     0,   0,     0, 171,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   1,   27,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x302b,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_27_loop[] = {
	CG_FRAME(     5,          0,    0,    2,   595,     -1,  50,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   596,     -1,  50,   31,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    2,   597,     -1,  50,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_27_loop ),
};

const Sint32 pl14_own_28[] = {
	CG_FRAME(     4,          0,    0,    1,   217, 0x300f,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,   217,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   589, 0x133f,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   590, 0x3020,   1,    0,   1,     0,   0,     0, 171,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   591,     -1,   1,   27,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   592,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   593,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   594, 0x302b,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    2,   595,     -1,  50,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   596,     -1,  50,   54,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    2,   597,     -1,  50,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_28_loop ),
};

/* own 30: pl14_sp54 (30 + atck_level) */
const Sint32 pl14_own_30[] = {
	CG_FRAME(     2,          0,    0,    2,   595,     -1,   1,   32,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217, 0x1340,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   619, 0x301f,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   619,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   620,     -1,   9,    0,   1,     0,   0,     0,   1,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   621,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   622,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   623,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   624,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   625,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   626,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   627,     -1,   9,    0,   1,     0,   0,     0,   1,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   628,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629, 0x133c,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   629, 0x302b,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   632,     -1,  50,   31,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_29_loop[] = {
	CG_FRAME(     2,          0,    0,    2,   630,     -1,  50,   55,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   631,     -1,  50,   56,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   632,     -1,  50,   55,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_29_loop ),
};

const Sint32 pl14_own_32[] = {
	CG_FRAME(     2,          0,    0,    2,   630,     -1,   1,   32,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217, 0x1340,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   257,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl14_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   256,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_32_loop ),
};

const Sint32 pl14_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   431, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  30,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  30,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   459, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  31,    2,   4,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  31,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   462,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   436,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   437, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  32,    5,   4,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_03[] = {
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  33,    6,   0,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  33,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468,     -1,  33,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   469,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   444,     -1,   1,    0,   0,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   446,     -1,  34,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,  34,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   471,     -1,   1,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   472, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   473,     -1,  35,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   474,     -1,  35,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   9,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   451, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452,     -1,  36,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  36,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   454,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   456, 0x1337,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   457,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_07[] = {
	CG_FRAME(     3,          0,   10,    0,   477,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   478,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    9,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    9,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481, 0x1224,  37,    8,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   482,     -1,  37,    8,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   486,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487, 0x1120,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   488,     -1,  38,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   489,     -1,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   490,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   486,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   491,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   492, 0x1221,   2,    0,   0,     0,   0,     0,  13,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,  39,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,  39,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   495,     -1,  39,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   496,     -1,  39,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   497,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   499,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   500, 0x1123,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   501,     -1,  40,   10,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   502,     -1,  40,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   500,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   263,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl14_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   503,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504, 0x1224,   2,    0,   0,     0,   0,     0,   5,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   505,     -1,  41,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   506,     -1,  41,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   507,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   257,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl14_jatck_set */
const Sint32 pl14_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   519, 0x1120,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   519,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 16: pl14_jatck_set */
const Sint32 pl14_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   519, 0x1120,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   509,     -1,  42,   17,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  42,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   511,     -1,  42,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  42,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   519,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 13: pl14_jatck_set */
const Sint32 pl14_atck_13[] = {
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513, 0x1221,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  43,   15,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  43,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   516,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   522,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 17: pl14_jatck_set */
const Sint32 pl14_atck_17[] = {
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513, 0x1221,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  43,   19,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  43,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   516,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   522,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 14: pl14_jatck_set */
const Sint32 pl14_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   518,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x1123,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  44,   14,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   518,     -1,  44,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 18: pl14_jatck_set */
const Sint32 pl14_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   518,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519, 0x1123,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520,     -1,  44,   18,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  44,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  44,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,  44,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   518,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 15: pl14_jatck_set */
const Sint32 pl14_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   518,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524, 0x1224,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  45,   16,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,  45,   16,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   527,     -1,  45,   16,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   522,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

/* atck 19: pl14_jatck_set */
const Sint32 pl14_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   518,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524, 0x1224,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  45,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   526,     -1,  45,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   527,     -1,  45,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   522,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl14_nml_51 ),
};

const Sint32 pl14_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,     0,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     1,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     2,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     3,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     4,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     5,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     6,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_53 ),
};

const Sint32 pl14_own_54[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    11,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    15,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl14_own_54 ),
};

const Sint32 *const pl14_shot_tbl[] = {
	pl14_shot_00, pl14_shot_00, pl14_shot_02, pl14_shot_03, pl14_shot_04, pl14_shot_04,
	pl14_shot_06, pl14_shot_07, pl14_shot_08, pl14_shot_03, pl14_shot_10, pl14_shot_10,
	pl14_shot_12, pl14_shot_13, pl14_shot_14, pl14_shot_15, 0,
};

const Sint32 pl14_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_00_loop ),
};

const Sint32 pl14_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_02_loop ),
};

const Sint32 pl14_shot_03[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     9,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    10,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    11,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    15,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    23,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    32,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    33,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    34,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    35,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    36,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    37,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    38,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    39,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   15,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_06_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_06_loop ),
};

const Sint32 pl14_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,   16,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_07_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    7,   0,     0,   0,     0,   0,      0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_07_loop ),
};

const Sint32 pl14_shot_08[] = {
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   1,   17,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_08_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,    8,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     5,     -1,   1,    9,   0,     0,   0,     0,   0,      0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_08_loop ),
};

const Sint32 pl14_shot_13[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   19,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl14_shot_13_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     6,     -1,   1,   11,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl14_shot_13_loop ),
};

const Sint32 pl14_shot_14[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   20,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
};

const Sint32 pl14_shot_14_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    8,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     6,     -1,   1,   12,   0,     0,   0,     0,   0,      0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_14_loop ),
};

const Sint32 pl14_shot_15[] = {
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   21,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   22,   0,     0,   0,     0,   0,      0,     0,      0,    8,     0 ),
};

const Sint32 pl14_shot_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,   12,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,   14,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,    0,     0,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,    0,     3,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,     4,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,     5,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,     6,     -1,   1,   13,   0,     0,   0,     0,   0,      0,     0,      0,    8,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     7,     -1,   1,   14,   0,     0,   0,     0,   0,      0,     0,      0,    6,     0 ),
	CG_NEXT( pl14_shot_15_loop ),
};

const Sint32 pl14_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    43,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    44,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    45,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    46,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    51,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    52,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    53,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    54,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    55,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    58,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    59,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    60,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    61,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    62,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    63,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    64,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    65,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    66,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    67,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    68,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    69,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,          0,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    70,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
};

const Sint32 pl14_shot_12[] = {
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    72,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    84,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    90,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    94,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    5,     0 ),
};

const Sint32 *const pl14_ef_tbl[] = {
	pl14_ef_00, pl14_ef_01, pl14_ef_02, pl14_ef_03, pl14_ef_04, pl14_ef_05,
	pl14_ef_06, pl14_ef_07, pl14_ef_00, pl14_ef_09, pl14_ef_10, pl14_ef_11,
	pl14_ef_12, pl14_ef_13, pl14_ef_14, pl14_ef_15, pl14_ef_16, pl14_ef_17,
	pl14_ef_18, pl14_ef_19, pl14_ef_20, pl14_ef_21, pl14_ef_22, pl14_ef_23,
	pl14_ef_23, pl14_ef_25, pl14_ef_25, pl14_ef_27, 0,
};

const Sint32 pl14_ef_23[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    23,     -1 ),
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
	CG_EF_FRAME(     4,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl14_ef_25[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl14_ef_27[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    76,     -1 ),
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
	CG_EF_FRAME(     4,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl14_ef_01[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    95,     -1 ),
};

const Sint32 pl14_ef_02[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl14_ef_03[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    97,     -1 ),
};

const Sint32 pl14_ef_04[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl14_ef_05[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    99,     -1 ),
};

const Sint32 pl14_ef_06[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   100,     -1 ),
};

const Sint32 pl14_ef_07[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   101,     -1 ),
};

const Sint32 pl14_ef_00[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   102,     -1 ),
};

const Sint32 pl14_ef_09[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   103,     -1 ),
};

const Sint32 pl14_ef_10[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   104,     -1 ),
};

const Sint32 pl14_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   105,     -1 ),
};

const Sint32 pl14_ef_12[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   106,     -1 ),
};

const Sint32 pl14_ef_13[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   107,     -1 ),
};

const Sint32 pl14_ef_14[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl14_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   109,     -1 ),
};

const Sint32 pl14_ef_16[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   110,     -1 ),
};

const Sint32 pl14_ef_17[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   126,     -1 ),
};

const Sint32 pl14_ef_18[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   133,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,   142,     -1 ),
	CG_NEXT( pl14_ef_18 ),
};

const Sint32 pl14_ef_19[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   148,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   156,     -1 ),
};

const Sint32 pl14_ef_20[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   162,     -1 ),
};

const Sint32 pl14_ef_20_loop[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   171,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   172,     -1 ),
	CG_NEXT( pl14_ef_20_loop ),
};

const Sint32 pl14_ef_22[] = {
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
	CG_EF_FRAME(     2,          0,    0,    0,   179,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   180,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   181,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   182,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   183,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   184,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   185,     -1 ),
};

const Sint32 pl14_ef_21[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   186,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   187,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   188,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   189,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   190,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   196,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   197,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   198,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   199,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   200,     -1 ),
};
