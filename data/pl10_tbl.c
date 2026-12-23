/* Kyo Kusanagi (fighter 16): the animations, PL10_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl10_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl10_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl10.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl10_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl10_shot_NN, pl10_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl10_hit.c)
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

extern const Sint32 pl10_nml_00[], pl10_nml_01[], pl10_nml_02[], pl10_nml_03[], pl10_nml_04[], pl10_nml_05[],
	pl10_nml_06[], pl10_nml_06_loop[], pl10_nml_07[], pl10_nml_08[], pl10_nml_09[], pl10_nml_09_loop[],
	pl10_nml_10[], pl10_nml_11[], pl10_nml_12[], pl10_nml_12_loop[], pl10_nml_13[], pl10_nml_14[],
	pl10_nml_15[], pl10_nml_15_loop[], pl10_nml_16[], pl10_nml_16_loop[], pl10_nml_17[], pl10_nml_17_loop[],
	pl10_nml_18[], pl10_nml_51[], pl10_nml_19[], pl10_nml_19_loop[], pl10_nml_20[], pl10_nml_20_loop[],
	pl10_nml_32[], pl10_nml_32_loop[], pl10_nml_37[], pl10_nml_34[], pl10_nml_38[], pl10_nml_33[],
	pl10_nml_33_loop[], pl10_nml_35[], pl10_nml_39[], pl10_nml_39_loop[], pl10_nml_40[], pl10_nml_21[],
	pl10_nml_22[], pl10_nml_23[], pl10_nml_23_loop[], pl10_nml_24[], pl10_nml_25[], pl10_nml_26[],
	pl10_nml_26_loop[], pl10_nml_30[], pl10_nml_30_loop[], pl10_nml_31[], pl10_nml_31_loop[], pl10_nml_36[],
	pl10_nml_64[], pl10_nml_65[], pl10_nml_66[], pl10_nml_67[], pl10_nml_42[], pl10_nml_44[], pl10_nml_45[],
	pl10_dm_00[], pl10_dm_01[], pl10_dm_01_loop[], pl10_dm_02[], pl10_dm_02_loop[], pl10_dm_03[],
	pl10_dm_03_loop[], pl10_dm_04[], pl10_dm_04_loop[], pl10_dm_05[], pl10_dm_05_loop[], pl10_dm_06[],
	pl10_dm_06_loop[], pl10_dm_07[], pl10_dm_07_loop[], pl10_dm_08[], pl10_dm_08_loop[], pl10_dm_09[],
	pl10_dm_09_loop[], pl10_dm_34[], pl10_dm_19[], pl10_dm_19_loop[], pl10_dm_20[], pl10_dm_21[], pl10_dm_22[],
	pl10_dm_27[], pl10_dm_32[], pl10_dm_33[], pl10_dm_33_loop[], pl10_nml_52[], pl10_dm_44[], pl10_dm_23[],
	pl10_dm_23_loop[], pl10_dm_46[], pl10_dm_36[], pl10_dm_37[], pl10_dm_39[], pl10_dm_41[], pl10_dm_42[],
	pl10_dm_24[], pl10_dm_24_loop[], pl10_dm_26[], pl10_dm_25[], pl10_dm_25_loop[], pl10_dm_47[],
	pl10_dm_47_loop[], pl10_dm_48[], pl10_dm_48_loop[], pl10_atck_00[], pl10_atck_01[], pl10_atck_02[],
	pl10_atck_03[], pl10_atck_04[], pl10_atck_05[], pl10_atck_06[], pl10_atck_07[], pl10_atck_08[],
	pl10_atck_09[], pl10_atck_10[], pl10_atck_11[], pl10_atck_20[], pl10_atck_21[], pl10_atck_22[],
	pl10_atck_12[], pl10_atck_16[], pl10_atck_13[], pl10_atck_13_loop[], pl10_atck_13_loop_loop[],
	pl10_atck_17[], pl10_atck_14[], pl10_atck_14_loop[], pl10_atck_15[], pl10_atck_15_loop[], pl10_atck_18[],
	pl10_atck_19[], pl10_own_00[], pl10_own_00_loop[], pl10_own_51[], pl10_own_31[], pl10_own_31_loop[],
	pl10_own_50[], pl10_own_50_loop[], pl10_own_32[], pl10_own_34[], pl10_own_35[], pl10_own_37[],
	pl10_own_38[], pl10_own_38_loop[], pl10_own_39[], pl10_own_40[], pl10_own_41[], pl10_own_42[],
	pl10_own_43[], pl10_own_44[], pl10_own_45[], pl10_own_46[], pl10_own_47[], pl10_own_47_loop[],
	pl10_own_49[], pl10_own_49_loop[], pl10_nml_54[], pl10_nml_55[], pl10_nml_56[], pl10_own_29[],
	pl10_own_29_loop[], pl10_own_30[], pl10_own_30_loop[], pl10_own_01[], pl10_own_01_loop[], pl10_own_02[],
	pl10_own_02_loop[], pl10_own_03[], pl10_own_03_loop[], pl10_own_05[], pl10_own_05_loop[], pl10_own_06[],
	pl10_own_06_loop[], pl10_own_07[], pl10_own_08[], pl10_own_09[], pl10_own_09_loop[], pl10_own_10[],
	pl10_own_10_loop[], pl10_own_11[], pl10_own_12[], pl10_own_13[], pl10_own_13_loop[], pl10_own_15[],
	pl10_own_16[], pl10_own_17[], pl10_own_17_loop[], pl10_own_52[], pl10_own_53[], pl10_own_53_loop[],
	pl10_own_19[], pl10_own_19_loop[], pl10_own_21[], pl10_own_23[], pl10_own_25[], pl10_own_27[],
	pl10_own_54[], pl10_own_63[], pl10_own_64[], pl10_own_55[], pl10_own_56[], pl10_own_57[], pl10_own_58[],
	pl10_own_59[], pl10_own_60[], pl10_own_61[], pl10_own_62[], pl10_own_65[], pl10_nml_27[], pl10_shot_01[],
	pl10_shot_02[], pl10_shot_03[], pl10_shot_00[], pl10_ef_00[], pl10_ef_01[], pl10_ef_02[], pl10_ef_03[],
	pl10_ef_10[], pl10_ef_04[], pl10_ef_11[], pl10_ef_05[], pl10_ef_06[], pl10_ef_07[], pl10_ef_08[],
	pl10_ef_09[], pl10_ef_16[], pl10_ef_15[], pl10_ef_17[], pl10_ef_18[], pl10_ef_19[], pl10_ef_20[],
	pl10_ef_13[], pl10_ef_14[], pl10_ef_21[], pl10_ef_22[], pl10_ef_12[], pl10_ef_23[];
extern const Sint32 *const pl10_unk_04[], *const pl10_nml_tbl[], *const pl10_own_tbl[], *const pl10_atck_tbl[],
	*const pl10_dm_tbl[], *const pl10_shot_tbl[], *const pl10_ef_tbl[];
extern const Sint32 *const *const pl10_grp_tbl[];
extern const void *const pl10_char_head[];

const void *const pl10_char_head[] = {
	pl10_grp_tbl, pl10_unk_04, pl10_shot_tbl, pl10_ef_tbl,
};

const Sint32 *const pl10_unk_04[] = {
	pl10_own_29, pl10_own_30, pl10_own_27, pl10_own_27, 0,
};

const Sint32 *const *const pl10_grp_tbl[] = {
	pl10_nml_tbl, pl10_dm_tbl, pl10_own_tbl, pl10_atck_tbl, pl10_nml_tbl, pl10_dm_tbl,
	pl10_own_tbl, pl10_atck_tbl, pl10_nml_tbl, pl10_dm_tbl, pl10_own_tbl, pl10_atck_tbl,
};

const Sint32 *const pl10_nml_tbl[] = {
	pl10_nml_00, pl10_nml_01, pl10_nml_02, pl10_nml_03, pl10_nml_04, pl10_nml_05,
	pl10_nml_06, pl10_nml_07, pl10_nml_08, pl10_nml_09, pl10_nml_10, pl10_nml_11,
	pl10_nml_12, pl10_nml_13, pl10_nml_14, pl10_nml_15, pl10_nml_16, pl10_nml_17,
	pl10_nml_18, pl10_nml_19, pl10_nml_20, pl10_nml_21, pl10_nml_22, pl10_nml_23,
	pl10_nml_24, pl10_nml_25, pl10_nml_26, pl10_nml_27, pl10_nml_27, pl10_nml_27,
	pl10_nml_30, pl10_nml_31, pl10_nml_32, pl10_nml_33, pl10_nml_34, pl10_nml_35,
	pl10_nml_36, pl10_nml_37, pl10_nml_38, pl10_nml_39, pl10_nml_40, pl10_nml_02,
	pl10_nml_42, pl10_nml_42, pl10_nml_44, pl10_nml_45, pl10_nml_44, pl10_nml_45,
	pl10_nml_44, pl10_nml_45, pl10_nml_27, pl10_nml_51, pl10_nml_52, pl10_nml_52,
	pl10_nml_54, pl10_nml_55, pl10_nml_56, pl10_nml_56, pl10_nml_00, pl10_nml_00,
	pl10_nml_00, pl10_nml_00, pl10_nml_00, pl10_nml_00, pl10_nml_64, pl10_nml_65,
	pl10_nml_66, pl10_nml_67, 0,
};

const Sint32 *const pl10_own_tbl[] = {
	pl10_own_00, pl10_own_01, pl10_own_02, pl10_own_03, pl10_own_03, pl10_own_05,
	pl10_own_06, pl10_own_07, pl10_own_08, pl10_own_09, pl10_own_10, pl10_own_11,
	pl10_own_12, pl10_own_13, pl10_own_13, pl10_own_15, pl10_own_16, pl10_own_17,
	pl10_own_17, pl10_own_19, pl10_own_19, pl10_own_21, pl10_own_21, pl10_own_23,
	pl10_own_23, pl10_own_25, pl10_own_25, pl10_own_27, pl10_own_27, pl10_own_29,
	pl10_own_30, pl10_own_31, pl10_own_32, pl10_own_32, pl10_own_34, pl10_own_35,
	pl10_own_35, pl10_own_37, pl10_own_38, pl10_own_39, pl10_own_40, pl10_own_41,
	pl10_own_42, pl10_own_43, pl10_own_44, pl10_own_45, pl10_own_46, pl10_own_47,
	pl10_own_03, pl10_own_49, pl10_own_50, pl10_own_51, pl10_own_52, pl10_own_53,
	pl10_own_54, pl10_own_55, pl10_own_56, pl10_own_57, pl10_own_58, pl10_own_59,
	pl10_own_60, pl10_own_61, pl10_own_62, pl10_own_63, pl10_own_64, pl10_own_65,
	0,
};

const Sint32 *const pl10_atck_tbl[] = {
	pl10_atck_00, pl10_atck_01, pl10_atck_02, pl10_atck_03, pl10_atck_04, pl10_atck_05,
	pl10_atck_06, pl10_atck_07, pl10_atck_08, pl10_atck_09, pl10_atck_10, pl10_atck_11,
	pl10_atck_12, pl10_atck_13, pl10_atck_14, pl10_atck_15, pl10_atck_16, pl10_atck_17,
	pl10_atck_18, pl10_atck_19, pl10_atck_20, pl10_atck_21, pl10_atck_22, pl10_nml_00,
	pl10_nml_00, pl10_nml_00, pl10_nml_00, pl10_nml_00, pl10_nml_00, pl10_nml_00,
	pl10_nml_00, pl10_nml_00, 0,
};

const Sint32 *const pl10_dm_tbl[] = {
	pl10_dm_00, pl10_dm_01, pl10_dm_02, pl10_dm_03, pl10_dm_04, pl10_dm_05,
	pl10_dm_06, pl10_dm_07, pl10_dm_08, pl10_dm_09, pl10_nml_21, pl10_nml_22,
	pl10_nml_23, pl10_nml_24, pl10_nml_25, pl10_nml_26, pl10_nml_27, pl10_nml_27,
	pl10_nml_27, pl10_dm_19, pl10_dm_20, pl10_dm_21, pl10_dm_22, pl10_dm_23,
	pl10_dm_24, pl10_dm_25, pl10_dm_26, pl10_dm_27, pl10_dm_19, pl10_dm_21,
	pl10_nml_30, pl10_nml_31, pl10_dm_32, pl10_dm_33, pl10_dm_34, pl10_nml_00,
	pl10_dm_36, pl10_dm_37, pl10_dm_37, pl10_dm_39, pl10_dm_39, pl10_dm_41,
	pl10_dm_42, pl10_nml_52, pl10_dm_44, pl10_nml_00, pl10_dm_46, pl10_dm_47,
	pl10_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl10_win0, pl10_appear1, vs00_appear3, vs11_appear4, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 58: pl_nage_on; nml 59: pl_nage_on; nml 60: pl_delta_set */
const Sint32 pl10_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   329,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   333,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   334,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   335,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl10_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl10_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,  13,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   341,     -1,   1,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl10_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,   352,     -1,   1,    0,   3,     0,   0,     0, 103,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   351,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   350,     -1,   1,    0,   3,     0,   0,     0,  64,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl10_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   367,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl10_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   366,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   367,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl10_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   370,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   371,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   328,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl10_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   372,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   373,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   374,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl10_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl10_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl10_nml_18[] = {
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl10_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   354,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl10_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,   354,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   365,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl10_nml_20[] = {
	CG_FRAME(     6,          0,    0,    0,   365,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   363,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   362,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   361,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   360,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   355,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   354,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl10_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_32_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_32_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl10_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   392,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   393, 0x1336,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   394,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   395,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396, 0x1337,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   397,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_37 ),
};

/* nml 34: pl10_catch1 */
const Sint32 pl10_nml_34[] = {
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl10_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl10_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   353,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_33_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_33_loop ),
};

/* nml 35: pl10_catch1 */
const Sint32 pl10_nml_35[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl10_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   408,     -1,  28,    0,   3,     0,   0,     0, 150,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  28,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   409,     -1,  28,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl10_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl10_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl10_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl10_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl10_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   383,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl10_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   384,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl10_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   384,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   383,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   383,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl10_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,   418,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   417,     -1,   1,    0,   3,     0,   0,     0, 152,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   38,    1,   416,     -1,  12,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   18,    1,   415,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   20,    1,   414,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   24,    1,   413,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   11,    1,   412,     -1,  12,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   25,    1,   411,     -1,  12,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl10_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   410,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   411,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   25,    1,   412,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   11,    1,   413,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    1,   414,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   20,    1,   415,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   18,    1,   416,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   38,    1,   417,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_31_loop ),
};

/* nml 36: pl10_appear0 */
const Sint32 pl10_nml_36[] = {
	CG_FRAME(     2,          0,    0,    1,   805,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   805, 0x302d,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   807, 0x302e,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   808, 0xf001,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   809,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   810,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: vs11_appear0 */
const Sint32 pl10_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,   1,    0,   3,     0,  12,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   455, 0x302d,   1,    0,   3,     0,  12,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   456,     -1,   1,    0,   3,     0,  21,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   457,     -1,   1,    0,   3,     0,  21,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   458,     -1,   1,    0,   3,     0,  21,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    4,   459,     -1,   1,    0,   3,     0,  21,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    5,   460,     -1,   1,    0,   3,     0,  21,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    6,   461,     -1,   1,    0,   3,     0,  21,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   462,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    7,   477,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   478,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   479,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   480,     -1,   1,    0,   3,     0,  12,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   481,     -1,   1,    0,   3,     0,  12,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   482,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   483,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   484,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   485,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   486,     -1,   1,    0,   3,     0,  12,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   487,     -1,   1,    0,   3,     0,  12,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   488,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    7,   489,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    7,   490,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 65: vs11_appear3 */
const Sint32 pl10_nml_65[] = {
	CG_FRAME(     2,          0,    0,    8,   463, 0x302e,   1,    0,   3,     0,  22,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   464, 0xf001,   1,    0,   3,     0,  22,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   10,   465,     -1,   1,    0,   3,     0,  22,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   10,   466,     -1,   1,    0,   3,     0,  22,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   10,   467,     -1,   1,    0,   3,     0,  22,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   468,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 66: vs00_appear0 */
const Sint32 pl10_nml_66[] = {
	CG_FRAME(     1,          0,    0,    0,   455,     -1,   1,    0,   3,     0,  12,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   455,     -1,   1,    0,   3,     0,  12,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   11,   491, 0x1050,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   492,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    1,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,   14,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    1,   497,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   501,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   503,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   504,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   505,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   506,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,          0,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,   14,     0 ),
	CG_FRAME(    12,  FRAME_END,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,   14,     0 ),
};

/* nml 67: vs00_appear2 */
const Sint32 pl10_nml_67[] = {
	CG_FRAME(     6,          0,    0,    0,   509,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   471,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   474,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   476,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl10_nml_42[] = {
	CG_FRAME(     2,          0,    0,    0,   828,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   865, 0x1341,   6,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   866,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   872,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,   867,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_44[] = {
	CG_FRAME(     1,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   435, 0xf006,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   442, 0xf007,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_nml_45[] = {
	CG_FRAME(     8,          0,    0,   12,   448, 0xf004,   1,    0,   3,     0,  12,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,   13,   449,     -1,   1,    0,   3,     0,  12,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   450,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,   15,   451,     -1,   1,    0,   3,     0,  12,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   452, 0xf005,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   827,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   828,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   829,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   830,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   831,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   832,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   833,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   834,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   835,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   861,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   862,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   863,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   860,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   846,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   847,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   848,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   849,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   850,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   851,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   852,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   853,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   854,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   855,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   856,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   843,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   844,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   845,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   840,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   841,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   842,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_00 ),
};

const Sint32 pl10_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   827,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   828,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl10_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   827,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_01_loop ),
};

const Sint32 pl10_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   828,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   829,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   828,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl10_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   827,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl10_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   829,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   830,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   829,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   828,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl10_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   827,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_03_loop ),
};

const Sint32 pl10_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   831,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   832,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl10_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   831,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl10_dm_04_loop ),
};

const Sint32 pl10_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   832,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   833,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   832,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl10_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   831,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl10_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl10_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   833,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   834,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   833,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   832,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl10_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   831,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl10_dm_06_loop ),
};

const Sint32 pl10_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   836,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   837,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl10_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   836,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl10_dm_07_loop ),
};

const Sint32 pl10_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   837,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   838,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   837,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl10_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   836,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl10_dm_08_loop ),
};

const Sint32 pl10_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   838,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   839,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   838,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   837,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl10_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   836,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl10_dm_09_loop ),
};

const Sint32 pl10_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   833,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl10_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   847,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl10_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   848,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl10_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl10_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   851,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl10_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl10_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   852,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   853,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl10_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   854,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   855,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl10_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   856,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl10_dm_27 ),
};

const Sint32 pl10_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   835,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   833,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   861,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   862,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   863,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   861,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   862,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   863,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   860,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   848,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl10_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   849,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl10_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl10_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   382,     -1,   1,    0,  22,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   423,     -1,   1,    0,  22,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   419,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl10_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   428,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   424,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   425,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   427,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   843,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   844,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   849,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_23_loop ),
};

const Sint32 pl10_dm_46[] = {
	CG_FRAME(     5,          0,    0,    0,   840,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   841,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   842,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   854,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   855,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl10_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   846,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl10_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   847,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl10_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   848,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl10_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   849,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl10_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   850,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl10_dm_42 ),
};

const Sint32 pl10_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   847,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   363,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   7,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   354,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl10_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   859,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   858,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   857,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   858,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl10_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   380,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl10_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   828,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   865, 0x1341,   6,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   866,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   872,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   867,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   868,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   869,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   870, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   871,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   854,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   855,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   856,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,   6,    0,   3,     0,   0,     0, 151,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   380,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl10_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   828,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   864,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   865, 0x1341,   6,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   866,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   872,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   867,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   868,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   869,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   870, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   871,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   854,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   855,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl10_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   856,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl10_dm_48_loop ),
};

const Sint32 pl10_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   510, 0x1120,  89,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   511,     -1,  89,    1,   4,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   512,     -1,  89,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   513,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   514,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   541, 0x1120,  89,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   542,     -1,  89,    2,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   543,     -1,  89,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   544,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   545,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   515,     -1,  89,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   516,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   517, 0x1221,  29,    0,   0,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   518,     -1,  30,    5,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   519,     -1,  30,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,  30,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   521,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,  89,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   546,     -1,  89,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   547,     -1,  89,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,  31,    0,   0,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549, 0x1221,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,  32,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,  32,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   552,     -1,  32,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   553,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   554,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  33,    0,   0,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524, 0x1123,  33,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   525,     -1,  33,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  33,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   527,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  33,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557, 0x1123,  34,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,  34,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   559,     -1,  34,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   560,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,  89,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   529,     -1,  35,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   530,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532, 0x1224,  36,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   533,     -1,  36,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   535,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   537,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   562,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    4,    0,   563,     -1,   1,    0,   0,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   574,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    8,    0,   564,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   565,     -1,  37,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   566, 0x1224,  38,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,  38,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   569,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   570,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl10_sit_p00 */
const Sint32 pl10_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   575, 0x1120,  90,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   576,     -1,  90,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   577,     -1,  90,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   578,     -1,  90,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   579,     -1,  90,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   579,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl10_sit_p00 */
const Sint32 pl10_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   580,     -1,  39,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   581, 0x1221,  40,    0,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   582,     -1,  41,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   583,     -1,  41,   21,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   584,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   585,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   586,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   588,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   580,     -1,  39,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   589,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl10_sit_k00 */
const Sint32 pl10_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   590, 0x1123,  42,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   591,     -1,  42,   10,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   592,     -1,  42,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   593,     -1,  42,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   594,     -1,  42,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   594,     -1,  42,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl10_sit_k00 */
const Sint32 pl10_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  42,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596,     -1,  42,    0,   0,     0,   0,     0, 149,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   597,     -1,  42,    0,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   598, 0x1224,  43,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   599,     -1,  43,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   600,     -1,  43,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   601,     -1,  42,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,  42,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   603,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   604,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   605,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   529,     -1,  35,    0,   0,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   530,     -1,  35,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   531,     -1,  35,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,  49,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   644,     -1,  49,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   645, 0x1024,  50,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   645, 0x3009,  50,    0,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   646,     -1,  51,   22,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   647,     -1,  52,    0,   3,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   648,     -1,  53,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   649,     -1,  53,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   650,     -1,   1,    0,   3,     0,   0,     0, 147,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 21: pl10_sit_k00 */
const Sint32 pl10_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   651, 0x1224,  54,    0,   0,     0,   0,     0, 211,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   652,     -1,  55,   23,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   36,    0,   653,     -1,  55,   23,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   28,    0,   654,     -1,  56,    0,   0,     0,   0,     0, 147,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   655,     -1,   2,    0,   0,     0,   0,     0, 153,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   656, 0x1224,  57,    0,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   657,     -1,  58,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   658,     -1,  58,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,  58,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   660,     -1,  59,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   661,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   594,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 22: pl10_jatck_set */
const Sint32 pl10_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   662,     -1,  60,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   663,     -1,  60,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   664, 0x1221,  60,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   665,     -1,  61,   25,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   666,     -1,  61,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   36,   667,     -1,  61,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   28,   356,     -1,  61,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   355,     -1,  61,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl10_jatck_set */
const Sint32 pl10_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   606, 0x1120,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,  44,   13,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  44,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  44,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  44,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  44,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   608,     -1,  44,   13,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl10_atck_13_loop ),
};

/* atck 16: pl10_jatck_set */
const Sint32 pl10_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   606, 0x1120,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   607,     -1,  44,   13,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  44,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  44,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   608,     -1,  44,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   609,     -1,  44,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   608,     -1,  44,   17,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl10_atck_13_loop ),
};

/* atck 13: pl10_jatck_set */
const Sint32 pl10_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   610,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612, 0x1221,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  44,   15,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   614,     -1,  44,   15,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   615,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_13_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   616,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_13_loop_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   356,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   354,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 17: pl10_jatck_set */
const Sint32 pl10_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   610,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   611,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   612, 0x1221,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,  44,   19,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   614,     -1,  44,   19,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   615,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   616,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   354,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 14: pl10_jatck_set */
const Sint32 pl10_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   617, 0x1123,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   618,     -1,  45,   14,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   619,     -1,  45,   14,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   620,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_14_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   621,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   622,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl10_atck_14_loop ),
};

/* atck 15: pl10_jatck_set */
const Sint32 pl10_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   623,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   624,     -1,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   625, 0x1224,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   626,     -1,  46,   16,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   627,     -1,  46,   16,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   628,     -1,  46,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   629,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl10_atck_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   630,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   631,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl10_atck_15_loop ),
};

/* atck 18: pl10_jatck_set */
const Sint32 pl10_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   632, 0x1123,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   633,     -1,   3,   18,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   634,     -1,   3,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   635,     -1,   3,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   634,     -1,   3,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   635,     -1,   3,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   634,     -1,   3,   18,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl10_atck_13_loop_loop ),
};

/* atck 19: pl10_jatck_set */
const Sint32 pl10_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   636,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   637,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   638, 0x1224,  47,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   639,     -1,  48,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   640,     -1,  48,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   642,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   354,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 0: pl10_sp00 */
const Sint32 pl10_own_00[] = {
	CG_FRAME(     4,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_00_loop ),
};

/* own 51: pl10_sp02 */
const Sint32 pl10_own_51[] = {
	CG_FRAME(     4,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 31: pl10_sp50 */
const Sint32 pl10_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   803, 0x3022,   9,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   804, 0x302d,   9,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_31_loop[] = {
	CG_FRAME(     4,          0,    1,    2,   805,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    3,   806,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_31_loop ),
};

/* own 50: pl10_sp50 */
const Sint32 pl10_own_50[] = {
	CG_FRAME(     4,          0,    0,    0,   915, 0x3022,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   916, 0x302b,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_50_loop[] = {
	CG_FRAME(     4,          0,    1,    2,   917,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    3,   918,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_50_loop ),
};

/* own 32: pl10_sp52 (32 + atck_level) */
const Sint32 pl10_own_32[] = {
	CG_FRAME(     4,          0,    1,    2,   805,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    3,   806,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_32 ),
};

const Sint32 pl10_own_34[] = {
	CG_FRAME(     4,          0,    1,    2,   917,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    2,   917,     -1,   1,   72,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    3,   918,     -1,   1,   73,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_34 ),
};

/* own 35: pl10_sp53 (35 + atck_level) */
const Sint32 pl10_own_35[] = {
	CG_FRAME(     2,          0,    1,    0,   807, 0x3023,  86,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   808, 0x302e,  86,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   809,     -1,  86,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   810,     -1,  86,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   897,     -1,  87,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   898,     -1,  88,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   899,     -1,  88,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   900,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   901,     -1,  88,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   902,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   903,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   544,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   545,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_37[] = {
	CG_FRAME(     2,          0,    1,    0,   919, 0x3023,  86,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   920, 0x302e,  86,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   921,     -1,  86,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   922,     -1,  86,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   895,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   896,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   897,     -1,  87,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   898,     -1,  88,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   899,     -1,  88,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   900,     -1,  88,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   901,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   902,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   903,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   544,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   545,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 38: pl10_sp60 */
const Sint32 pl10_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   803, 0x3024,   9,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   804,     -1,   9,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_38_loop[] = {
	CG_FRAME(     4,          0,    1,    2,   805,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    3,   806,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_38_loop ),
};

/* own 39: pl10_sp62 (39 + atck_level) */
const Sint32 pl10_own_39[] = {
	CG_FRAME(     2,          0,    1,    0,   807, 0x3025,  86,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   808,     -1,  86,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   809,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   810,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   723,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    1,   724, 0x3029,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  88,   46,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726, 0x1021,  88,   46,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,  88,   46,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   728,     -1,  88,   46,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   729,     -1,  88,   46,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  88,   46,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,   46,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   371,     -1,   1,   46,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_40[] = {
	CG_FRAME(     2,          0,    1,    0,   807, 0x3025,  86,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   808,     -1,  86,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   809,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   810,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   723,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    1,   724, 0x3029,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  88,   47,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726, 0x1021,  88,   47,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,  88,   47,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   728,     -1,  88,   47,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   729,     -1,  88,   47,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  88,   47,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,   47,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   371,     -1,   1,   47,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_41[] = {
	CG_FRAME(     2,          0,    1,    0,   807, 0x3025,  86,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   808,     -1,  86,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   809,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   810,     -1,  86,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   721,     -1,  87,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   722,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   723,     -1,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    1,   724, 0x3029,  88,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   725,     -1,  88,   48,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     2,          0,    0,    0,   726, 0x1021,  88,   48,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   727,     -1,  88,   48,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   728,     -1,  88,   48,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   729,     -1,  88,   48,   4,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   544,     -1,  88,   48,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,   48,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   371,     -1,   1,   48,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 42: pl10_sp65 (42 + atck_level) */
const Sint32 pl10_own_42[] = {
	CG_FRAME(     1,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    1,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   49,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   50,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   51,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   11,    0,   908, 0x1050,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     6,          0,    1,    0,   909,     -1,  71,   52,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     7,          0,    0,    0,   910,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     8,          0,    0,    0,   911,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     7,          0,   11,    0,   764,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     6,          0,   15,    0,   765,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   766,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_43[] = {
	CG_FRAME(     1,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    1,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   53,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   54,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   55,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   11,    0,   908, 0x1050,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     6,          0,    1,    0,   909,     -1,  71,   56,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    0,    0,   910,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   911,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   911,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_44[] = {
	CG_FRAME(     1,          0,    0,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    1,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   57,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   58,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     1,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   11,    0,   908, 0x1021,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,    1,    0,   909,     -1,  71,   59,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,          0,  -64,    0,   904,     -1,   1,    0,   0,     0,   0,     0, 146,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   10,    0,   905,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   27,    0,   906,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   15,    0,   907,     -1,  70,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   11,    0,   908, 0x1050,  70,    0,   0,     0,   0,     0,  99,    208,     0,      0,    9,     0 ),
	CG_FRAME(     6,          0,    1,    0,   909,     -1,  71,   60,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    0,    0,   910,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     4,          0,    0,    0,   911,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   911,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 45: pl10_sp66 */
const Sint32 pl10_own_45[] = {
	CG_FRAME(     1,          0,   32,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   61,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   62,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   63,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   10,    0,   886, 0x1050,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   12,    0,   887,     -1,  71,   64,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    0,   888,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   889,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   890,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   891,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   892,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   710,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   711,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 46: pl10_sp66 */
const Sint32 pl10_own_46[] = {
	CG_FRAME(     1,          0,   32,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   65,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   66,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   10,    0,   886, 0x1021,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   12,    0,   887,     -1,  71,   67,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,  -22,    0,   883,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   884,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   885,     -1,  70,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   10,    0,   886, 0x1050,  70,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   12,    0,   887,     -1,  71,   68,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   888,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   889,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   890,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   891,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   892,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    0,    0,   893,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   893,     -1,  71,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 47: pl10_sp67 */
const Sint32 pl10_own_47[] = {
	CG_FRAME(     4,          0,   40,    1,   873, 0x3018,   1,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    2,   874, 0x3028,   1,   69,   0,     0,   0,     0, 153,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   875,     -1,  63,   70,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   876,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   877,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   878,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   879,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   675,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_47_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   676,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   677,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_47_loop ),
};

/* own 49: pl10_sp66 */
const Sint32 pl10_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   448, 0x3026,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_49_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_49_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl10_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   510,     -1,   1,    0,   1,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0, 156,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl10_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   510,     -1,   1,    0,   1,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0, 156,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl10_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   811,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 29: pl10_nage0 */
const Sint32 pl10_own_29[] = {
	CG_FRAME(     5,          0,    0,    0,   811,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   812,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   813,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   814, 0x300c,   1,    0,   1,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   815, 0x1334,   1,    0,   1,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   826,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   816,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   817,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     5,          0,    2,    0,   818, 0x300a,   1,    0,   1,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   819, 0x1332,   1,    0,   1,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   820,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   821,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   822,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   823,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   824,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   825,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   825,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_29_loop ),
};

/* own 30: pl10_nage0 */
const Sint32 pl10_own_30[] = {
	CG_FRAME(     5,          0,    0,    0,   811,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   515,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   516,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   517,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   518, 0x300d,   1,    0,   1,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   519,     -1,   1,    0,   1,     0,   0,     0,   0,    208,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   520,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   521,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   522,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   555,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_30_loop ),
};

const Sint32 pl10_own_01[] = {
	CG_FRAME(     4,          0,   16,    1,   668, 0x3018,   9,    0,   0,     0,   0,     0, 149,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    1,   669,     -1,   1,   26,   0,     0,   0,     0, 153,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   670, 0x3028,  62,   27,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   676,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   677,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_01_loop ),
};

const Sint32 pl10_own_02[] = {
	CG_FRAME(     4,          0,   16,    1,   668, 0x3018,   9,    0,   0,     0,   0,     0, 149,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   14,    1,   669,     -1,   9,   28,   0,     0,   0,     0, 153,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   670, 0x3028,  64,   29,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   671,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   673,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   674,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   675,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_02_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   676,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   677,     -1,  63,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_02_loop ),
};

/* own 3: pl10_sp13; own 48: pl10_sp6a */
const Sint32 pl10_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_03_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_03_loop ),
};

/* own 5: pl10_sp20 (5 + atck_level) */
const Sint32 pl10_own_05[] = {
	CG_FRAME(     4,          0,    0,    1,   689, 0x301c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   690, 0x133c,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   691,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   692,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   693,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   694, 0x1024,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  67,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_05_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  68,   85,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_05_loop ),
};

const Sint32 pl10_own_06[] = {
	CG_FRAME(     6,          0,    0,    1,   689, 0x301c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   690, 0x133c,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   691,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   692,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   693,     -1,  65,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   694, 0x1024,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   695,     -1,  67,   31,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_06_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   696,     -1,  68,   86,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_06_loop ),
};

/* own 7: pl10_sp22 (7 + atck_level) */
const Sint32 pl10_own_07[] = {
	CG_FRAME(     3,          0,    0,    0,   697,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   698,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_08[] = {
	CG_FRAME(     3,          0,    0,    0,   697,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   698,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 9: pl10_sp30 (9 + atck_level) */
const Sint32 pl10_own_09[] = {
	CG_FRAME(     6,          0,    0,    0,   700, 0x301e,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   701,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   702,     -1,  70,    0,   0,     0,   0,     0, 158,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   10,    0,   703, 0x1050,  70,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   12,    0,   704,     -1,  71,   32,   4,     0,   0,     0, 111,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   705,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   706,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   707,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   708,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   709,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   710,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_09_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_09_loop ),
};

const Sint32 pl10_own_10[] = {
	CG_FRAME(     6,          0,    0,    0,   700, 0x301e,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   701,     -1,  69,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   702,     -1,  70,    0,   0,     0,   0,     0, 158,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   10,    0,   703, 0x1050,  70,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   12,    0,   704,     -1,  71,   33,   4,     0,   0,     0, 111,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   705,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   706,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   707,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   708,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   709,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   710,     -1,  71,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    0,   711,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371, 0x301f,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_10_loop ),
};

/* own 11: pl10_sp31 (11 + atck_level) */
const Sint32 pl10_own_11[] = {
	CG_FRAME(     4,          0,    6,    0,   712,     -1,  72,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   713,     -1,  73,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   21,    0,   714, 0x1050,  74,   34,   4,     0,   0,     0, 103,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    8,    0,   715,     -1,  75,    0,   0,     0,   0,     0, 127,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   716,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   719,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    1,   720,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,   15,    0,   717,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    9,    0,   718,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_12[] = {
	CG_FRAME(     4,          0,    6,    0,   712,     -1,  72,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   24,    0,   713,     -1,  73,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   21,    0,   714, 0x1050,  74,   35,   4,     0,   0,     0, 103,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    8,    0,   715,     -1,  75,    0,   0,     0,   0,     0, 127,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   716,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   719,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    1,   720,     -1,  75,    0,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,   15,    0,   717,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    9,    0,   718,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 13: pl10_sp31 (13 + atck_level), pl10_sp32 (13 + atck_level) */
const Sint32 pl10_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   730,     -1,  76,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   22,    0,   731,     -1,  76,    0,   0,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    4,    0,   732,     -1,  76,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    6,    0,   733, 0x1050,  77,    0,   0,     0,   0,     0, 149,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    5,    0,   734,     -1,  78,   36,   4,     0,   0,     0,   0,    208,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    1,   735,     -1,  78,    0,   0,     0,   0,     0,   0,    208,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    1,   738,     -1,  78,    0,   0,     0,   0,     0,   0,    208,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    1,   739,     -1,  78,    0,   0,     0,   0,     0,   0,    208,     0,      0,   11,     0 ),
	CG_FRAME(     4,          0,    0,    0,   736,     -1,  78,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   737,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_13_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_13_loop ),
};

/* own 15: pl10_sp32 (15 + atck_level), pl10_sp33 (15 + atck_level) */
const Sint32 pl10_own_15[] = {
	CG_FRAME(     5,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   752,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   753, 0x1024,  79,   38,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   754,     -1,  79,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   755,     -1,  79,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_16[] = {
	CG_FRAME(     5,          0,    0,    0,   750,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   751,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   752,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   753, 0x1024,  79,   39,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   754,     -1,  79,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   755,     -1,  79,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 17: pl10_sp33 (17 + atck_level) */
const Sint32 pl10_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   740,     -1,  80,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   741,     -1,  80,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   742, 0x1050,  81,    0,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   743,     -1,  82,    0,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   744,     -1,  82,   40,   4,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     8,          0,    0,    0,   745,     -1,  82,    0,   3,     0,   0,     0,   0,    208,     0,      0,   10,     0 ),
	CG_FRAME(     7,          0,    0,    0,   749,     -1,  82,    0,   3,     0,   0,     0,   0,    208,     0,      0,   10,     0 ),
	CG_FRAME(     6,          0,    0,    0,   746,     -1,  82,    0,   3,     0,   0,     0,   0,    208,     0,      0,   10,     0 ),
	CG_FRAME(     5,          0,    0,    0,   747,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,   10,     0 ),
	CG_FRAME(     4,          0,    0,    0,   748,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,   10,     0 ),
	CG_FRAME(     4,          0,    0,    0,   573,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_17_loop ),
};

const Sint32 pl10_own_52[] = {
	CG_FRAME(     5,          0,    0,    0,   756,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   10,    0,   757,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   11,    0,   758,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   15,    0,   759,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   11,    0,   760,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    1,    0,   761,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    0,    0,   762,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,    0,    0,   763,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,   11,    0,   764,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    9,     0 ),
	CG_FRAME(     5,          0,   15,    0,   765,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,   766,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   766,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 53: pl10_sp70 */
const Sint32 pl10_own_53[] = {
	CG_FRAME(     3,          0,    0,    0,   721,     -1,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   722, 0x301b,   1,    0,   0,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   723, 0x302c,   1,    0,   0,     0,   0,     0, 115,    208,     0,      0,   17,     0 ),
	CG_FRAME(     6,          0,    1,    0,   724,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     7,          0,    0,    0,   725,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     8,          0,    0,    0,   726,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     7,          0,    0,    0,   727,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     6,          0,    0,    0,   728,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     5,          0,    0,    0,   729,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,    0,   545,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
};

const Sint32 pl10_own_53_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,   17,     0 ),
	CG_NEXT( pl10_own_53_loop ),
};

/* own 19: pl10_sp40 (19 + atck_level) */
const Sint32 pl10_own_19[] = {
	CG_FRAME(     3,          0,    0,    1,   678, 0x3019,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_19_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   392,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393, 0x1336,   1,    0,   0,     0,   0,     0,   1,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396, 0x1337,   1,    0,   0,     0,   0,     0,   1,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   397,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_own_19_loop ),
};

/* own 21: pl10_sp42 (21 + atck_level) */
const Sint32 pl10_own_21[] = {
	CG_FRAME(     1,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 23: pl10_sp42 (23 + atck_level) */
const Sint32 pl10_own_23[] = {
	CG_FRAME(     2,          0,    0,    0,   679,     -1,   1,    0,   0,     0,   0,     0, 127,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   22,    0,   680, 0x1050,   1,    0,   0,     0,   0,     0, 147,    208,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,   11,    0,   681,     -1,  83,   42,   0,     0,   0,     0, 115,    208,     0,      0,    5,     0 ),
	CG_FRAME(     7,          0,    0,    0,   682,     -1,  83,    0,   0,     0,   0,     0,   0,    208,     0,      0,    5,     0 ),
	CG_FRAME(     6,          0,    0,    0,   573,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    5,     0 ),
	CG_FRAME(     5,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 25: pl10_sp44 (25 + atck_level) */
const Sint32 pl10_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   682,     -1,  83,    0,   0,     0,   0,     0, 148,    208,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,   20,    0,   683,     -1,  83,    0,   0,     0,   0,     0, 107,    208,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,   31,    0,   684, 0x1050,  84,    0,   0,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   685,     -1,  84,   43,   0,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   686,     -1,  85,   43,   0,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   687,     -1,  85,    0,   3,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,  85,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 27: pl10_sp44 (27 + atck_level) */
const Sint32 pl10_own_27[] = {
	CG_FRAME(     6,          0,    0,    0,   682,     -1,   1,    0,   0,     0,   0,     0, 148,    208,    18,      0,    5,     0 ),
	CG_FRAME(     6,          0,   20,    0,   683,     -1,   1,    0,   0,     0,   0,     0, 107,    208,    19,      0,    5,     0 ),
	CG_FRAME(     1,          0,   31,    0,   684, 0x1050,   1,    0,   0,     0,   0,     0,   0,    208,    20,      0,    6,     0 ),
	CG_FRAME(     5,          0,    0,    0,   684, 0x102d,   1,    0,   0,     0,   0,     0,   0,    208,    20,      0,    6,     0 ),
	CG_FRAME(     6,          0,    0,    0,   685, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,    21,      0,    6,     0 ),
	CG_FRAME(    16,          0,    0,    0,   687,     -1,   1,    0,   0,     0,   0,     0, 148,    208,    11,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    1,   686, 0x1053,   1,    0,   0,     0,   0,     0, 154,    208,    14,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    1,   687, 0x1053,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(    21,          0,    0,    2,   687, 0x1053,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    6,     0 ),
	CG_FRAME(     4,          0,    0,    0,   688,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 54: pl10_sp80 (54 + atck_level) */
const Sint32 pl10_own_54[] = {
	CG_FRAME(     2,          0,    0,    2,   767,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   768,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   769,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   770, 0x1024,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   771, 0x3032,  67,   81,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   772,     -1,  67,   81,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   786,     -1,  67,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 63: pl10_sp82 (63 + atck_level), pl10_sp85 (63 + atck_level) */
const Sint32 pl10_own_63[] = {
	CG_FRAME(     3,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_64[] = {
	CG_FRAME(     3,          0,    0,    0,   571,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   572,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   336,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_55[] = {
	CG_FRAME(     2,          0,    0,    2,   767,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   768,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   769,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    1,   770, 0x1024,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    4,    0,   771, 0x3030,  67,   74,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   772,     -1,  67,   74,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   773,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   774,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   774,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 56: pl10_sp82 */
const Sint32 pl10_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   768,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   769,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   770, 0x1024,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   771, 0x3031,  67,   75,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   771,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 57: pl10_sp83 */
const Sint32 pl10_own_57[] = {
	CG_FRAME(     2,          0,    0,    0,   775,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   776,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   777,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   778,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   779,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   780, 0x1024,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   781, 0x3032,  67,   76,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   782,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   783,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   784,     -1,  67,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   785,     -1,  67,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_51 ),
};

/* own 58: pl10_sp90 (58 + atck_level) */
const Sint32 pl10_own_58[] = {
	CG_FRAME(     3,          0,   16,    0,   787,     -1,   1,    0,   0,     0,   0,     0, 150,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   788,     -1,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    4,    0,   789,     -1,   1,    0,   0,     0,   0,     0, 107,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    7,    0,   790, 0x1024,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   791, 0x3008,   1,   83,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   792,     -1,  66,   77,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   793,     -1,  66,   77,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   794,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   795,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   795,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl10_own_59[] = {
	CG_FRAME(     5,          0,   16,    0,   787,     -1,   1,    0,   0,     0,   0,     0, 150,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   16,    0,   788,     -1,   1,    0,   0,     0,   0,     0, 154,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    0,   789,     -1,   1,    0,   0,     0,   0,     0, 107,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    7,    0,   790, 0x1024,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,   16,    0,   791, 0x3008,   1,   84,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   792,     -1,  66,   78,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   793,     -1,  66,   78,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   794,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   795,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   795,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 60: pl10_sp92 (60 + atck_level) */
const Sint32 pl10_own_60[] = {
	CG_FRAME(     3,          0,    0,    0,   796, 0x1024,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   797, 0x3009,  66,   79,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   798,     -1,  66,   79,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   799,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   800,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   801,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   802,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_51 ),
};

const Sint32 pl10_own_61[] = {
	CG_FRAME(     3,          0,    0,    0,   796, 0x1024,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   797, 0x3009,  66,   80,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   798,     -1,  66,   80,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   799,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   800,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   801,     -1,  66,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   802,     -1,  66,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_51 ),
};

/* own 62: pl10_sp92, pl10_sp93 */
const Sint32 pl10_own_62[] = {
	CG_FRAME(     4,          0,    0,    0,   801,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   802,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_51 ),
};

/* own 65: pl10_sp94 */
const Sint32 pl10_own_65[] = {
	CG_FRAME(     6,          0,    0,    0,   699,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl10_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl10_nml_00 ),
};

const Sint32 *const pl10_shot_tbl[] = {
	pl10_shot_00, pl10_shot_01, pl10_shot_02, pl10_shot_03, 0,
};

const Sint32 pl10_shot_01[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   2,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl10_shot_01 ),
};

const Sint32 pl10_shot_02[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   2,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl10_shot_02 ),
};

const Sint32 pl10_shot_03[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl10_shot_03 ),
};

const Sint32 pl10_shot_00[] = {
	CG_FRAME(     3,          0,    0,    0,   174, 0x302a,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   179,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   183,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   184,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   185,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   187,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   190,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   191,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   192,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   193,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   194,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   196,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   197,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   198,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   199,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   200,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   201,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   202,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   203,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 *const pl10_ef_tbl[] = {
	pl10_ef_00, pl10_ef_01, pl10_ef_02, pl10_ef_03, pl10_ef_04, pl10_ef_05,
	pl10_ef_06, pl10_ef_07, pl10_ef_08, pl10_ef_09, pl10_ef_10, pl10_ef_11,
	pl10_ef_12, pl10_ef_13, pl10_ef_14, pl10_ef_15, pl10_ef_16, pl10_ef_17,
	pl10_ef_18, pl10_ef_19, pl10_ef_20, pl10_ef_21, pl10_ef_22, pl10_ef_23,
	0,
};

const Sint32 pl10_ef_00[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   148,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   165,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   166,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   167,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   168,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   169,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   170,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   171,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   172,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   173,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_01[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    71,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_02[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_03[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   112,     -1 ),
};

const Sint32 pl10_ef_10[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_04[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl10_ef_11[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    97,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    98,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_05[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_07[] = {
	CG_EF_FRAME(     2,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_08[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_09[] = {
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
	CG_EF_FRAME(     1,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_16[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   308,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   309,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   310,     -1 ),
	CG_EF_FRAME(     6, FRAME_LOOP,    0,    0,   311,     -1 ),
	CG_NEXT( pl10_ef_16 ),
};

const Sint32 pl10_ef_15[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   293,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   294,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   295,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   296,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   297,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   299,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   300,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   301,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   302,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   307,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_17[] = {
	CG_EF_FRAME(     5,          0,    0,    0,   261,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   262,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   263,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   264,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   265,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   266,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   267,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   268,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   269,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   270,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   271,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   272,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   273,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   274,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   275,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   276,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_18[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   239,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   240,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   241,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   242,     -1 ),
};

const Sint32 pl10_ef_19[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   242,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   243,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   244,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   245,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   246,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   247,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   248,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   249,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   250,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   251,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   252,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_20[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   312,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   313,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   314,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   315,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   316,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   317,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   318,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   319,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   320,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   321,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   322,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   323,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   324,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   325,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   326,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   327,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_13[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,   253,     -1 ),
};

const Sint32 pl10_ef_14[] = {
	CG_EF_FRAME(     6,          0,    0,    0,   254,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   255,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   256,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   257,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   258,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   259,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   260,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_21[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   277,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   278,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   279,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   280,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   281,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   282,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   283,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   284,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   285,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   286,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   287,     -1 ),
	CG_EF_FRAME(     2,          0,  -80,    0,   289,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   290,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   291,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   292,     -1 ),
	CG_NEXT( pl10_ef_21 ),
};

const Sint32 pl10_ef_22[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   293,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   294,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   295,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   296,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   297,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   298,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   299,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   300,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   301,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   302,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   303,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   304,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   305,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   306,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   307,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl10_ef_12[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   204,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   205,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   206,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   207,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   208,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   209,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   210,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   211,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   212,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   213,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   214,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   215,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   216,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   217,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   218,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   219,     -1 ),
	CG_NEXT( pl10_ef_12 ),
};

const Sint32 pl10_ef_23[] = {
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0, 221,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(   -34,          0,   -1,   -1,     1, 0x0000, 223,    0, 255,   255,   1,     0,   0,      0,   224,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,   225,     -1,   1,    0,   0,     0, 226,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(   -29,          0,   -1,   -1,     1, 0x0000, 228,    0, 255,   255,   1,     0,   0,      0,   229,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,   230,     -1,   1,    0,   0,     0, 231,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(   -24,          0,   -1,   -1,     1, 0x0000, 233,    0, 255,   255,   1,     0,   0,      0,   234,      0,  255,   255 ),
	CG_FRAME(     1,          0,    0,    0,   235,     -1,   1,    0,   0,     0, 236,     0, 255,    255,     1,      0,    0,     0 ),
	CG_FRAME(   -19,          0,   -1,   -1,     1, 0x0000, 238,    0, 255,   255,   1,    64,   0,      0,   255,    255,  255,   255 ),
};
