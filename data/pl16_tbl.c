/* Geese Howard (fighter 22): the animations, PL16_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl16_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl16_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl16.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl16_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl16_shot_NN, pl16_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl16_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl16_hit.c)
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

extern const Sint32 pl16_nml_00[], pl16_nml_02[], pl16_nml_03[], pl16_nml_04[], pl16_nml_06[], pl16_nml_10[],
	pl16_nml_11[], pl16_nml_12[], pl16_nml_12_loop[], pl16_nml_07[], pl16_nml_09[], pl16_nml_01[],
	pl16_nml_13[], pl16_nml_14[], pl16_nml_15[], pl16_nml_16[], pl16_nml_16_loop[], pl16_nml_17[],
	pl16_nml_17_loop[], pl16_nml_18[], pl16_nml_18_loop[], pl16_nml_18_loop_loop[], pl16_nml_51[],
	pl16_nml_30[], pl16_nml_30_loop[], pl16_nml_32[], pl16_nml_34[], pl16_nml_33[], pl16_nml_35[],
	pl16_nml_37[], pl16_nml_38[], pl16_nml_21[], pl16_nml_22[], pl16_nml_23[], pl16_nml_23_loop[],
	pl16_nml_24[], pl16_nml_25[], pl16_nml_26[], pl16_nml_26_loop[], pl16_nml_44[], pl16_nml_44_loop[],
	pl16_nml_45[], pl16_nml_45_loop[], pl16_nml_46[], pl16_nml_46_loop[], pl16_nml_42[], pl16_nml_42_loop[],
	pl16_nml_64[], pl16_nml_36[], pl16_nml_39[], pl16_nml_39_loop[], pl16_nml_40[], pl16_dm_00[], pl16_dm_01[],
	pl16_dm_01_loop[], pl16_dm_02[], pl16_dm_02_loop[], pl16_dm_03[], pl16_dm_03_loop[], pl16_dm_04[],
	pl16_dm_04_loop[], pl16_dm_05[], pl16_dm_05_loop[], pl16_dm_06[], pl16_dm_06_loop[], pl16_dm_07[],
	pl16_dm_07_loop[], pl16_dm_08[], pl16_dm_08_loop[], pl16_dm_09[], pl16_dm_09_loop[], pl16_dm_34[],
	pl16_dm_19[], pl16_dm_19_loop[], pl16_dm_20[], pl16_dm_21[], pl16_dm_22[], pl16_dm_27[], pl16_dm_32[],
	pl16_dm_32_loop[], pl16_dm_33[], pl16_dm_33_loop[], pl16_nml_52[], pl16_dm_44[], pl16_dm_23[],
	pl16_dm_23_loop[], pl16_dm_46[], pl16_dm_36[], pl16_dm_37[], pl16_dm_39[], pl16_dm_41[], pl16_dm_42[],
	pl16_dm_24[], pl16_dm_26[], pl16_dm_25[], pl16_dm_25_loop[], pl16_dm_47[], pl16_dm_47_loop[], pl16_dm_48[],
	pl16_dm_48_loop[], pl16_atck_00[], pl16_atck_02[], pl16_atck_03[], pl16_atck_04[], pl16_atck_05[],
	pl16_atck_06[], pl16_atck_07[], pl16_atck_08[], pl16_atck_09[], pl16_atck_10[], pl16_atck_11[],
	pl16_atck_12[], pl16_atck_13[], pl16_atck_14[], pl16_atck_14_loop[], pl16_atck_19[], pl16_atck_15[],
	pl16_atck_15_loop[], pl16_atck_20[], pl16_own_00[], pl16_own_01[], pl16_own_04[], pl16_own_05[],
	pl16_own_02[], pl16_own_20[], pl16_own_20_loop[], pl16_own_21[], pl16_own_21_loop[], pl16_own_22[],
	pl16_own_24[], pl16_nml_54[], pl16_nml_55[], pl16_nml_56[], pl16_own_07[], pl16_own_10[],
	pl16_own_10_loop[], pl16_nml_65[], pl16_own_11[], pl16_own_14[], pl16_own_08[], pl16_own_12[],
	pl16_own_15[], pl16_own_13[], pl16_own_16[], pl16_own_17[], pl16_own_17_loop[], pl16_own_38[],
	pl16_own_26[], pl16_own_26_loop[], pl16_own_27[], pl16_own_37[], pl16_own_28[], pl16_own_29[],
	pl16_own_30[], pl16_own_31[], pl16_own_32[], pl16_own_33[], pl16_own_34[], pl16_own_35[], pl16_own_36[],
	pl16_shot_00[], pl16_shot_01[], pl16_shot_14[], pl16_shot_02[], pl16_shot_03[], pl16_shot_12[],
	pl16_shot_04[], pl16_shot_05[], pl16_shot_13[], pl16_shot_06[], pl16_shot_07[], pl16_shot_08[],
	pl16_shot_09[], pl16_shot_10[], pl16_shot_11[], pl16_ef_00[], pl16_ef_10[], pl16_ef_01[], pl16_ef_02[],
	pl16_ef_03[], pl16_ef_04[], pl16_ef_05[], pl16_ef_06[], pl16_ef_06_loop[], pl16_ef_07[], pl16_ef_08[],
	pl16_ef_09[], pl16_unused_00[];
extern const Sint32 *const pl16_unk_04[], *const pl16_nml_tbl[], *const pl16_own_tbl[], *const pl16_atck_tbl[],
	*const pl16_dm_tbl[], *const pl16_shot_tbl[], *const pl16_ef_tbl[];
extern const Sint32 *const *const pl16_grp_tbl[];
extern const void *const pl16_char_head[];

const void *const pl16_char_head[] = {
	pl16_grp_tbl, pl16_unk_04, pl16_shot_tbl, pl16_ef_tbl,
};

const Sint32 *const pl16_unk_04[] = {
	pl16_nml_00, pl16_own_07, pl16_own_08, pl16_own_14, pl16_own_15, pl16_own_16,
	0,
};

const Sint32 *const *const pl16_grp_tbl[] = {
	pl16_nml_tbl, pl16_dm_tbl, pl16_own_tbl, pl16_atck_tbl, pl16_nml_tbl, pl16_dm_tbl,
	pl16_own_tbl, pl16_atck_tbl, pl16_nml_tbl, pl16_dm_tbl, pl16_own_tbl, pl16_atck_tbl,
};

const Sint32 *const pl16_nml_tbl[] = {
	pl16_nml_00, pl16_nml_01, pl16_nml_02, pl16_nml_03, pl16_nml_04, pl16_nml_04,
	pl16_nml_06, pl16_nml_07, pl16_nml_07, pl16_nml_09, pl16_nml_10, pl16_nml_11,
	pl16_nml_12, pl16_nml_13, pl16_nml_14, pl16_nml_15, pl16_nml_16, pl16_nml_17,
	pl16_nml_18, pl16_nml_18, pl16_nml_18, pl16_nml_21, pl16_nml_22, pl16_nml_23,
	pl16_nml_24, pl16_nml_25, pl16_nml_26, pl16_nml_00, pl16_nml_00, pl16_nml_00,
	pl16_nml_30, pl16_nml_30, pl16_nml_32, pl16_nml_33, pl16_nml_34, pl16_nml_35,
	pl16_nml_36, pl16_nml_37, pl16_nml_38, pl16_nml_39, pl16_nml_40, pl16_nml_00,
	pl16_nml_42, pl16_nml_42, pl16_nml_44, pl16_nml_45, pl16_nml_46, pl16_nml_44,
	pl16_nml_45, pl16_nml_46, pl16_nml_00, pl16_nml_51, pl16_nml_52, pl16_nml_52,
	pl16_nml_54, pl16_nml_55, pl16_nml_56, pl16_nml_56, pl16_nml_55, pl16_nml_55,
	pl16_nml_00, pl16_nml_00, pl16_nml_00, pl16_nml_00, pl16_nml_64, pl16_nml_65,
	0,
};

const Sint32 *const pl16_own_tbl[] = {
	pl16_own_00, pl16_own_01, pl16_own_02, pl16_own_02, pl16_own_04, pl16_own_05,
	pl16_nml_00, pl16_own_07, pl16_own_08, pl16_nml_00, pl16_own_10, pl16_own_11,
	pl16_own_12, pl16_own_13, pl16_own_14, pl16_own_15, pl16_own_16, pl16_own_17,
	pl16_own_17, pl16_own_17, pl16_own_20, pl16_own_21, pl16_own_22, pl16_own_22,
	pl16_own_24, pl16_own_24, pl16_own_26, pl16_own_27, pl16_own_28, pl16_own_29,
	pl16_own_30, pl16_own_31, pl16_own_32, pl16_own_33, pl16_own_34, pl16_own_35,
	pl16_own_36, pl16_own_37, pl16_own_38, 0,
};

const Sint32 *const pl16_atck_tbl[] = {
	pl16_atck_00, pl16_atck_00, pl16_atck_02, pl16_atck_03, pl16_atck_04, pl16_atck_05,
	pl16_atck_06, pl16_atck_07, pl16_atck_08, pl16_atck_09, pl16_atck_10, pl16_atck_11,
	pl16_atck_12, pl16_atck_13, pl16_atck_14, pl16_atck_15, pl16_atck_12, pl16_atck_13,
	pl16_atck_14, pl16_atck_19, pl16_atck_20, pl16_nml_00, pl16_nml_00, pl16_nml_00,
	pl16_nml_00, pl16_nml_00, pl16_nml_00, pl16_nml_00, pl16_nml_00, pl16_nml_00,
	pl16_nml_00, pl16_nml_00, 0,
};

const Sint32 *const pl16_dm_tbl[] = {
	pl16_dm_00, pl16_dm_01, pl16_dm_02, pl16_dm_03, pl16_dm_04, pl16_dm_05,
	pl16_dm_06, pl16_dm_07, pl16_dm_08, pl16_dm_09, pl16_nml_21, pl16_nml_22,
	pl16_nml_23, pl16_nml_24, pl16_nml_25, pl16_nml_26, pl16_nml_00, pl16_nml_00,
	pl16_nml_00, pl16_dm_19, pl16_dm_20, pl16_dm_21, pl16_dm_22, pl16_dm_23,
	pl16_dm_24, pl16_dm_25, pl16_dm_26, pl16_dm_27, pl16_dm_19, pl16_dm_21,
	pl16_nml_30, pl16_nml_30, pl16_dm_32, pl16_dm_33, pl16_dm_34, pl16_nml_00,
	pl16_dm_36, pl16_dm_37, pl16_dm_37, pl16_dm_39, pl16_dm_39, pl16_dm_41,
	pl16_dm_42, pl16_nml_52, pl16_dm_44, pl16_nml_00, pl16_dm_46, pl16_dm_47,
	pl16_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl16_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 41:
   pl_swalk_set; nml 60: pl_delta_set; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl16_nml_00[] = {
	CG_FRAME(     1,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   100,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

/* nml 2: em_mv20, pl_walk_set */
const Sint32 pl16_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   1,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl16_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,  64,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,  64,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl16_nml_04[] = {
	CG_FRAME(     2,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_06[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

/* nml 10: pl_turn_set */
const Sint32 pl16_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   173,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_12_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl16_nml_07[] = {
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_09[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_01 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl16_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_01 ),
};

/* nml 13: pl_turn_set */
const Sint32 pl16_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   174,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_14[] = {
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_15[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_01 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl16_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl16_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl16_nml_18[] = {
	CG_FRAME(     3,          0,    0,    0,   134,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   135,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   134,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_18_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_18_loop_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   141,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl16_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   143,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   144,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_51 ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl16_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   204,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  12,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,  12,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,  12,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,  12,    0,   3,     0,   0,     0, 159,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,  12,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   212,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_30_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl16_nml_32[] = {
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl16_catch1 */
const Sint32 pl16_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl16_nml_33[] = {
	CG_FRAME(     3,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl16_catch1 */
const Sint32 pl16_nml_35[] = {
	CG_FRAME(     3,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl16_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   188,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189, 0x1336,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   190,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   191,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192, 0x1337,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   193,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_37 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl16_nml_38[] = {
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl16_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl16_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl16_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl16_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   180,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl16_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   181,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl16_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   180,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   180,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_26_loop ),
};

const Sint32 pl16_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   238,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   239,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   240,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   241,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   242,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   243, 0x3013,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   241,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_44_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   242,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_44_loop ),
};

const Sint32 pl16_nml_45[] = {
	CG_FRAME(     7,          0,    0,    0,   245,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   514,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   515,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   516,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   517,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   246,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   247,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249, 0x3012,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_45_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   250,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   250,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   250,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_45_loop ),
};

const Sint32 pl16_nml_46[] = {
	CG_FRAME(     7,          0,    0,    0,   245,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   514,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   515,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   516,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   517,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   246,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_46_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   247,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   247,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_46_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl16_nml_42[] = {
	CG_FRAME(     5,          0,    0,    0,   563,     -1,   2,    0,   3,     0,   0,     0, 147,     64,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   564,     -1,   2,    0,   3,     0,   0,     0, 155,     64,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   565,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   566,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   567,     -1,   2,    0,   3,     0,   0,     0,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_42_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   568,     -1,   2,    0,   3,     0,   0,     0, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_42_loop ),
};

/* nml 64: ty03_app00 */
const Sint32 pl16_nml_64[] = {
	CG_FRAME(    24,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   231, 0xf001,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(  -128,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 36: ty00_app00 */
const Sint32 pl16_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   255,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl16_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0, 149,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl16_nml_40[] = {
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_00 ),
};

const Sint32 pl16_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   522,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   523,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   524,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   525,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   526,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   527,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   528,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   529,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   530,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   559,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   560,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   561,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   562,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   540,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   541,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   542,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   543,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   544,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   545,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   546,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   547,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   548,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   549,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   550,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   537,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   538,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   539,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   535,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   536,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   536,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_00 ),
};

const Sint32 pl16_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl16_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_01_loop ),
};

const Sint32 pl16_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   524,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl16_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl16_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   524,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   525,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   524,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   523,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl16_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   522,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_03_loop ),
};

const Sint32 pl16_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   526,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl16_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   526,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl16_dm_04_loop ),
};

const Sint32 pl16_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   528,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl16_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   526,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl16_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl16_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   528,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   529,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   528,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   527,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl16_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   526,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl16_dm_06_loop ),
};

const Sint32 pl16_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   531,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl16_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   531,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl16_dm_07_loop ),
};

const Sint32 pl16_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   532,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   533,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   532,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl16_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   531,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl16_dm_08_loop ),
};

const Sint32 pl16_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   533,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   534,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   533,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl16_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   531,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl16_dm_09_loop ),
};

const Sint32 pl16_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   528,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl16_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   541,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl16_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   542,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl16_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl16_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   545,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl16_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl16_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   546,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl16_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl16_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   547,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   548,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   549,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl16_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   550,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl16_dm_27 ),
};

const Sint32 pl16_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   530,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   530,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_32_loop ),
};

const Sint32 pl16_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   528,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   559,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   560,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   561,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl16_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   543,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl16_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl16_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   179, 0x3034,   1,    0,   5,     0,   0,     0, 150,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl16_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   2,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   218,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   219,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   220,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   221,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   222,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   537,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_23_loop ),
};

const Sint32 pl16_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   535,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   536,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   549,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl16_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   540,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl16_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl16_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   542,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl16_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   543,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl16_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   544,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl16_dm_42 ),
};

const Sint32 pl16_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   541,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   551,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   552,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   553,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   139,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_18_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl16_dm_26[] = {
	CG_FRAME(    12,          0,    0,    0,   555,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   556,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    15, FRAME_LOOP,    0,    0,   558,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl16_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl16_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   564,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   565, 0x1340,   6,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   569,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   570,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   572,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   547, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   548,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   550,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   176,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   177,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   211,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   212,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl16_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   563,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   564,     -1,   6,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   565, 0x1340,   6,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   566,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   569,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   570,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   571,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   572,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   547, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   548,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   549,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl16_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   550,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl16_dm_48_loop ),
};

const Sint32 pl16_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   299, 0x1120,  29,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   300,     -1,  29,    2,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   301,     -1,  29,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   299,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   302,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275, 0x1221,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   276,     -1,  28,    5,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   277,     -1,  28,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,  28,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   279,     -1,  28,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   280,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   281,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  30,    0,   0,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  30,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305, 0x1221,  30,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  31,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  31,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   302,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   283,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   284, 0x1123,   1,    3,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   285,     -1,   1,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   173,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   311,     -1,  32,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312, 0x1123,  32,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  33,    4,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   287,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289, 0x1224,  34,    0,   0,     0,   0,     0, 107,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  35,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292, 0x1224,  36,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  37,   32,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  37,   32,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   295,     -1,  37,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  37,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   317,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   318, 0x133c,  38,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   319,     -1,  38,    0,   0,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   320,     -1,  38,    0,   0,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   321, 0x1224,  38,    0,   0,     0,   0,     0, 127,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   322,     -1,  39,    8,   0,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   323,     -1,  39,   48,   0,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   324,     -1,  40,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   325,     -1,  41,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   326,     -1,  42,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   327, 0x1120,  42,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   328,     -1,  42,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   326,     -1,  42,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   329,     -1,  43,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330, 0x1221,  43,    0,   0,     0,   0,     0, 111,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  44,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1,  45,   49,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  45,   49,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   334,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   336,     -1,  43,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   168,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   337,     -1,  46,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x1123,  46,   10,   4,     0,   0,     0, 212,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  46,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   340,     -1,  46,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  46,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   341,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  47,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343, 0x1224,  48,    0,   0,     0,   0,     0, 157,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  49,   12,   0,     0,   0,     0, 210,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   345,     -1,  49,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   346,     -1,  49,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   347,     -1,  48,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,  47,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   349,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   349,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl16_jatck_set; atck 16: pl16_jatck_set */
const Sint32 pl16_atck_12[] = {
	CG_FRAME(     5,          0,    0,    0,   360, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   361,     -1,  59,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,  59,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,  59,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,  59,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   363,     -1,  59,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   362,     -1,  59,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_51 ),
};

/* atck 13: pl16_jatck_set; atck 17: pl16_jatck_set */
const Sint32 pl16_atck_13[] = {
	CG_FRAME(     5,          0,    0,    0,   365, 0x1221,  59,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  59,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  59,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,  59,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   369, 0x1221,  59,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,  59,   33,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,  59,   33,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   372,     -1,  59,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_18_loop_loop ),
};

/* atck 14: pl16_jatck_set; atck 18: pl16_jatck_set */
const Sint32 pl16_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   373, 0x1123,  60,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,  60,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  60,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  60,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  60,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  60,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  60,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   377,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_14_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   378,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   379,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_atck_14_loop ),
};

/* atck 19: pl16_jatck_set */
const Sint32 pl16_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   381, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,  50,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   383,     -1,  50,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,  50,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   140,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_18_loop_loop ),
};

/* atck 15: pl16_jatck_set */
const Sint32 pl16_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   354,     -1,   3,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,  61,   46,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   356,     -1,  61,   52,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,  61,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl16_atck_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   359,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_atck_15_loop ),
};

const Sint32 pl16_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   479,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   480,     -1,   1,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   388,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389, 0x1221,  51,   34,   4,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   390,     -1,  51,   34,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,  51,   34,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   392,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   282,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_00[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x3018,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    4,   395, 0x3028,  52,    0,   1,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   396,     -1,  52,    0,   1,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   397,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   403,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   403,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 1: ty01_app01 */
const Sint32 pl16_own_01[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   394, 0x3019,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    4,   395, 0x3028,  52,    0,   1,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   396,     -1,  52,    0,   1,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,  52,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    8,   406, 0x3028,  52,    0,   1,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   407,     -1,  53,    0,   1,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   408,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   409,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   410,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,  53,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   302,     -1,   1,    0,   1,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 4: pl16_sp50 (4 + atck_level) */
const Sint32 pl16_own_04[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   394, 0x3018,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395, 0x3028,  52,    0,   2,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   396,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   397,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   398,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  52,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  52,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   402,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   403,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_05[] = {
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    4,   394, 0x3019,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395, 0x3028,  52,    0,   2,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   396,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   397,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   404,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   405,     -1,  52,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    8,   406, 0x3028,  52,    0,   2,     0,   0,     0, 119,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   16,   407,     -1,  53,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   408,     -1,  53,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   409,     -1,  53,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   410,     -1,  53,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   411,     -1,  53,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   412,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 2: pl16_sp20 (2 + atck_level) */
const Sint32 pl16_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   3,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474, 0x301a,   3,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   475, 0x3029,  54,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   476,     -1,  54,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   477,     -1,  54,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   478,     -1,   3,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   372,     -1,   3,    0,   1,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl16_nml_18_loop_loop ),
};

/* own 20: pl16_sp40 (20 + atck_level) */
const Sint32 pl16_own_20[] = {
	CG_FRAME(     1,          0,    0,    0,   479,     -1,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   480, 0x301b,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   481,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   482, 0x302a,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_20_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   483,     -1,  55,    0,   2,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   484,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_20_loop ),
};

const Sint32 pl16_own_21[] = {
	CG_FRAME(     3,          0,    0,    0,   479,     -1,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   480, 0x301b,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   481,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482, 0x302a,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_21_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   483,     -1,  55,    0,   2,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   484,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_21_loop ),
};

/* own 22: pl16_sp42 (22 + atck_level) */
const Sint32 pl16_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   485, 0x1021,  55,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,  55,   26,   2,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   487,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488, 0x1021,  55,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,  55,   27,   2,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  55,    0,   2,     0,   0,     0, 151,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492, 0x300c,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   493, 0x3029,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   1,   28,   2,     0,   0,     0, 115,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   1,    0,   2,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   497,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 24: pl16_sp42 (24 + atck_level), pl16_sp43 (24 + atck_level) */
const Sint32 pl16_own_24[] = {
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl16_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl16_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl16_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   430,     -1,   1,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   431,     -1,   1,    0,   0,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 7: pl16_nage_int */
const Sint32 pl16_own_07[] = {
	CG_FRAME(     5,          0,    0,    0,   510, 0x300f,   0,    0,   0,     0,   0,     0, 147,    136,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511, 0x1024,   0,    0,   0,     0,   0,     0, 155,    136,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     4,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   514,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   515,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   516,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   517, 0x300d,   0,    0,   0,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   518, 0x1021,   0,    0,   0,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   519,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   520,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   521,     -1,   0,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 10: pl16_sp60 */
const Sint32 pl16_own_10[] = {
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_10_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_10_loop ),
};

/* nml 65: ty01_app02, ty02_app00 */
const Sint32 pl16_nml_65[] = {
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226, 0xf002,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 11: pl16_sp10 (11 + atck_level) */
const Sint32 pl16_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   413,     -1,   1,    0,   3,     0,   0,     7, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   414, 0x3009,  56,    0,   3,     0,   0,     7, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 14: pl16_sp13 (14 + atck_level), pl16_atemi_set (14 + atck_level) */
const Sint32 pl16_own_14[] = {
	CG_FRAME(    16,          0,    0,    1,   414,     -1,   1,    0,   3,     0,   0,     7,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0, 146,    208,    31,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416, 0x301c,   1,    0,   3,     0,   0,     0, 155,    208,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    34,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    35,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    36,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    38,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0, 147,    208,    39,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0, 153,    208,    40,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    1,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,   -9,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
};

/* own 8: pl16_nage_int */
const Sint32 pl16_own_08[] = {
	CG_FRAME(     6,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0, 146,    208,    31,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416, 0x300c,   1,    0,   3,     0,   0,     0, 155,    208,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    34,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    35,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    36,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    37,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    38,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0, 147,    208,    39,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0, 153,    208,    40,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    41,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    0,   426,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -9,    1,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,   -9,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    42,      0,    0,     0 ),
};

const Sint32 pl16_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   435,     -1,   1,    0,   3,     0,   0,     8, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   436, 0x3008,  57,    0,   3,     0,   0,     8, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   433,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   434,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_15[] = {
	CG_FRAME(    16,          0,    0,    1,   436,     -1,   1,    0,   3,     0,   0,     8,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   437,     -1,   1,    0,   3,     0,   0,     0, 127,    208,    16,      0,    0,     0 ),
	CG_FRAME(     5,          0,   16,    0,   438, 0x301d,   1,    0,   3,     0,   0,     0, 157,    208,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   439,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    18,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   440,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    19,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    20,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    21,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    22,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    23,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    24,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    25,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   447,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    26,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    28,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    29,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   452,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    1,   453,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    30,      0,    0,     0 ),
};

const Sint32 pl16_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,   1,    0,   3,     0,   0,     9, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   455, 0x3009,  58,    0,   3,     0,   0,     9, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   471,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   472,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0, 155,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_16[] = {
	CG_FRAME(    16,          0,    0,    1,   455,     -1,   1,    0,   3,     0,   0,     9,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   456,     -1,   1,    0,   0,     0,   0,     0, 149,    208,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   457, 0x301e,   1,    0,   0,     0,   0,     0, 155,    208,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   1,    0,   0,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   461,     -1,   1,    0,   0,     0,   0,     0, 149,    208,    11,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   462,     -1,   1,   45,   4,     0,   0,     0, 155,    208,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   463,     -1,   1,   45,   0,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   464,     -1,   1,   45,   0,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   465,     -1,   1,   45,   0,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   470,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
};

/* own 17: pl16_sp30 (17 + atck_level) */
const Sint32 pl16_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   499, 0x3020,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   500,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501, 0x3021,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   502,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   503, 0x302c,   2,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_17_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   504,     -1,   2,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   2,    0,   1,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,   2,    0,   1,     0,   0,     0,  32,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   505,     -1,   2,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_17_loop ),
};

/* own 38: pl16_sp34 */
const Sint32 pl16_own_38[] = {
	CG_FRAME(    10,          0,    0,    0,   504,     -1,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   506,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   507,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   509,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 26: pl16_sp70 */
const Sint32 pl16_own_26[] = {
	CG_FRAME(     2,          0,    0,    0,   479,     -1,   9,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480, 0x301f,   9,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   481,     -1,   9,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482,     -1,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   482, 0x302a,  55,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_26_loop[] = {
	CG_FRAME(     3,          0,    1,    1,   483,     -1,  55,   35,   2,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   484,     -1,  55,   35,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_26_loop ),
};

/* own 27: pl16_sp74 */
const Sint32 pl16_own_27[] = {
	CG_FRAME(     5,          0,    0,    0,   281,     -1,   1,    0,   3,     0,   0,     0, 149,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   282,     -1,   1,    0,   3,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 37: pl16_sp74 */
const Sint32 pl16_own_37[] = {
	CG_FRAME(     3,          0,    1,    0,   483,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   484,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   483,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   484,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl16_own_37 ),
};

const Sint32 pl16_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,   299, 0x3008,   1,    0,   2,     0,   0,     0, 148,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   300, 0x1020,   1,   36,   2,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   301,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   299,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_29[] = {
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   304,     -1,   1,    0,   2,     0,   0,     0, 159,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   305, 0x3009,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   306, 0x1021,   1,    0,   2,     0,   0,     0, 212,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   307,     -1,   1,   37,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   308,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   309,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   310,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   302,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   311, 0x3008,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312, 0x1023,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   313,     -1,   1,   38,   2,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   314,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   315,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   316,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   173,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   173,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   342,     -1,   2,    0,   2,     0,   0,     0, 149,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343, 0x3008,   2,    0,   2,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x1024,   2,    0,   2,     0,   0,     0, 210,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   345,     -1,   2,   39,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   346,     -1,   2,   11,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   347,     -1,   2,   11,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   348,     -1,   2,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   349,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_32[] = {
	CG_FRAME(     2,          0,    0,    0,   329,     -1,   2,    0,   2,     0,   0,     0, 149,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330, 0x300c,   2,    0,   2,     0,   0,     0, 155,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331, 0x1021,   2,    0,   2,     0,   0,     0, 111,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   332,     -1,   2,   40,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   333,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   334,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   335,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   336,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   175,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   168,     -1,   2,    0,   2,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_33[] = {
	CG_FRAME(     2,          0,    0,    0,   274, 0x300f,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275, 0x1020,   1,    0,   2,     0,   0,     0, 155,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   276,     -1,   1,   41,   2,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   277,     -1,  16,   41,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   278,     -1,  16,   41,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   279,     -1,  16,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   280,     -1,  16,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   281,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   282,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   199,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   200,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   283, 0x1023,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   284,     -1,   1,   42,   2,     0,   0,     0, 107,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    2,    0,   285,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   286,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   173,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   173,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl16_own_35[] = {
	CG_FRAME(     1,          0,    0,    0,   186,     -1,   1,    0,   2,     0,   0,     0, 147,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   318,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   319,     -1,   1,    0,   2,     0,   0,     0, 127,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   320,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   321, 0x1024,   1,    0,   2,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   322,     -1,   1,   43,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    1,   323,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   324,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    1,   325,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   185,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   186,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   187,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   187,     -1,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 36: pl16_sp80 */
const Sint32 pl16_own_36[] = {
	CG_FRAME(     2,          0,    0,    0,   490,     -1,   1,    0,   2,     0,   0,     0, 151,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   1,    0,   2,     0,   0,     0, 154,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   492, 0x300a,   1,    0,   2,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   14,   493, 0x302b,   1,    0,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   1,   44,   2,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 *const pl16_shot_tbl[] = {
	pl16_shot_00, pl16_shot_01, pl16_shot_02, pl16_shot_03, pl16_shot_04, pl16_shot_05,
	pl16_shot_06, pl16_shot_07, pl16_shot_08, pl16_shot_09, pl16_shot_10, pl16_shot_11,
	pl16_shot_12, pl16_shot_13, pl16_shot_14, 0,
};

const Sint32 pl16_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_01[] = {
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    26,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    27,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    28,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    31,     -1,   1,    1,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_shot_01 ),
};

const Sint32 pl16_shot_14[] = {
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    26,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    27,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    28,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    31,     -1,   1,    2,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl16_shot_14 ),
};

const Sint32 pl16_shot_02[] = {
	CG_FRAME(     3,          0,    0,    0,    -1,     -1,   2,    9,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_03[] = {
	CG_FRAME(     3,          0,    0,    0,    -1,     -1,   2,   10,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   10,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_12[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   3,   15,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_04[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   4,    5,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_05[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   4,   16,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_13[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   5,    6,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_06[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,    7,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_07[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,    8,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_08[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,   11,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_09[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,   12,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_10[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,   13,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl16_shot_11[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   6,   14,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 *const pl16_ef_tbl[] = {
	pl16_ef_00, pl16_ef_01, pl16_ef_02, pl16_ef_03, pl16_ef_04, pl16_ef_05,
	pl16_ef_06, pl16_ef_07, pl16_ef_08, pl16_ef_09, pl16_ef_10, 0,
};

const Sint32 pl16_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl16_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   265,     -1 ),
};

const Sint32 pl16_ef_01[] = {
	CG_EF_FRAME(     3,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl16_ef_02[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    16,     -1 ),
};

const Sint32 pl16_ef_03[] = {
	CG_EF_FRAME(     3,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl16_ef_04[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    36,     -1 ),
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
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    48,     -1 ),
};

const Sint32 pl16_ef_05[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    56,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    62,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    63,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    64,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    65,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    65,     -1 ),
};

const Sint32 pl16_ef_06[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    66,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    67,     -1 ),
};

const Sint32 pl16_ef_06_loop[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    68,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    69,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    70,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    71,     -1 ),
	CG_NEXT( pl16_ef_06_loop ),
};

const Sint32 pl16_ef_07[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    72,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    73,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    74,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    75,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    76,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    77,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    81,     -1 ),
};

const Sint32 pl16_ef_08[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    87,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    88,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    89,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    90,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    91,     -1 ),
	CG_NEXT( pl16_ef_08 ),
};

const Sint32 pl16_ef_09[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    93,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    94,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    96,     -1 ),
};

const Sint32 pl16_unused_00[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};
