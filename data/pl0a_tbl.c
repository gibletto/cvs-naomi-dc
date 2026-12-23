/* M. Bison (fighter 10): the animations, PL0A_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl0a_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl0a_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl0a.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl0a_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl0a_shot_NN, pl0a_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl0a_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl0a_hit.c)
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

extern const Sint32 pl0a_nml_00[], pl0a_nml_01[], pl0a_nml_02[], pl0a_nml_03[], pl0a_nml_04[], pl0a_nml_05[],
	pl0a_nml_06[], pl0a_nml_06_loop[], pl0a_nml_07[], pl0a_nml_08[], pl0a_nml_09[], pl0a_nml_09_loop[],
	pl0a_nml_10[], pl0a_nml_11[], pl0a_nml_12[], pl0a_nml_12_loop[], pl0a_nml_13[], pl0a_nml_14[],
	pl0a_nml_15[], pl0a_nml_15_loop[], pl0a_nml_16[], pl0a_nml_16_loop[], pl0a_nml_17[], pl0a_nml_17_loop[],
	pl0a_unused_00[], pl0a_nml_18[], pl0a_nml_51[], pl0a_nml_21[], pl0a_nml_22[], pl0a_nml_23[],
	pl0a_nml_23_loop[], pl0a_nml_24[], pl0a_nml_25[], pl0a_nml_26[], pl0a_nml_26_loop[], pl0a_nml_32[],
	pl0a_nml_34[], pl0a_nml_37[], pl0a_nml_33[], pl0a_nml_35[], pl0a_nml_30[], pl0a_nml_30_loop[],
	pl0a_nml_36[], pl0a_nml_68[], pl0a_nml_65[], pl0a_nml_66[], pl0a_nml_44[], pl0a_nml_45[], pl0a_nml_67[],
	pl0a_nml_46[], pl0a_own_37[], pl0a_nml_42[], pl0a_unused_01[], pl0a_nml_39[], pl0a_nml_64[],
	pl0a_nml_64_loop[], pl0a_nml_40[], pl0a_dm_00[], pl0a_dm_01[], pl0a_dm_01_loop[], pl0a_dm_02[],
	pl0a_dm_02_loop[], pl0a_dm_03[], pl0a_dm_03_loop[], pl0a_dm_04[], pl0a_dm_04_loop[], pl0a_dm_05[],
	pl0a_dm_05_loop[], pl0a_dm_06[], pl0a_dm_06_loop[], pl0a_dm_07[], pl0a_dm_07_loop[], pl0a_dm_08[],
	pl0a_dm_08_loop[], pl0a_dm_09[], pl0a_dm_09_loop[], pl0a_dm_34[], pl0a_dm_19[], pl0a_dm_19_loop[],
	pl0a_dm_20[], pl0a_dm_21[], pl0a_dm_22[], pl0a_dm_27[], pl0a_dm_32[], pl0a_dm_33[], pl0a_dm_33_loop[],
	pl0a_nml_52[], pl0a_dm_44[], pl0a_dm_23[], pl0a_dm_46[], pl0a_dm_36[], pl0a_dm_37[], pl0a_dm_39[],
	pl0a_dm_41[], pl0a_dm_42[], pl0a_dm_24[], pl0a_dm_26[], pl0a_dm_26_loop[], pl0a_dm_25[], pl0a_dm_25_loop[],
	pl0a_dm_47[], pl0a_dm_47_loop[], pl0a_dm_48[], pl0a_dm_48_loop[], pl0a_atck_00[], pl0a_atck_01[],
	pl0a_atck_02[], pl0a_atck_03[], pl0a_atck_04[], pl0a_atck_05[], pl0a_atck_06[], pl0a_atck_07[],
	pl0a_atck_08[], pl0a_atck_09[], pl0a_atck_10[], pl0a_atck_11[], pl0a_atck_12[], pl0a_atck_13[],
	pl0a_atck_14[], pl0a_atck_15[], pl0a_atck_16[], pl0a_atck_21[], pl0a_atck_17[], pl0a_atck_17_loop[],
	pl0a_atck_20[], pl0a_atck_18[], pl0a_atck_19[], pl0a_nml_54[], pl0a_nml_56[], pl0a_nml_55[], pl0a_own_00[],
	pl0a_own_01[], pl0a_own_38[], pl0a_own_38_loop[], pl0a_own_39[], pl0a_own_39_loop[], pl0a_own_40[],
	pl0a_own_27[], pl0a_own_29[], pl0a_own_30[], pl0a_own_31[], pl0a_unused_02[], pl0a_own_32[], pl0a_own_41[],
	pl0a_own_48[], pl0a_own_33[], pl0a_own_33_loop[], pl0a_nml_58[], pl0a_own_26[], pl0a_own_26_loop[],
	pl0a_own_28[], pl0a_own_28_loop[], pl0a_own_35[], pl0a_own_36[], pl0a_own_43[], pl0a_own_18[],
	pl0a_own_19[], pl0a_own_20[], pl0a_own_21[], pl0a_own_22[], pl0a_own_23[], pl0a_own_45[], pl0a_own_24[],
	pl0a_own_46[], pl0a_own_47[], pl0a_own_02[], pl0a_own_02_loop[], pl0a_own_03[], pl0a_own_03_loop[],
	pl0a_own_11[], pl0a_own_11_loop[], pl0a_own_12[], pl0a_own_13[], pl0a_own_14[], pl0a_own_15[],
	pl0a_own_15_loop[], pl0a_own_16[], pl0a_own_17[], pl0a_own_04[], pl0a_own_04_loop[], pl0a_own_05[],
	pl0a_own_05_loop[], pl0a_own_06[], pl0a_own_06_loop[], pl0a_own_07[], pl0a_own_07_loop[], pl0a_own_08[],
	pl0a_own_08_loop[], pl0a_own_09[], pl0a_own_09_loop[], pl0a_own_10[], pl0a_shot_00[], pl0a_ef_00[],
	pl0a_ef_02[], pl0a_ef_03[], pl0a_ef_04[], pl0a_ef_57[], pl0a_ef_05[], pl0a_ef_06[], pl0a_ef_07[],
	pl0a_ef_08[], pl0a_ef_09[], pl0a_ef_10[], pl0a_ef_11[], pl0a_ef_12[], pl0a_ef_58[], pl0a_ef_13[],
	pl0a_ef_14[], pl0a_ef_15[], pl0a_ef_16[], pl0a_ef_17[], pl0a_ef_18[], pl0a_ef_19[], pl0a_ef_20[],
	pl0a_ef_21[], pl0a_ef_22[], pl0a_ef_23[], pl0a_ef_24[], pl0a_ef_25[], pl0a_ef_26[], pl0a_ef_27[],
	pl0a_ef_28[], pl0a_ef_29[], pl0a_ef_30[], pl0a_ef_31[], pl0a_ef_32[], pl0a_ef_33[], pl0a_ef_34[],
	pl0a_ef_35[], pl0a_ef_36[], pl0a_ef_37[], pl0a_ef_38[], pl0a_ef_39[], pl0a_ef_40[], pl0a_ef_41[],
	pl0a_ef_42[], pl0a_ef_43[], pl0a_ef_44[], pl0a_ef_45[], pl0a_ef_46[], pl0a_ef_47[], pl0a_ef_48[],
	pl0a_ef_49[], pl0a_ef_50[], pl0a_ef_51[], pl0a_ef_52[], pl0a_ef_53[], pl0a_ef_54[], pl0a_ef_55[],
	pl0a_unused_03[], pl0a_ef_56[];
extern const Sint32 *const pl0a_unk_04[], *const pl0a_nml_tbl[], *const pl0a_own_tbl[], *const pl0a_atck_tbl[],
	*const pl0a_dm_tbl[], *const pl0a_ef_tbl[], *const pl0a_shot_tbl[];
extern const Sint32 *const *const pl0a_grp_tbl[];
extern const void *const pl0a_char_head[];

const void *const pl0a_char_head[] = {
	pl0a_grp_tbl, pl0a_unk_04, pl0a_shot_tbl, pl0a_ef_tbl,
};

const Sint32 *const pl0a_unk_04[] = {
	pl0a_own_00, pl0a_own_01, pl0a_nml_58, pl0a_nml_54, pl0a_nml_56, pl0a_own_00,
	pl0a_own_00, pl0a_own_12, pl0a_own_13, pl0a_own_14, 0,
};

const Sint32 *const *const pl0a_grp_tbl[] = {
	pl0a_nml_tbl, pl0a_dm_tbl, pl0a_own_tbl, pl0a_atck_tbl, pl0a_nml_tbl, pl0a_dm_tbl,
	pl0a_own_tbl, pl0a_atck_tbl, pl0a_nml_tbl, pl0a_dm_tbl, pl0a_own_tbl, pl0a_atck_tbl,
};

const Sint32 *const pl0a_nml_tbl[] = {
	pl0a_nml_00, pl0a_nml_01, pl0a_nml_02, pl0a_nml_03, pl0a_nml_04, pl0a_nml_05,
	pl0a_nml_06, pl0a_nml_07, pl0a_nml_08, pl0a_nml_09, pl0a_nml_10, pl0a_nml_11,
	pl0a_nml_12, pl0a_nml_13, pl0a_nml_14, pl0a_nml_15, pl0a_nml_16, pl0a_nml_17,
	pl0a_nml_18, pl0a_nml_18, pl0a_nml_18, pl0a_nml_21, pl0a_nml_22, pl0a_nml_23,
	pl0a_nml_24, pl0a_nml_25, pl0a_nml_26, pl0a_nml_00, pl0a_nml_00, pl0a_nml_00,
	pl0a_nml_30, pl0a_nml_30, pl0a_nml_32, pl0a_nml_33, pl0a_nml_34, pl0a_nml_35,
	pl0a_nml_36, pl0a_nml_37, pl0a_nml_34, pl0a_nml_39, pl0a_nml_40, pl0a_nml_02,
	pl0a_nml_42, pl0a_nml_42, pl0a_nml_44, pl0a_nml_45, pl0a_nml_46, pl0a_nml_44,
	pl0a_nml_45, pl0a_nml_46, pl0a_nml_00, pl0a_nml_51, pl0a_nml_52, pl0a_nml_52,
	pl0a_nml_54, pl0a_nml_55, pl0a_nml_56, pl0a_nml_56, pl0a_nml_58, pl0a_nml_58,
	pl0a_nml_00, pl0a_nml_00, pl0a_nml_00, pl0a_nml_00, pl0a_nml_64, pl0a_nml_65,
	pl0a_nml_66, pl0a_nml_67, pl0a_nml_68, 0,
};

const Sint32 *const pl0a_own_tbl[] = {
	pl0a_own_00, pl0a_own_01, pl0a_own_02, pl0a_own_03, pl0a_own_04, pl0a_own_05,
	pl0a_own_06, pl0a_own_07, pl0a_own_08, pl0a_own_09, pl0a_own_10, pl0a_own_11,
	pl0a_own_12, pl0a_own_13, pl0a_own_14, pl0a_own_15, pl0a_own_16, pl0a_own_17,
	pl0a_own_18, pl0a_own_19, pl0a_own_20, pl0a_own_21, pl0a_own_22, pl0a_own_23,
	pl0a_own_24, pl0a_own_24, pl0a_own_26, pl0a_own_27, pl0a_own_28, pl0a_own_29,
	pl0a_own_30, pl0a_own_31, pl0a_own_32, pl0a_own_33, pl0a_own_33, pl0a_own_35,
	pl0a_own_36, pl0a_own_37, pl0a_own_38, pl0a_own_39, pl0a_own_40, pl0a_own_41,
	pl0a_own_41, pl0a_own_43, pl0a_own_43, pl0a_own_45, pl0a_own_46, pl0a_own_47,
	pl0a_own_48, pl0a_own_48, 0,
};

const Sint32 *const pl0a_atck_tbl[] = {
	pl0a_atck_00, pl0a_atck_01, pl0a_atck_02, pl0a_atck_03, pl0a_atck_04, pl0a_atck_05,
	pl0a_atck_06, pl0a_atck_07, pl0a_atck_08, pl0a_atck_09, pl0a_atck_10, pl0a_atck_11,
	pl0a_atck_12, pl0a_atck_13, pl0a_atck_14, pl0a_atck_15, pl0a_atck_16, pl0a_atck_17,
	pl0a_atck_18, pl0a_atck_19, pl0a_atck_20, pl0a_atck_21, 0,
};

const Sint32 *const pl0a_dm_tbl[] = {
	pl0a_dm_00, pl0a_dm_01, pl0a_dm_02, pl0a_dm_03, pl0a_dm_04, pl0a_dm_05,
	pl0a_dm_06, pl0a_dm_07, pl0a_dm_08, pl0a_dm_09, pl0a_nml_21, pl0a_nml_22,
	pl0a_nml_23, pl0a_nml_24, pl0a_nml_25, pl0a_nml_26, pl0a_nml_00, pl0a_nml_00,
	pl0a_nml_00, pl0a_dm_19, pl0a_dm_20, pl0a_dm_21, pl0a_dm_22, pl0a_dm_23,
	pl0a_dm_24, pl0a_dm_25, pl0a_dm_26, pl0a_dm_27, pl0a_dm_19, pl0a_dm_21,
	pl0a_nml_30, pl0a_nml_30, pl0a_dm_32, pl0a_dm_33, pl0a_dm_34, pl0a_nml_00,
	pl0a_dm_36, pl0a_dm_37, pl0a_dm_37, pl0a_dm_39, pl0a_dm_39, pl0a_dm_41,
	pl0a_dm_42, pl0a_nml_52, pl0a_dm_44, pl0a_nml_00, pl0a_dm_46, pl0a_dm_47,
	pl0a_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl0a_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0a_nml_00[] = {
	CG_FRAME(     9,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     9, FRAME_LOOP,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0a_nml_01[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    72,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0a_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0,  52,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,  17,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl0a_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0, 115,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,  80,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    77,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    76,     -1,   1,    0,   3,     0,   0,     0, 127,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    73,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0a_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    72,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0a_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    92,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    72,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0a_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    96,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    97,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    68,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0a_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    99,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   100,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    72,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0a_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_16_loop ),
};

/* nml 17: pl0a_sp0b7, pl_mv031, pl_mv033 */
const Sint32 pl0a_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_17_loop ),
};

const Sint32 pl0a_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	0x0000070c,
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039; nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0a_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    81,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    84,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    85,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    86,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    88,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl0a_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    89,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0a_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0a_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0a_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0a_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0a_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0a_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   109,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   108,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_26_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0a_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   112,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl0a_catch2; nml 38: pl0a_roll1, pl_dash_ism1 */
const Sint32 pl0a_nml_34[] = {
	CG_FRAME(     1,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl0a_nml_37[] = {
	CG_FRAME(     6,          0,    0,    0,   114,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   115, 0x1336,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   116,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   117,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   118, 0x1337,  14,    0,   3,     0,   0,     0,   1,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   119,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0a_nml_33[] = {
	CG_FRAME(     3,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl0a_catch2 */
const Sint32 pl0a_nml_35[] = {
	CG_FRAME(     8,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl0a_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   141,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   142,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   143,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   144,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   145,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   146,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   147,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   148,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   149,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   150,     -1,  12,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   151,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_30_loop ),
};

/* nml 36: ty00_app00 */
const Sint32 pl0a_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   190,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_36 ),
};

/* nml 68: ty00_app02 */
const Sint32 pl0a_nml_68[] = {
	CG_FRAME(     4,          0,    0,    0,   191,     -1,   0,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   195, 0x1055,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,   0,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   197,     -1,   0,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   198,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   198,     -1,   0,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 65: ty01_app00 */
const Sint32 pl0a_nml_65[] = {
	CG_FRAME(     6,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_65 ),
};

/* nml 66: ty01_app02 */
const Sint32 pl0a_nml_66[] = {
	CG_FRAME(     3,          0,    0,    0,   238, 0x102c,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   241, 0x1055,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203, 0x3014,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   200,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   201,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   203, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 67: ty02_app00 */
const Sint32 pl0a_nml_67[] = {
	CG_FRAME(     8,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_67 ),
};

const Sint32 pl0a_nml_46[] = {
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   208, 0x3013,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   213,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(    96,          0,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   214,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 37: pl0a_sp020 */
const Sint32 pl0a_own_37[] = {
	CG_FRAME(     5,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162, 0x3011,   1,    0,   3,     0,   0,     0, 147,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0a_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl0a_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,    128,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_unused_01 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0a_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_64[] = {
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0a_nml_64_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_64_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0a_nml_40[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

const Sint32 pl0a_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   449,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   450,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   451,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   452,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   489,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   490,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   491,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   492,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   473,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   476,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   461,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   462,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   463,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_00 ),
};

const Sint32 pl0a_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   448,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_01_loop ),
};

const Sint32 pl0a_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   450,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   449,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl0a_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   450,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   451,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   450,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   449,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0a_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   448,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_03_loop ),
};

const Sint32 pl0a_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   452,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_04_loop ),
};

const Sint32 pl0a_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   454,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   453,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   452,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0a_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   454,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   455,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   454,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0a_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   452,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0a_dm_06_loop ),
};

const Sint32 pl0a_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  24,    0,   3,     0,   0,     0,   0,     20,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,  25,    0,   3,     0,   0,     0,   0,     20,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1,  24,    0,   3,     0,   0,     0,   0,     20,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_07_loop ),
};

const Sint32 pl0a_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  25,    0,   3,     0,   0,     0,   0,     20,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   459,     -1,  26,    0,   3,     0,   0,     0,   0,     20,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   458,     -1,  25,    0,   3,     0,   0,     0,   0,     20,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1,  24,    0,   3,     0,   0,     0,   0,     20,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_08_loop ),
};

const Sint32 pl0a_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   459,     -1,  26,    0,   3,     0,   0,     0,   0,     20,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   460,     -1,  27,    0,   3,     0,   0,     0,   0,     20,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   459,     -1,  26,    0,   3,     0,   0,     0,   0,     20,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   458,     -1,  25,    0,   3,     0,   0,     0,   0,     20,     0,      9,    0,     0 ),
};

const Sint32 pl0a_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   457,     -1,  24,    0,   3,     0,   0,     0,   0,     20,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_09_loop ),
};

const Sint32 pl0a_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   454,     -1,  23,    0,   3,     0,   0,     0,   0,     20,     0,      6,    0,     0 ),
};

const Sint32 pl0a_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     14,    0,     0 ),
};

const Sint32 pl0a_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     15,    0,     0 ),
	CG_NEXT( pl0a_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0a_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   472,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,      8,    0,     0 ),
	CG_NEXT( pl0a_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0a_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   474,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0a_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   476,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0a_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   478,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl0a_dm_27 ),
};

const Sint32 pl0a_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   456,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   454,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0a_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl0a_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl0a_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   107,     -1,   1,    0,  22,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   154,     -1,   1,    0,  22,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   153,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl0a_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   109,     -1,   2,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   158,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   157,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   158,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   159,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   160,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_46[] = {
	CG_FRAME(     6,          0,    0,    0,   461,     -1,   8,    0,   3,     0,   0,    -1, 160,     20,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   462,     -1,   8,    0,   3,     0,   0,    -1,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   463,     -1,   8,    0,   3,     0,   0,    -1,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   477,     -1,   8,    0,   3,     0,   0,    -1,   0,     20,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl0a_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     13,    0,     0 ),
};

const Sint32 pl0a_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     14,    0,     0 ),
};

const Sint32 pl0a_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     15,    0,     0 ),
};

const Sint32 pl0a_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     16,    0,     0 ),
};

const Sint32 pl0a_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   471,     -1,   4,    0,   3,     0,   0,     0,   0,     20,     0,     17,    0,     0 ),
	CG_NEXT( pl0a_dm_42 ),
};

const Sint32 pl0a_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    89,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0a_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_26_loop[] = {
	CG_FRAME(    16,          0,    0,    0,   484,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   485,     -1,   1,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_26_loop ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0a_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0a_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   496, 0x1340,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   497,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   498,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   499,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   500,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   501,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   502,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   503,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,   6,    0,   3,     0,   0,     0, 147,     20,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,   6,    0,   3,     0,   0,     0, 155,     20,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     20,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0a_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0, 148,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   494,     -1,   6,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   495,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   496, 0x1340,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   497,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   498,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   499,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   500,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   501,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   502,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   503,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   475, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0a_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   478,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_dm_48_loop ),
};

const Sint32 pl0a_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   254, 0x1120,  40,    0,   0,     0,   0,     0, 148,    136,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   255, 0x3028,  40,    1,   4,     0,   0,     0, 157,    136,     0,      0,    3,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   255, 0x3028,  40,    1,   0,     0,   0,     0,   0,    136,     0,      0,    4,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   256,     -1,  40,    0,   0,     0,   0,     0,   0,    136,     0,      0,   57,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   257,     -1,  40,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   257,     -1,  40,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   274, 0x1120,  38,    0,   0,     0,   0,     0, 148,    136,     0,      0,   10,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   275, 0x3028,  39,    2,   4,     0,   0,     0, 157,    136,     0,      0,   11,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   275, 0x3028,  39,    2,   0,     0,   0,     0,   0,    136,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   276,     -1,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,   58,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   277,     -1,  38,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   277,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   258, 0x3028,   1,    0,   0,     0,   0,     0, 148,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259, 0x1221,  28,    0,   0,     0,   0,     0, 157,    136,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,  28,    3,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  29,   36,   4,     0,   0,     0,   0,    136,     0,      0,    7,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,  29,   36,   4,     0,   0,     0,   0,    136,     0,      0,    8,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,  29,   36,   0,     0,   0,     0,   0,    136,     0,      0,    9,     0 ),
	CG_FRAME(    12,          0,    0,    0,   263,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,   37,     0 ),
	CG_FRAME(     8,          0,    0,    0,   264,     -1,  28,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0, 148,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279, 0x3028,  30,    0,   0,     0,   0,     0, 157,    136,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280, 0x1221,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    6,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  31,    4,   4,     0,   0,     0,   0,    136,     0,      0,   13,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  31,    4,   4,     0,   0,     0,   0,    136,     0,      0,   14,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,  31,    4,   0,     0,   0,     0,   0,    136,     0,      0,   36,     0 ),
	CG_FRAME(    12,          0,    0,    0,   283,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,   37,     0 ),
	CG_FRAME(     8,          0,    0,    0,   284,     -1,  30,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  32,    0,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266, 0x1123,  32,    0,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   267,     -1,  32,    5,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   268,     -1,  32,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   269,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   296,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   289,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,    94,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  32,    0,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266, 0x1123,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   286,     -1,  33,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   287,     -1,  33,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   288,     -1,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   296,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   289,     -1,  32,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,    94,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   289,     -1,  34,    0,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270, 0x1224,  34,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271,     -1,  35,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   272,     -1,  35,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  34,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   289,     -1,  36,    0,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  36,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,  36,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   292, 0x1224,  36,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   293,     -1,  37,    8,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   294,     -1,  37,    8,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   295,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   296,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   289,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_08[] = {
	CG_FRAME(     2,          0,    0,    0,   297, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,   15,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   298, 0x3028,   2,    9,   4,     0,   0,     0,   0,    160,     0,      0,   16,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   298,     -1,   2,    9,   0,     0,   0,     0,   0,    160,     0,      0,   17,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   299,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,   38,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   300,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   300,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   301,     -1,  41,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   302,     -1,  41,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303, 0x3028,  41,    0,   0,     0,   0,     0,   0,    160,     0,      0,   18,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304, 0x1221,  42,    0,   0,     0,   0,     0, 157,    160,     0,      0,   19,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  43,   10,   4,     0,   0,     0,   0,    160,     0,      0,   20,     0 ),
	CG_FRAME(     6,          0,    0,    0,   306,     -1,  43,   10,   0,     0,   0,     0,   0,    160,     0,      0,   21,     0 ),
	CG_FRAME(    10,          0,    0,    0,   307,     -1,  44,    0,   3,     0,   0,     0,   0,    160,     0,      0,   22,     0 ),
	CG_FRAME(     8,          0,    0,    0,   308,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   309,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_10[] = {
	CG_FRAME(     1,          0,    0,    0,   310,     -1,  45,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311, 0x1123,  45,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,  45,   11,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   313,     -1,  45,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   315,     -1,  45,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl0a_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,    92,     -1,   1,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317, 0x1224,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   318, 0x1330,  46,   12,   0,     0,   0,     0, 157,      2,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   319,     -1,  46,    0,   3,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl0a_jatck_set */
const Sint32 pl0a_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x3028,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322, 0x1120,   3,   13,   4,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(    20,          0,    0,    0,   323,     -1,   3,   13,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   320,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* atck 13: pl0a_jatck_set */
const Sint32 pl0a_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   325,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x3028,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327, 0x1221,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  47,   14,   4,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     8,          0,    0,    0,   329,     -1,  47,   14,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   330,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* atck 14: pl0a_jatck_set */
const Sint32 pl0a_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   331,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332, 0x1123,  48,   15,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   333,     -1,  48,   15,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   331,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* atck 15: pl0a_jatck_set */
const Sint32 pl0a_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1224,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  49,   16,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   338,     -1,  49,   16,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339,     -1,  49,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 16: pl0a_jatck_set */
const Sint32 pl0a_atck_16[] = {
	CG_FRAME(     1,          0,    0,    0,   340,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341, 0x3028,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1120,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  50,   17,   4,     0,   0,     0,   0,    136,     0,      0,   31,     0 ),
	CG_FRAME(    20,          0,    0,    0,   344,     -1,  50,   17,   0,     0,   0,     0,   0,    136,     0,      0,   31,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   340,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* atck 21: pl0a_jatck_set */
const Sint32 pl0a_atck_21[] = {
	CG_FRAME(     1,          0,    0,    0,   340,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341, 0x3028,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1120,  50,    0,   0,     0,   0,     0,   0,    136,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  50,   80,   4,     0,   0,     0,   0,    136,     0,      0,   31,     0 ),
	CG_FRAME(    10,          0,    0,    0,   344,     -1,  50,   80,   0,     0,   0,     0,   0,    136,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   345,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   346,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 17: pl0a_jatck00 */
const Sint32 pl0a_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   326, 0x3028,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   327, 0x1221,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,   26,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  47,   18,   4,     0,   0,     0,   0,    136,     0,      0,   27,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329,     -1,  47,   18,   0,     0,   0,     0,   0,    136,     0,      0,   28,     0 ),
};

const Sint32 pl0a_atck_17_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   330,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_atck_17_loop ),
};

/* atck 20: pl0a_jatck_set */
const Sint32 pl0a_atck_20[] = {
	CG_FRAME(     2,          0,    0,    1,   320, 0x3028,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   321, 0x1221,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,   23,     0 ),
	CG_FRAME(     2,          0,    0,    1,   322,     -1,  47,   19,   4,     0,   0,     0,   0,    136,     0,      0,   24,     0 ),
	CG_FRAME(     6,          0,    0,    1,   323,     -1,  47,   19,   0,     0,   0,     0,   0,    136,     0,      0,   25,     0 ),
	CG_FRAME(     5,          0,    0,    0,   324,     -1,  47,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* atck 18: pl0a_jatck_set */
const Sint32 pl0a_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   348, 0x1123,   3,   20,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   349,     -1,   3,   20,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   347,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* atck 19: pl0a_jatck_set */
const Sint32 pl0a_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351, 0x1224,   3,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,  51,   21,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   353,     -1,  51,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   354,     -1,  51,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0a_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0, 148,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0, 157,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0a_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl0a_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0, 148,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430,     -1,   1,    0,   3,     0,   0,     0, 157,    188,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   431,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     2,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     2,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   432,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     3,      0,    0,     0 ),
};

/* own 0: pl0a_nage_int */
const Sint32 pl0a_own_00[] = {
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   0,    0,   3,     0,   0,     0, 148,    188,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   421,     -1,   0,    0,   3,     0,   0,     0, 157,    188,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   422, 0x300d,   0,    0,   3,     0,   0,     0, 159,    188,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   423,     -1,   0,    0,   3,     0,   0,     0,   0,    188,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   424,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   425,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   426,     -1,   0,    0,  16,     0,   0,     0, 155,    188,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,   1,    0,  16,     0,   0,     0,   0,    188,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   428,     -1,   1,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   429,     -1,   1,    0,  16,     0,   0,     0, 144,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   429,     -1,   1,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 1: pl0a_nage_int */
const Sint32 pl0a_own_01[] = {
	CG_FRAME(     4,          0,    0,    0,   125,     -1,   0,    0,   3,     0,   0,     0, 148,    188,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   430,     -1,   0,    0,  16,     0,   0,     0, 157,    188,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   431,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     7,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   432, 0x300c,   0,    0,  16,     0,   0,     0,   0,    188,     8,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    4,   433,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   434,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     9,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,   0,    0,  16,     0,   0,     0, 127,    188,    10,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    8,   437,     -1,   0,    0,  16,     0,   0,     0,   0,    188,    11,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,   0,    0,  16,     0,   0,     0,   0,    188,    12,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,   0,    0,  16,     0,   0,     0,   0,    188,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   440,     -1,   0,    0,  16,     0,   0,     0,   0,    188,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   441, 0x1024,   0,    0,  16,     0,   0,     0,   0,    188,    13,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   442, 0x300b,   0,    0,  16,     0,   0,     0,   0,    188,    14,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   443,     -1,   0,    0,  16,     0,   0,     0,   0,    188,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,   0,    0,  16,     0,   0,     0, 144,    188,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   445,     -1,   0,    0,  16,     0,   0,     0,  25,    188,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,    92,     -1,   0,    0,  16,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,    94,     -1,   0,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 38: pl0a_sp050 (38 + atck_level) */
const Sint32 pl0a_own_38[] = {
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x301c,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   388, 0x302c,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_38_loop[] = {
	CG_FRAME(     3,          0,    1,    0,   389,     -1,  66,   45,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   390,     -1,  66,   45,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   391,     -1,  66,   45,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   392,     -1,  66,   45,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   389,     -1,  66,   46,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   390,     -1,  66,   46,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   391,     -1,  66,   46,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   392,     -1,  66,   46,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_38_loop ),
};

const Sint32 pl0a_own_39[] = {
	CG_FRAME(     1,          0,    0,    0,   106,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   386,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387, 0x301c,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   388, 0x302c,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_39_loop[] = {
	CG_FRAME(     3,          0,    1,    0,   389,     -1,  66,   71,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   390,     -1,  66,   71,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   391,     -1,  66,   71,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   392,     -1,  66,   71,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   389,     -1,  66,   72,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   390,     -1,  66,   72,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   391,     -1,  66,   72,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    1,    0,   392,     -1,  66,   72,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_39_loop ),
};

/* own 40: pl0a_sp052 */
const Sint32 pl0a_own_40[] = {
	CG_FRAME(     6,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    92,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 27: ty02_app04, pl0a_sp071, pl0a_sp081 */
const Sint32 pl0a_own_27[] = {
	CG_FRAME(     6,          0,    0,    0,    89, 0x3019,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    88,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    86,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    85,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 29: pl0a_sp082 (29 + atck_level) */
const Sint32 pl0a_own_29[] = {
	CG_FRAME(     1,          0,    0,    0,    85,     -1,  64,   37,   4,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   369, 0x301b,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_30[] = {
	CG_FRAME(     1,          0,    0,    0,    85,     -1,  64,   38,   4,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   369, 0x301b,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 31: pl0a_sp083 */
const Sint32 pl0a_own_31[] = {
	CG_FRAME(     2,          0,    0,    0,   369, 0x301b,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   371,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373, 0x133d,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   373,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
};

/* own 32: pl0a_sp084 */
const Sint32 pl0a_own_32[] = {
	CG_FRAME(     4,          0,    0,    1,   479,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   480,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   481,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   482,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_51 ),
};

/* own 41: pl0a_sp085; own 42: pl0a_sp085 */
const Sint32 pl0a_own_41[] = {
	CG_FRAME(     1,          0,    0,    0,   340, 0x3010,   3,    0,   2,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   341, 0x3028,  50,    0,   2,    16,   0,     0,   0,    164,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1021,  50,    0,   2,    16,   0,     0,   0,    164,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  50,   39,   4,    16,   0,     0,   0,    164,     0,      0,   31,     0 ),
	CG_FRAME(    16,          0,    0,    0,   344,     -1,  50,   39,   2,    16,   0,     0,   0,    164,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   345,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   346,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
};

/* own 48: pl0a_sp072; own 49: pl0a_sp072 */
const Sint32 pl0a_own_48[] = {
	CG_FRAME(     4,          0,    0,    1,   373, 0x1024,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   479, 0x301a,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   480,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   482,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,   3,    0,   2,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341, 0x3028,  50,    0,   2,    16,   0,     0,   0,    164,     0,      0,   29,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342, 0x1021,  50,    0,   2,    16,   0,     0,   0,    164,     0,      0,   30,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  50,   78,   4,    16,   0,     0,   0,    164,     0,      0,   31,     0 ),
	CG_FRAME(    16,          0,    0,    0,   344,     -1,  50,   78,   2,    16,   0,     0,   0,    164,     0,      0,   32,     0 ),
	CG_FRAME(     5,          0,    0,    0,   345,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   346,     -1,   3,    0,   3,    16,   0,     0,   0,    164,     0,      0,    0,     0 ),
};

/* own 33: pl0a_sp072; own 34: pl0a_sp072 */
const Sint32 pl0a_own_33[] = {
	CG_FRAME(     8,          0,    0,    1,   373, 0x1024,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   479, 0x301a,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   480,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   380,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   381, 0x3028,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,   33,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,   34,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  65,   47,   4,     0,   0,     0,   0,    188,     0,      0,   35,     0 ),
	CG_FRAME(     8,          0,    0,    0,   383,     -1,  65,   47,   2,     0,   0,     0,   0,    188,     0,      0,   40,     0 ),
	CG_FRAME(     4,          0,    0,    0,   480,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   481,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_33_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_33_loop ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl0a_nml_58[] = {
	CG_FRAME(    12,          0,    0,    2,   325,     -1,   3,    0,   0,     0,   0,     0,   0,    188,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    188,     6,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    188,     6,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    85,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 26: ty02_app03, pl0a_sp070, pl0a_sp080 */
const Sint32 pl0a_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_26_loop ),
};

/* own 28: ty02_app05, pl0a_sp072, pl0a_sp073, pl0a_sp082, pl0a_sp083, pl0a_sp085, pl0a_sp086 */
const Sint32 pl0a_own_28[] = {
	CG_FRAME(    10,          0,    0,    0,    92,     -1,   1,    0,   2,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_28_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   2,     0,   0,     0,   0,     68,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_28_loop ),
};

/* own 35: pl0a_sp000 (35 + atck_level) */
const Sint32 pl0a_own_35[] = {
	CG_FRAME(     3,          0,    0,    0,   374, 0x3018,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   41,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   42,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   374, 0x3018,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   43,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   44,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 43: pl0a_sp002 (43 + atck_level) */
const Sint32 pl0a_own_43[] = {
	CG_FRAME(    10,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 18: pl0a_sp060 (18 + atck_level) */
const Sint32 pl0a_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   374, 0x301d,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   49,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   50,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   374, 0x301d,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   53,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   54,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   374, 0x301d,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   375, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   58,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   59,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 21: pl0a_sp064 (21 + atck_level) */
const Sint32 pl0a_own_21[] = {
	CG_FRAME(     4,          0,    0,    1,   379,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   374, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   51,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   52,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_22[] = {
	CG_FRAME(     4,          0,    0,    1,   379,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   374, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   55,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   56,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_23[] = {
	CG_FRAME(     4,          0,    0,    1,   379,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   374, 0x301a,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375, 0x133d,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   376,     -1,  61,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   377, 0x1024,  62,   60,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   378, 0x1024,  63,   61,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 45: pl0a_sp065 */
const Sint32 pl0a_own_45[] = {
	CG_FRAME(    20,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 24: pl0a_sp065 */
const Sint32 pl0a_own_24[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,   2,     0,   0,     0,   0,    140,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316,     -1,   1,    0,   2,     0,   0,     0,   0,    140,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   1,    0,   2,     0,   0,     0,   0,    140,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    2,   318, 0x1330,  46,   57,   2,     0,   0,     0, 126,    140,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   319,     -1,  46,    0,   3,     0,   0,     0, 126,    140,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    140,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,    72,     -1,   1,    0,   3,     0,   0,     0,   0,    140,     0,      0,    0,     0 ),
};

/* own 46: pl0a_sp065 */
const Sint32 pl0a_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405, 0x133d,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406, 0x3010,   3,   62,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x1023,  67,   63,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413, 0x1023,  68,   64,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,  68,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415, 0x1024,   3,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   416, 0x3006,  69,   65,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   417,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   418,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   419,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   420,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 47: pl0a_sp069 */
const Sint32 pl0a_own_47[] = {
	CG_FRAME(     5,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 2: pl0a_sp090 (2 + atck_level) */
const Sint32 pl0a_own_02[] = {
	CG_FRAME(     1,          0,    0,    0,   393,     -1,   1,    0,   2,     0,   0,     0, 148,    188,     0,      0,   46,     0 ),
	CG_FRAME(     2,          0,    0,    0,   394, 0x302a,   1,    0,   2,     0,   0,     0, 157,    188,     0,      0,   47,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  52,    0,   2,     0,   0,     0,   0,    188,     0,      0,   48,     0 ),
	CG_FRAME(     3,          0,    0,    0,   396,     -1,  52,    0,   2,     0,   0,     0,   0,    188,     0,      0,   49,     0 ),
	CG_FRAME(     3,          0,    0,    1,   397, 0x3009,  53,    0,   2,     0,   0,     0,   0,    188,     0,      0,   50,     0 ),
	CG_FRAME(     2,          0,    0,    1,   398,     -1,  53,   24,   4,     0,   0,     0,   0,    188,     0,      0,   51,     0 ),
	CG_FRAME(     3,          0,    0,    1,   399,     -1,  54,   25,   4,     0,   0,     0,   0,    188,     0,      0,   52,     0 ),
	CG_FRAME(     4,          0,    0,    1,   400,     -1,  54,   26,   2,     0,   0,     0,   0,    188,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    1,   401,     -1,  54,    0,   3,     0,   0,     0,   0,    188,     0,      0,   54,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  54,    0,   3,     0,   0,     0,   0,    188,     0,      0,   55,     0 ),
	CG_FRAME(     5,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_02_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_02_loop ),
};

const Sint32 pl0a_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   393,     -1,   1,    0,   2,     0,   0,     0, 148,    188,     0,      0,   46,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394, 0x302a,   1,    0,   2,     0,   0,     0, 157,    188,     0,      0,   47,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,  52,    0,   2,     0,   0,     0,   0,    188,     0,      0,   48,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396,     -1,  52,    0,   2,     0,   0,     0,   0,    188,     0,      0,   49,     0 ),
	CG_FRAME(     3,          0,    0,    1,   397, 0x3009,  53,    0,   2,     0,   0,     0,   0,    188,     0,      0,   50,     0 ),
	CG_FRAME(     2,          0,    0,    1,   398,     -1,  53,   66,   4,     0,   0,     0,   0,    188,     0,      0,   51,     0 ),
	CG_FRAME(     2,          0,    0,    1,   399,     -1,  54,   67,   4,     0,   0,     0,   0,    188,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   399,     -1,  54,   68,   4,     0,   0,     0,   0,    188,     0,      0,   52,     0 ),
	CG_FRAME(     2,          0,    0,    1,   400,     -1,  54,   69,   4,     0,   0,     0,   0,    188,     0,      0,   53,     0 ),
	CG_FRAME(     2,          0,    0,    1,   400,     -1,  54,   70,   2,     0,   0,     0,   0,    188,     0,      0,   53,     0 ),
	CG_FRAME(     5,          0,    0,    1,   401,     -1,  54,    0,   3,     0,   0,     0,   0,    188,     0,      0,   54,     0 ),
	CG_FRAME(     5,          0,    0,    0,   402,     -1,  54,    0,   3,     0,   0,     0,   0,    188,     0,      0,   55,     0 ),
	CG_FRAME(     5,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_03_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_03_loop ),
};

/* own 11: pl0a_sp0b0 */
const Sint32 pl0a_own_11[] = {
	CG_FRAME(     2,          0,    0,    0,   384,     -1,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   386, 0x300f,   9,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   387, 0x302b,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   388,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_11_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   389,     -1,  60,   31,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_11_loop ),
};

/* own 12: pl0a_sp0b4 (12 + atck_level) */
const Sint32 pl0a_own_12[] = {
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_NEXT( pl0a_own_12 ),
};

const Sint32 pl0a_own_13[] = {
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_NEXT( pl0a_own_13 ),
};

const Sint32 pl0a_own_14[] = {
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   389,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   390, 0x1023,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    17,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   392,     -1,   3,    0,   0,     0,   0,     0,   0,    188,    18,      0,    0,     0 ),
	CG_NEXT( pl0a_own_14 ),
};

/* own 15: pl0a_sp0b5 */
const Sint32 pl0a_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   0,    0,   0,     0,   0,     0, 157,    188,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   0,    0,   0,     0,   0,     0, 159,    188,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   425, 0x300a,   0,    0,   0,     0,   0,     0, 208,    188,     5,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   426,     -1,   0,    0,   0,     0,   0,     0, 155,    188,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   429,     -1,   0,    0,   0,     0,   0,     0, 127,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,    92,     -1,   0,    0,   0,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_15_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   0,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_15_loop ),
};

/* own 16: pl0a_sp0b4 */
const Sint32 pl0a_own_16[] = {
	CG_FRAME(     2,          0,    0,    0,   389,     -1,  60,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0, 127,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0, 127,    188,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

/* own 17: pl0a_sp0b4 */
const Sint32 pl0a_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   406,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   407,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   409,     -1,   3,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    89,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 4: pl0a_sp0a0 (4 + atck_level) */
const Sint32 pl0a_own_04[] = {
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_04_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   357,     -1,  55,    0,   2,     0,   0,     0, 126,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_04_loop ),
};

const Sint32 pl0a_own_05[] = {
	CG_FRAME(     8,          0,    0,    0,   356,     -1,   1,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_05_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    1,   357,     -1,  55,    0,   2,     0,   0,     0, 126,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_05_loop ),
};

/* own 6: pl0a_sp0a1 (6 + atck_level) */
const Sint32 pl0a_own_06[] = {
	CG_FRAME(     3,          0,    0,    1,   358, 0x300c,  55,    0,   2,     0,   0,     0, 148,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   359, 0x1021,  56,   27,   2,     0,   0,     0, 157,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   360,     -1,  57,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   361,     -1,  57,    0,   2,     0,   0,     0, 127,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_06_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   361,     -1,  57,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_06_loop ),
};

const Sint32 pl0a_own_07[] = {
	CG_FRAME(     5,          0,    0,    1,   358, 0x300c,  55,    0,   2,     0,   0,     0, 148,    188,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   359, 0x1021,  56,   29,   2,     0,   0,     0, 157,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   360,     -1,  57,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   361,     -1,  57,    0,   2,     0,   0,     0, 127,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_07_loop[] = {
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   361,     -1,  57,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_07_loop ),
};

/* own 8: pl0a_sp030, pl0a_sp0a2 (8 + atck_level) */
const Sint32 pl0a_own_08[] = {
	CG_FRAME(     6,          0,    0,    1,   362,     -1,  58,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   363, 0x300d,  58,    0,   2,     0,   0,     0, 155,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   364, 0x3029,  59,   28,   2,     0,   0,     0, 127,    188,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   366,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   367,     -1,   1,    0,   3,     0,   0,     0, 152,    188,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_08_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_08_loop ),
};

/* own 9: pl0a_sp032 */
const Sint32 pl0a_own_09[] = {
	CG_FRAME(     6,          0,    0,    1,   362,     -1,  58,    0,   2,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   363, 0x300d,  58,    0,   2,     0,   0,     0, 155,    188,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   364, 0x3029,  59,   30,   2,     0,   0,     0, 127,    188,     0,      0,   41,     0 ),
	CG_FRAME(     2,          0,    0,    1,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   42,     0 ),
	CG_FRAME(     3,          0,    0,    1,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   43,     0 ),
	CG_FRAME(     4,          0,    0,    1,   366,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,   44,     0 ),
	CG_FRAME(     5,          0,    0,    1,   367,     -1,   1,    0,   3,     0,   0,     0, 152,    188,     0,      0,   45,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
};

const Sint32 pl0a_own_09_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_own_09_loop ),
};

const Sint32 pl0a_own_10[] = {
	CG_FRAME(     3,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   264,     -1,   1,    0,   3,     0,   0,     0,   0,    188,     0,      0,    0,     0 ),
	CG_NEXT( pl0a_nml_00 ),
};

const Sint32 *const pl0a_ef_tbl[] = {
	pl0a_ef_00, pl0a_ef_00, pl0a_ef_02, pl0a_ef_03, pl0a_ef_04, pl0a_ef_05,
	pl0a_ef_06, pl0a_ef_07, pl0a_ef_08, pl0a_ef_09, pl0a_ef_10, pl0a_ef_11,
	pl0a_ef_12, pl0a_ef_13, pl0a_ef_14, pl0a_ef_15, pl0a_ef_16, pl0a_ef_17,
	pl0a_ef_18, pl0a_ef_19, pl0a_ef_20, pl0a_ef_21, pl0a_ef_22, pl0a_ef_23,
	pl0a_ef_24, pl0a_ef_25, pl0a_ef_26, pl0a_ef_27, pl0a_ef_28, pl0a_ef_29,
	pl0a_ef_30, pl0a_ef_31, pl0a_ef_32, pl0a_ef_33, pl0a_ef_34, pl0a_ef_35,
	pl0a_ef_36, pl0a_ef_37, pl0a_ef_38, pl0a_ef_39, pl0a_ef_40, pl0a_ef_41,
	pl0a_ef_42, pl0a_ef_43, pl0a_ef_44, pl0a_ef_45, pl0a_ef_46, pl0a_ef_47,
	pl0a_ef_48, pl0a_ef_49, pl0a_ef_50, pl0a_ef_51, pl0a_ef_52, pl0a_ef_53,
	pl0a_ef_54, pl0a_ef_55, pl0a_ef_56, pl0a_ef_57, pl0a_ef_58, 0,
};

const Sint32 *const pl0a_shot_tbl[] = {
	pl0a_shot_00, 0,
};

const Sint32 pl0a_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0a_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   187,     -1 ),
};

const Sint32 pl0a_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl0a_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl0a_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     2,     -1 ),
};

const Sint32 pl0a_ef_57[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     3,     -1 ),
};

const Sint32 pl0a_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     4,     -1 ),
};

const Sint32 pl0a_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     5,     -1 ),
};

const Sint32 pl0a_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     6,     -1 ),
};

const Sint32 pl0a_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl0a_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl0a_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    10,     -1 ),
};

const Sint32 pl0a_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    11,     -1 ),
};

const Sint32 pl0a_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    12,     -1 ),
};

const Sint32 pl0a_ef_58[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    13,     -1 ),
};

const Sint32 pl0a_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    14,     -1 ),
};

const Sint32 pl0a_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    15,     -1 ),
};

const Sint32 pl0a_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    17,     -1 ),
};

const Sint32 pl0a_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    18,     -1 ),
};

const Sint32 pl0a_ef_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    19,     -1 ),
};

const Sint32 pl0a_ef_18[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    21,     -1 ),
};

const Sint32 pl0a_ef_19[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    22,     -1 ),
};

const Sint32 pl0a_ef_20[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    23,     -1 ),
};

const Sint32 pl0a_ef_21[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    24,     -1 ),
};

const Sint32 pl0a_ef_22[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    25,     -1 ),
};

const Sint32 pl0a_ef_23[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    26,     -1 ),
};

const Sint32 pl0a_ef_24[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    27,     -1 ),
};

const Sint32 pl0a_ef_25[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    28,     -1 ),
};

const Sint32 pl0a_ef_26[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    30,     -1 ),
};

const Sint32 pl0a_ef_27[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    31,     -1 ),
};

const Sint32 pl0a_ef_28[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl0a_ef_29[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    33,     -1 ),
};

const Sint32 pl0a_ef_30[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl0a_ef_31[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    35,     -1 ),
};

const Sint32 pl0a_ef_32[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    36,     -1 ),
};

const Sint32 pl0a_ef_33[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    42,     -1 ),
};

const Sint32 pl0a_ef_34[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    43,     -1 ),
};

const Sint32 pl0a_ef_35[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl0a_ef_36[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    16,     -1 ),
};

const Sint32 pl0a_ef_37[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1 ),
};

const Sint32 pl0a_ef_38[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    20,     -1 ),
};

const Sint32 pl0a_ef_39[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    29,     -1 ),
};

const Sint32 pl0a_ef_40[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    45,     -1 ),
};

const Sint32 pl0a_ef_41[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    37,     -1 ),
};

const Sint32 pl0a_ef_42[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    38,     -1 ),
};

const Sint32 pl0a_ef_43[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    39,     -1 ),
};

const Sint32 pl0a_ef_44[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    40,     -1 ),
};

const Sint32 pl0a_ef_45[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    41,     -1 ),
};

const Sint32 pl0a_ef_46[] = {
	CG_EF_FRAME(     3,          0,    0,    0,    53,     -1 ),
};

const Sint32 pl0a_ef_47[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    54,     -1 ),
};

const Sint32 pl0a_ef_48[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    55,     -1 ),
};

const Sint32 pl0a_ef_49[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    56,     -1 ),
};

const Sint32 pl0a_ef_50[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    57,     -1 ),
};

const Sint32 pl0a_ef_51[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    58,     -1 ),
};

const Sint32 pl0a_ef_52[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    59,     -1 ),
};

const Sint32 pl0a_ef_53[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    60,     -1 ),
};

const Sint32 pl0a_ef_54[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    61,     -1 ),
};

const Sint32 pl0a_ef_55[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    62,     -1,   3,    0,   0,     0,  53,     0, 255,    255,     3,      0,    0,     0 ),
};

const Sint32 pl0a_unused_03[] = {	/* nothing reaches it */
	0xffff0036,
	0x00000003,
	0xffff0037,
	0x00000003,
	0xffff0038,
	0x00000003,
	0xffff0039,
	0x00000003,
	0xffff003a,
	0x00000003,
	0xffff003b,
	0x00000003,
	0xffff003c,
	0x00004003,
	0xffff003d,
};

const Sint32 pl0a_ef_56[] = {
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   2,    0,   0,     0,  47,     0, 255,    255,     2,      0,    0,     0 ),
	CG_FRAME(    48,          0,   -1,   -1,     2, 0x0000,  49,    0, 255,   255,   2,     0,   0,      0,    50,      0,  255,   255 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   2,  128,   0,     0,  52,     0, 255,    255,   156,     77,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};
