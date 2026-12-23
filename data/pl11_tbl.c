/* Iori Yagami (fighter 17): the animations, PL11_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl11_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl11_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl11.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl11_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl11_shot_NN, pl11_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl11_hit.c)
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

extern const Sint32 pl11_nml_00[], pl11_nml_01[], pl11_nml_02[], pl11_nml_03[], pl11_nml_04[], pl11_nml_05[],
	pl11_nml_06[], pl11_nml_06_loop[], pl11_nml_07[], pl11_nml_08[], pl11_nml_09[], pl11_nml_09_loop[],
	pl11_nml_10[], pl11_nml_11[], pl11_nml_12[], pl11_nml_12_loop[], pl11_nml_13[], pl11_nml_14[],
	pl11_nml_15[], pl11_nml_15_loop[], pl11_nml_16[], pl11_nml_16_loop[], pl11_nml_17[], pl11_nml_17_loop[],
	pl11_nml_18[], pl11_nml_51[], pl11_nml_32[], pl11_nml_34[], pl11_nml_37[], pl11_nml_38[], pl11_nml_33[],
	pl11_nml_35[], pl11_nml_21[], pl11_nml_22[], pl11_nml_23[], pl11_nml_23_loop[], pl11_nml_24[],
	pl11_nml_25[], pl11_nml_26[], pl11_nml_26_loop[], pl11_nml_30[], pl11_nml_30_loop[], pl11_nml_31[],
	pl11_nml_31_loop[], pl11_nml_36[], pl11_nml_64[], pl11_nml_64_loop[], pl11_nml_65[], pl11_nml_68[],
	pl11_nml_69[], pl11_nml_44[], pl11_nml_44_loop[], pl11_nml_45[], pl11_nml_45_loop[], pl11_nml_66[],
	pl11_nml_66_loop[], pl11_nml_67[], pl11_nml_67_loop[], pl11_nml_42[], pl11_nml_42_loop[], pl11_dm_00[],
	pl11_dm_01[], pl11_dm_01_loop[], pl11_dm_02[], pl11_dm_02_loop[], pl11_dm_03[], pl11_dm_03_loop[],
	pl11_dm_04[], pl11_dm_04_loop[], pl11_dm_05[], pl11_dm_05_loop[], pl11_dm_06[], pl11_dm_06_loop[],
	pl11_dm_07[], pl11_dm_07_loop[], pl11_dm_08[], pl11_dm_08_loop[], pl11_dm_09[], pl11_dm_09_loop[],
	pl11_dm_34[], pl11_dm_19[], pl11_dm_19_loop[], pl11_dm_20[], pl11_dm_21[], pl11_dm_22[], pl11_dm_27[],
	pl11_dm_32[], pl11_dm_32_loop[], pl11_dm_33[], pl11_dm_33_loop[], pl11_dm_43[], pl11_dm_44[],
	pl11_nml_52[], pl11_dm_23[], pl11_dm_23_loop[], pl11_dm_46[], pl11_dm_36[], pl11_dm_37[], pl11_dm_39[],
	pl11_dm_41[], pl11_dm_42[], pl11_dm_24[], pl11_dm_26[], pl11_dm_25[], pl11_dm_25_loop[], pl11_dm_47[],
	pl11_dm_47_loop[], pl11_dm_48[], pl11_dm_48_loop[], pl11_atck_00[], pl11_atck_01[], pl11_atck_04[],
	pl11_atck_05[], pl11_atck_02[], pl11_atck_03[], pl11_atck_06[], pl11_atck_07[], pl11_atck_08[],
	pl11_atck_09[], pl11_atck_10[], pl11_atck_11[], pl11_atck_12[], pl11_atck_14[], pl11_atck_13[],
	pl11_atck_15[], pl11_atck_15_loop[], pl11_atck_20[], pl11_atck_21[], pl11_nml_39[], pl11_nml_39_loop[],
	pl11_nml_40[], pl11_nml_27[], pl11_own_00[], pl11_own_00_loop[], pl11_own_01[], pl11_own_01_loop[],
	pl11_own_02[], pl11_own_03[], pl11_own_03_loop[], pl11_own_40[], pl11_own_40_loop[], pl11_own_41[],
	pl11_own_44[], pl11_own_44_loop[], pl11_own_08[], pl11_own_47[], pl11_own_09[], pl11_own_10[],
	pl11_own_10_loop[], pl11_own_37[], pl11_own_11[], pl11_own_12[], pl11_own_13[], pl11_own_15[],
	pl11_own_16[], pl11_own_17[], pl11_own_18[], pl11_own_19[], pl11_own_20[], pl11_own_21[], pl11_own_22[],
	pl11_own_23[], pl11_own_24[], pl11_own_26[], pl11_own_26_loop[], pl11_own_28[], pl11_own_30[],
	pl11_own_32[], pl11_own_34[], pl11_own_36[], pl11_own_05[], pl11_own_06[], pl11_nml_54[], pl11_nml_55[],
	pl11_nml_56[], pl11_shot_00[], pl11_shot_01[], pl11_shot_02[], pl11_shot_03[], pl11_shot_04[],
	pl11_shot_06[], pl11_shot_05[], pl11_ef_00[], pl11_ef_02[], pl11_ef_03[], pl11_ef_04[], pl11_ef_05[],
	pl11_ef_06[], pl11_ef_07[], pl11_ef_08[];
extern const Sint32 *const pl11_unk_04[], *const pl11_nml_tbl[], *const pl11_own_tbl[], *const pl11_atck_tbl[],
	*const pl11_dm_tbl[], *const pl11_shot_tbl[], *const pl11_ef_tbl[];
extern const Sint32 *const *const pl11_grp_tbl[];
extern const void *const pl11_char_head[];

const void *const pl11_char_head[] = {
	pl11_grp_tbl, pl11_unk_04, pl11_shot_tbl, pl11_ef_tbl,
};

const Sint32 *const pl11_unk_04[] = {
	pl11_own_05, pl11_own_06, pl11_own_09, pl11_own_34, pl11_own_34, pl11_own_10,
	pl11_own_11, pl11_own_12, pl11_own_13, pl11_own_12, pl11_own_15, pl11_own_16,
	pl11_own_17, pl11_own_37, pl11_own_37, pl11_own_37, 0,
};

const Sint32 *const *const pl11_grp_tbl[] = {
	pl11_nml_tbl, pl11_dm_tbl, pl11_own_tbl, pl11_atck_tbl, pl11_nml_tbl, pl11_dm_tbl,
	pl11_own_tbl, pl11_atck_tbl, pl11_nml_tbl, pl11_dm_tbl, pl11_own_tbl, pl11_atck_tbl,
};

const Sint32 *const pl11_nml_tbl[] = {
	pl11_nml_00, pl11_nml_01, pl11_nml_02, pl11_nml_03, pl11_nml_04, pl11_nml_05,
	pl11_nml_06, pl11_nml_07, pl11_nml_08, pl11_nml_09, pl11_nml_10, pl11_nml_11,
	pl11_nml_12, pl11_nml_13, pl11_nml_14, pl11_nml_15, pl11_nml_16, pl11_nml_17,
	pl11_nml_18, pl11_nml_18, pl11_nml_18, pl11_nml_21, pl11_nml_22, pl11_nml_23,
	pl11_nml_24, pl11_nml_25, pl11_nml_26, pl11_nml_27, pl11_nml_27, pl11_nml_27,
	pl11_nml_30, pl11_nml_31, pl11_nml_32, pl11_nml_33, pl11_nml_34, pl11_nml_35,
	pl11_nml_36, pl11_nml_37, pl11_nml_38, pl11_nml_39, pl11_nml_40, pl11_nml_02,
	pl11_nml_42, pl11_nml_42, pl11_nml_44, pl11_nml_45, pl11_nml_44, pl11_nml_45,
	pl11_nml_44, pl11_nml_45, pl11_nml_27, pl11_nml_51, pl11_nml_52, pl11_nml_52,
	pl11_nml_54, pl11_nml_55, pl11_nml_56, pl11_nml_56, pl11_nml_27, pl11_nml_27,
	pl11_nml_00, pl11_nml_00, pl11_nml_00, pl11_nml_00, pl11_nml_64, pl11_nml_65,
	pl11_nml_66, pl11_nml_67, pl11_nml_68, pl11_nml_69, 0,
};

const Sint32 *const pl11_own_tbl[] = {
	pl11_own_00, pl11_own_01, pl11_own_02, pl11_own_03, pl11_own_03, pl11_own_05,
	pl11_own_06, pl11_nml_54, pl11_own_08, pl11_own_09, pl11_own_10, pl11_own_11,
	pl11_own_12, pl11_own_13, pl11_own_12, pl11_own_15, pl11_own_16, pl11_own_17,
	pl11_own_18, pl11_own_19, pl11_own_20, pl11_own_21, pl11_own_22, pl11_own_23,
	pl11_own_24, pl11_own_24, pl11_own_26, pl11_own_26, pl11_own_28, pl11_own_28,
	pl11_own_30, pl11_own_30, pl11_own_32, pl11_own_32, pl11_own_34, pl11_own_34,
	pl11_own_36, pl11_own_37, pl11_own_37, pl11_own_37, pl11_own_40, pl11_own_41,
	pl11_own_41, pl11_own_41, pl11_own_44, pl11_own_44, pl11_own_44, pl11_own_47,
	pl11_own_32, pl11_own_47, 0,
};

const Sint32 *const pl11_atck_tbl[] = {
	pl11_atck_00, pl11_atck_01, pl11_atck_02, pl11_atck_03, pl11_atck_04, pl11_atck_05,
	pl11_atck_06, pl11_atck_07, pl11_atck_08, pl11_atck_09, pl11_atck_10, pl11_atck_11,
	pl11_atck_12, pl11_atck_13, pl11_atck_14, pl11_atck_15, pl11_atck_12, pl11_atck_13,
	pl11_atck_14, pl11_atck_15, pl11_atck_20, pl11_atck_21, pl11_nml_00, pl11_nml_00,
	pl11_nml_00, pl11_nml_00, pl11_nml_00, pl11_nml_00, pl11_nml_00, pl11_nml_00,
	pl11_nml_00, pl11_nml_00, 0,
};

const Sint32 *const pl11_dm_tbl[] = {
	pl11_dm_00, pl11_dm_01, pl11_dm_02, pl11_dm_03, pl11_dm_04, pl11_dm_05,
	pl11_dm_06, pl11_dm_07, pl11_dm_08, pl11_dm_09, pl11_nml_21, pl11_nml_22,
	pl11_nml_23, pl11_nml_24, pl11_nml_25, pl11_nml_26, pl11_nml_27, pl11_nml_27,
	pl11_nml_27, pl11_dm_19, pl11_dm_20, pl11_dm_21, pl11_dm_22, pl11_dm_23,
	pl11_dm_24, pl11_dm_25, pl11_dm_26, pl11_dm_27, pl11_dm_19, pl11_dm_21,
	pl11_nml_30, pl11_nml_31, pl11_dm_32, pl11_dm_33, pl11_dm_34, pl11_nml_00,
	pl11_dm_36, pl11_dm_37, pl11_dm_37, pl11_dm_39, pl11_dm_39, pl11_dm_41,
	pl11_dm_42, pl11_dm_43, pl11_dm_44, pl11_nml_00, pl11_dm_46, pl11_dm_47,
	pl11_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl11_win0, pl11_appear3, vs10_appear4, vs0a_appear7, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl11_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl11_nml_01[] = {
	CG_FRAME(     9,          0,    0,    0,   181,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   182,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   183,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   184,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   185,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,   186,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl11_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,  14,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,  12,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl11_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0, 113,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0, 108,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl11_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   181,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   226,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl11_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   224,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   225,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   181,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_09_loop ),
};

/* nml 10: vs0a_appear4, pl_turn_set */
const Sint32 pl11_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   229,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   230,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl11_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   231,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   232,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   233,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   181,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl11_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl11_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl11_nml_18[] = {
	CG_FRAME(     7,          0,    0,    0,   211,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   212,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   216,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   217,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   218,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   219,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl11_nml_51[] = {
	CG_FRAME(     3,          0,    0,    0,   221,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   222,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl11_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,  32,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl11_sp91, pl11_sp81, pl11_sp82 */
const Sint32 pl11_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl11_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   249,     -1,  14,    0,   3,     0,   0,     0,  22,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   251,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   252,     -1,  14,    0,   3,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   254,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_37 ),
};

/* nml 38: pl11_sp94, pl11_spa1, pl_dash_ism1 */
const Sint32 pl11_nml_38[] = {
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 33: vs0a_appear5, read1a, pl_bdash_set */
const Sint32 pl11_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0, 122,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   260,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: vs0a_appear6, pl11_sp92, pl11_sp81, pl11_sp82 */
const Sint32 pl11_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl11_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl11_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     1, 148,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     1, 156,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl11_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl11_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl11_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   237,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl11_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   237,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   236,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl11_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  12,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,  12,    0,   3,     0,   0,     0,  30,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   295,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   295,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl11_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   297,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   298,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  13,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   303,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   304,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,   297,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_31_loop ),
};

/* nml 36: pl11_appear0 */
const Sint32 pl11_nml_36[] = {
	CG_FRAME(     8,          0,    0,    1,   365,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   366,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   367,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: vs10_appear0 */
const Sint32 pl11_nml_64[] = {
	CG_FRAME(     7,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   429,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    2,    0,   431, 0x302a,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    1,    0,   432,     -1,   1,    0,   3,     0,   5,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   433,     -1,   1,    0,   3,     0,   5,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    2,   434,     -1,   1,    0,   3,     0,   5,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,   -1,    3,   435,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_64_loop[] = {
	CG_FRAME(     7,          0,    0,    3,   436,     -1,   1,    0,   3,     0,   6,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   437,     -1,   1,    0,   3,     0,   6,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   435,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   436,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   437,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    3,   435,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    3,   435,     -1,   1,    0,   3,     0,   6,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_64_loop ),
};

/* nml 65: vs10_appear3 */
const Sint32 pl11_nml_65[] = {
	CG_FRAME(     7,          0,    0,    4,   438, 0x302c,   1,    0,   3,     0,   7,     0, 144,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   439,     -1,   1,    0,   3,     0,   7,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   440,     -1,   1,    0,   3,     0,   7,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   441,     -1,   1,    0,   3,     0,   7,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    4,   442,     -1,   1,    0,   3,     0,   7,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,   -1,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 68: vs0a_appear0 */
const Sint32 pl11_nml_68[] = {
	CG_FRAME(     6,  FRAME_END,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 69: vs0a_appear1 */
const Sint32 pl11_nml_69[] = {
	CG_FRAME(     6,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   378, 0xf004,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_44_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_44_loop ),
};

const Sint32 pl11_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   400,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   401,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_45_loop ),
};

/* nml 66: pl11_win21 */
const Sint32 pl11_nml_66[] = {
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_66_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_66_loop ),
};

/* nml 67: pl11_win22 */
const Sint32 pl11_nml_67[] = {
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_67_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   408,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   407,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_67_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl11_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   344,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   346,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   347,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_42_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_42_loop ),
};

const Sint32 pl11_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   971,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   972,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   973,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   974,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   981,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   982,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   983,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   984,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   985,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,  1054,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,  1053,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,  1052,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,  1051,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,  1019,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,  1020,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,  1021,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,  1022,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,  1023,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,  1024,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,  1025,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,  1026,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,  1027,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,  1028,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,  1029,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,  1003,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,  1004,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,  1005,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   998,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   998,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   998,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_00 ),
};

const Sint32 pl11_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   971,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   972,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl11_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   971,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_01_loop ),
};

const Sint32 pl11_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   972,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   973,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   972,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl11_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   971,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl11_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   973,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   974,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   973,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   972,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl11_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   971,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_03_loop ),
};

const Sint32 pl11_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   981,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   982,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl11_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   981,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl11_dm_04_loop ),
};

const Sint32 pl11_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   982,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   983,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   982,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl11_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   981,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl11_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl11_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   983,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   984,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   983,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   982,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl11_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   981,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl11_dm_06_loop ),
};

const Sint32 pl11_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   994,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   995,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl11_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   994,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl11_dm_07_loop ),
};

const Sint32 pl11_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   995,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   996,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   995,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl11_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   994,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl11_dm_08_loop ),
};

const Sint32 pl11_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   996,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   997,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   996,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   995,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl11_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   994,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl11_dm_09_loop ),
};

const Sint32 pl11_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   983,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl11_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,  1020,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl11_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1021,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl11_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl11_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1024,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl11_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl11_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1025,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl11_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl11_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,  1026,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1027,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,  1028,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl11_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,  1029,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl11_dm_27 ),
};

const Sint32 pl11_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   985,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   985,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_32_loop ),
};

const Sint32 pl11_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   983,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1054,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1053,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1052,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1051,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1054,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1053,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1052,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1051,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1021,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl11_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1022,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl11_dm_33_loop ),
};

/* dm 43: pl_dm10 */
const Sint32 pl11_dm_43[] = {
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,  24,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl11_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   237,     -1,   2,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   326,     -1,   2,    0,   3,     0,   0,     0,  14,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   322,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   323,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   324,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   325,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl11_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   1,    0,   5,     0,   0,     0,  23,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   311,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   312,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   313,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,  1003,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,  1004,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1005,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_23_loop ),
};

const Sint32 pl11_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   998,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1027,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1028,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl11_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,  1019,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl11_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,  1020,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl11_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,  1021,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl11_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,  1022,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl11_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,  1023,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl11_dm_42 ),
};

const Sint32 pl11_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,  1020,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1021,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1030,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1031,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,  1032,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   220,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl11_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,  1041,     -1,   1,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1042,     -1,   1,    0,   3,     0,   0,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,  1043,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,  1044,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl11_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   226,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   227,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   227,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl11_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1055,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1056,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1057,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1058,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1059,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1060,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1025,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1026, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1027,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1028,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1029,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   226,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   227,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   227,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl11_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   971,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1055,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1056,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,  1057,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,  1058,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,  1059,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,  1060,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1025,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1026, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1027,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,  1028,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl11_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,  1029,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl11_dm_48_loop ),
};

const Sint32 pl11_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   450, 0x1120,  66,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   451,     -1,  66,    1,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   452,     -1,  66,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   450,     -1,  66,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   503, 0x1120,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   504,     -1,  67,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   505,     -1,  67,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   506,     -1,  67,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   507,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   479, 0x1123,  32,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   480,     -1,  33,    3,   4,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   481,     -1,  33,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   483,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   534,     -1,  34,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   535, 0x1123,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  69,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  69,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   538,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   539,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   465, 0x1221,  29,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,  29,    5,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  68,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   468,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   469,     -1,  68,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   470,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   471,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 3: pl11_nml_p00 */
const Sint32 pl11_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   519,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521, 0x1221,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,  30,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   523,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   524,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   525,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   526,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   495,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   496, 0x1224,  52,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   497,     -1,  51,   31,   4,     0,   0,     0, 156,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   498,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   499,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501,     -1,  52,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   502,     -1,   1,    0,   3,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   540,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   541,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   542, 0x1224,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   543,     -1,  36,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,  36,    9,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   545,     -1,  35,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   546,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   547,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   548,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl11_sit_p00 */
const Sint32 pl11_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   556, 0x1120,  65,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   557,     -1,  70,   10,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   559,     -1,  65,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   233,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl11_sit_p00 */
const Sint32 pl11_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   569,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   570,     -1,  37,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   571, 0x1221,  38,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   572,     -1,  38,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   573,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   574,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   576,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   226,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl11_sit_k00 */
const Sint32 pl11_atck_10[] = {
	CG_FRAME(     4,          0,    0,    0,   577, 0x1123,  40,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   578,     -1,  40,   12,   4,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   579,     -1,  40,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   580,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   581,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   233,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl11_sit_k00 */
const Sint32 pl11_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   582,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   583,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   16,    0,   584, 0x1224,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   585,     -1,  41,   13,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,  41,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   587,     -1,  42,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   588, 0x1333,  43,    0,   3,     0,   0,     0, 168,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  43,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   590,     -1,  43,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   591,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   592,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   233,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl11_jatck_set; atck 16: pl11_jatck_set */
const Sint32 pl11_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   600, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   601,     -1,  71,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   603,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   602,     -1,  71,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   600,     -1,  71,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

/* atck 14: pl11_jatck_set; atck 18: pl11_jatck_set */
const Sint32 pl11_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   624, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   625,     -1,  45,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   626,     -1,  45,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   627,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   218,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   220,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

/* atck 13: pl11_jatck_set; atck 17: pl11_jatck_set */
const Sint32 pl11_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   612,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   613,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   615,     -1,  44,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   616,     -1,  44,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   617,     -1,  44,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   218,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   220,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

/* atck 15: pl11_jatck_set; atck 19: pl11_jatck_set */
const Sint32 pl11_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   637,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   638,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   639, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   640,     -1,  45,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   641,     -1,  45,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl11_atck_15_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   642,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   643,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl11_atck_15_loop ),
};

/* atck 20: pl11_jatck_set */
const Sint32 pl11_atck_20[] = {
	CG_FRAME(     5,          0,    0,    0,   959, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   960,     -1,  46,   30,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   961,     -1,  46,   30,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   962,     -1,  46,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   220,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_51 ),
};

const Sint32 pl11_atck_21[] = {
	CG_FRAME(     2,          0,    8,    0,   944,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   945,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   946,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   947,     -1,  47,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   948,     -1,  47,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   949,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   950,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   951,     -1,  48,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   952, 0x1024,  49,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   953, 0x3009,  50,   29,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   954,     -1,  50,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   955,     -1,  50,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   956,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   957,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   958,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    8,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl11_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl11_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0, 144,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl11_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl11_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl11_nml_00 ),
};

const Sint32 pl11_own_00[] = {
	CG_FRAME(     2,          0,    0,    1,   667, 0x3019,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   668, 0x1021,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    1,   669,     -1,  72,   22,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    2,   670, 0x3028,  53,   23,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   671,     -1,  53,   24,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   672,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   673,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   674,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   675,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   676,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_00_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   677,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   678,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_00_loop ),
};

const Sint32 pl11_own_01[] = {
	CG_FRAME(     2,          0,    0,    1,   667, 0x3019,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   668, 0x1021,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   669,     -1,   9,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    2,   670, 0x3028,  54,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   671,     -1,  54,   27,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   672,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   673,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   674,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   675,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   676,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   677,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   678,     -1,  55,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_01_loop ),
};

/* own 2: pl11_sp03 */
const Sint32 pl11_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,   679,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 3: vs0a_appear2 */
const Sint32 pl11_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   691, 0x3018,  57,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   692,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   693, 0x3029,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    1,   694,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   695,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   696,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   697,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   698,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     5,          0,    0,    0,   699,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   230,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_03_loop ),
};

/* own 40: pl11_sp70 */
const Sint32 pl11_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   897,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   898, 0x302a,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   899, 0x3021,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_40_loop[] = {
	CG_FRAME(     4,          0,    1,    0,   900,     -1,   9,    0,   0,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   899,     -1,   9,    0,   0,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   900,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   899,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_40_loop ),
};

/* own 41: pl11_sp72 (41 + atck_level) */
const Sint32 pl11_own_41[] = {
	CG_FRAME(     4,          0,    1,    0,   900,     -1,  58,    0,   0,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   899,     -1,  58,    0,   0,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_41 ),
};

/* own 44: pl11_sp73 (44 + atck_level) */
const Sint32 pl11_own_44[] = {
	CG_FRAME(     6,          0,    0,    0,   691,     -1,  57,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   692,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   693, 0x3029,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    1,   694,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   695,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   696,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     9,          0,    0,    0,   697,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     8,          0,    0,    0,   698,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     7,          0,    0,    0,   699,     -1,  57,    0,   1,     0,   0,     0,   0,    208,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_44_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   230,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_44_loop ),
};

/* own 8: pl11_sp30 */
const Sint32 pl11_own_08[] = {
	CG_FRAME(     1,          0,    0,    0,   813,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   814,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   830,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 47: pl11_sp64 (47 + atck_level) */
const Sint32 pl11_own_47[] = {
	CG_FRAME(    10,          0,    0,    0,   831,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   832,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   507,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 9: pl11_sp31 */
const Sint32 pl11_own_09[] = {
	CG_FRAME(     5,          0,    0,    0,   815, 0x3020,  39,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   816,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   817,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   818,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   819,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   820,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   821,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   822,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   823,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    15,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   824,     -1,  39,    0,   3,     0,   0,     0,   0,    208,    16,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   825,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   826,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   827,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   828,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   829,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   829,     -1,  39,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 10: pl11_sp60 */
const Sint32 pl11_own_10[] = {
	CG_FRAME(     4,          0,    0,    0,   858, 0x3022,   9,    0,   0,     0,   0,     0, 149,    112,     0,      0,    0,     0 ),
	CG_FRAME(    60,          0,    1,    0,   859,     -1,   9,    0,   0,     0,   0,     0, 159,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   858,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_10_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   858,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_10_loop ),
};

/* own 37: pl11_sp62 (37 + atck_level) */
const Sint32 pl11_own_37[] = {
	CG_FRAME(     4,          0,    0,    0,   289, 0x1056,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,  56,    0,   0,     0,   0,     0,  28,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,  56,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   292,     -1,  56,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 11: pl11_sp63 */
const Sint32 pl11_own_11[] = {
	CG_FRAME(     8,          0,    0,    0,   293,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   294,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   227,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 12: pl11_sp63 (12 + atck_level) */
const Sint32 pl11_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   450, 0x3023,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   451, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,   1,   46,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503, 0x1020,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  28,   47,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  28,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   506,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465, 0x1021,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  29,   48,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   469,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   470,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   471,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   693,     -1,   1,   49,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694, 0x1021,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   695,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   519,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  30,   50,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   524,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   525,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   693,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694, 0x1021,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   695,     -1,   1,   51,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   519,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  30,   52,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   524,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   525,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   525,     -1,  31,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   450, 0x3023,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   451, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   452,     -1,   1,   46,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   450,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503, 0x1020,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   504,     -1,  28,   47,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   505,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   506,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   507,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   465, 0x1021,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  29,   48,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   468,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   469,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   470,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   471,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   693,     -1,   1,   49,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694, 0x1021,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   695,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   519,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  30,   50,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   524,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   525,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   693,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   694, 0x1021,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   695,     -1,   1,   51,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   696,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   697,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   698,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   699,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   519,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   520,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   521, 0x1021,  30,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   522,     -1,  30,   52,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   524,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   525,     -1,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   775,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   776, 0x1021,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   777,     -1,   1,   53,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   777,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 15: pl11_sp64 (15 + atck_level) */
const Sint32 pl11_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   860,     -1,   0,    0,   0,     0,   0,     0, 156,    112,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   861,     -1,   0,    0,   0,     0,   0,     0, 147,    112,    25,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   862, 0x102d,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   862, 0x3024,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   863,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   864,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   865,     -1,   0,    0,   0,     0,   0,     0, 154,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   866,     -1,   0,    0,   0,     0,   0,     0, 147,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   867,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   868,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    27,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   869, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   870, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   871,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   230, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_16[] = {
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   780, 0x102d,  14,    0,   0,     0,   0,     0,   0,    112,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   783,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   784, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   783,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   784, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(    48,          0,    0,    0,   783, 0x3024,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   784, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   783, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   784,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   785, 0x1053,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   786,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_17[] = {
	CG_FRAME(     6,          0,    0,    0,   860,     -1,   0,    0,   0,     0,   0,     0, 160,    112,    24,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   861,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   862, 0x102d,   0,    0,   0,     0,   0,     0, 160,    112,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   863, 0x300b,   0,    0,   0,     0,   0,     0,   0,    112,    26,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   872, 0x1330,   0,    0,   0,     0,   0,     0, 160,    112,    28,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   873,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    29,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   874,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    30,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -16,    0,   875,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    31,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   876,     -1,   0,    0,   0,     0,   0,     0, 160,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   877,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   878,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   879,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   880,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   881, 0x1053,   0,    0,   0,     0,   0,     0, 168,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   882,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   883,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   881, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   882,     -1,   0,    0,   0,     0,   0,     0, 160,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   883,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   881, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   882,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   883,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   881, 0x1053,   0,    0,   0,     0,   0,     0, 168,    112,    32,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   882,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   883, 0x3024,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   884,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   885,     -1,   0,    0,   0,     0,   0,     0, 160,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   886,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   887,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    34,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   888, 0x1053,   0,    0,   0,     0,   0,     0, 168,    112,    35,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   889,     -1,   0,    0,   0,     0,   0,     0,   0,    112,    32,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   890, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   890, 0x1053,   0,    0,   0,     0,   0,     0,   0,    112,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   891,     -1,   0,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   892,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   893,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   16,    0,   894,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   895,     -1,   0,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   896,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   896,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 18: pl11_sp40 (18 + atck_level) */
const Sint32 pl11_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   728, 0x301d,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   729, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   730, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   731,     -1,  61,   33,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   734,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   735,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   728, 0x301d,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   729, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   730, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   731,     -1,  61,   34,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   732,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   733,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   734,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   735,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 20: pl11_sp412 (20 + atck_level) */
const Sint32 pl11_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   728, 0x301e,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   729, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   736, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   737,     -1,  61,   35,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   740,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   741,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   728, 0x301e,  59,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   729, 0x133e,  59,    0,   0,     0,   0,     0,  24,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   736, 0x1021,  60,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   737,     -1,  61,   36,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   738,     -1,  61,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   739,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   740,     -1,  61,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   741,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 22: pl11_sp422 (22 + atck_level) */
const Sint32 pl11_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   742, 0x301f,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   743, 0x133a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   744, 0x1021,  63,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   745,     -1,  64,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   742, 0x301f,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   743, 0x133a,  62,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   744, 0x1021,  63,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   745,     -1,  64,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 24: pl11_sp432 (24 + atck_level) */
const Sint32 pl11_own_24[] = {
	CG_FRAME(     6,          0,    0,    0,   746, 0x1340,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   747,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   748,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 26: pl11_sp50 (26 + atck_level) */
const Sint32 pl11_own_26[] = {
	CG_FRAME(     3,          0,    0,    1,   728, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_26_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   249,     -1,  14,    0,   0,     0,   0,     0,  22,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250, 0x1336,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   252,     -1,  14,    0,   0,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253, 0x1337,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   254,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl11_own_26_loop ),
};

/* own 28: pl11_sp52 (28 + atck_level) */
const Sint32 pl11_own_28[] = {
	CG_FRAME(    10,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 30: pl11_sp52 (30 + atck_level) */
const Sint32 pl11_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,   775,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   776, 0x1021,  14,    0,   0,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,  14,   39,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   777,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   776,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   786,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 32: pl11_sp54 (32 + atck_level) */
const Sint32 pl11_own_32[] = {
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,  14,   40,   0,     0,   0,     0, 158,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   787,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   787,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   788,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   789,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   785,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   786,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 34: pl11_sp54 (34 + atck_level) */
const Sint32 pl11_own_34[] = {
	CG_FRAME(     5,          0,    0,    0,   778,     -1,  14,    0,   0,     0,   0,     0,   0,    112,    17,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   779, 0x1021,  14,    0,   0,     0,   0,     0,   0,    112,    18,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   780, 0x102d,  14,    0,   0,     0,   0,     0,   0,    112,    19,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   781,     -1,  14,    0,   0,     0,   0,     0, 158,    112,    20,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   782, 0x1334,  14,    0,   0,     0,   0,     0,   0,    112,    21,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   783, 0x301c,  14,    0,   0,     0,   0,     0,   0,    112,    22,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   784, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,    23,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   782, 0x1053,  14,    0,   0,     0,   0,     0, 158,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   783, 0x1053,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   784,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   785,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   786,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,  14,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 36: pl11_sp20 */
const Sint32 pl11_own_36[] = {
	CG_FRAME(     7,          0,    0,    0,   336,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   338,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   341,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   340,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   339,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 5: pl11_nage0 */
const Sint32 pl11_own_05[] = {
	CG_FRAME(     5,          0,    0,    0,   915,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   917,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   918,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   919, 0x300c,   1,    0,   3,     0,   0,     0,   0,    112,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   920,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   923,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl11_own_06[] = {
	CG_FRAME(     4,          0,    0,    2,   288,     -1,   0,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   244,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   245,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   246,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   246,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   247,     -1,   0,    0,   0,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   248,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   248,     -1,   0,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   915,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   916,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     2,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   917,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     3,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   918,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   919, 0x300c,   1,    0,   3,     0,   0,     0,   0,    112,     5,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   920,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     6,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   921,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   922,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   923,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   924,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl11_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl11_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl11_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   273,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   274,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 *const pl11_shot_tbl[] = {
	pl11_shot_00, pl11_shot_01, pl11_shot_02, pl11_shot_03, pl11_shot_04, pl11_shot_05,
	pl11_shot_06, 0,
};

const Sint32 pl11_shot_00[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl11_shot_00 ),
};

const Sint32 pl11_shot_01[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl11_shot_01 ),
};

const Sint32 pl11_shot_02[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl11_shot_02 ),
};

const Sint32 pl11_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl11_shot_04[] = {
	CG_FRAME(     2,          0,    0,    0,     0, 0x302b,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     3,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     4,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     5,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     6,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     7,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl11_shot_06[] = {
	CG_FRAME(     2,          0,    0,    0,     0, 0x302b,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     1,     -1,   1,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     3,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     4,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     5,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     6,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     7,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   2,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,     9,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl11_shot_05[] = {
	CG_FRAME(     4,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    17,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    19,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl11_shot_05 ),
};

const Sint32 *const pl11_ef_tbl[] = {
	pl11_ef_00, pl11_ef_00, pl11_ef_02, pl11_ef_03, pl11_ef_04, pl11_ef_05,
	pl11_ef_06, pl11_ef_07, pl11_ef_08, 0,
};

const Sint32 pl11_ef_00[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    23,     -1 ),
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
	CG_EF_FRAME(     2,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    41,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    42,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    43,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl11_ef_02[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    -1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    44,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    45,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    46,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    47,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    48,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    49,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    50,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    51,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    52,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    53,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    54,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    55,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    56,     -1 ),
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

const Sint32 pl11_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    57,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    58,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    59,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    60,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    61,     -1 ),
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
	CG_EF_FRAME(     1,          0,    0,    0,    78,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    79,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    80,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    81,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    82,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl11_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    99,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   100,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   101,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   110,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   111,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   112,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   113,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   114,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   115,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   116,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   117,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl11_ef_05[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   118,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   119,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   120,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   121,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   122,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   123,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   124,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   125,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   126,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   127,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   128,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   129,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   130,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   131,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   132,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   133,     -1 ),
	CG_NEXT( pl11_ef_05 ),
};

const Sint32 pl11_ef_06[] = {
	CG_EF_FRAME(     2,          0,    0,    0,    83,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    84,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    85,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    86,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,    87,     -1 ),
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
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,    98,     -1 ),
	CG_NEXT( pl11_ef_06 ),
};

const Sint32 pl11_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   134,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   135,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   136,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   137,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   138,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   139,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   140,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   141,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   142,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   143,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   144,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   145,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   146,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   147,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   148,     -1 ),
};

const Sint32 pl11_ef_08[] = {
	CG_EF_FRAME(     5,          0,    0,    0,   149,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   150,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   151,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   152,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   153,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   154,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   155,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   156,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   157,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   158,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   162,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   163,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   164,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};
