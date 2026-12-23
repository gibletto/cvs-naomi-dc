/* Nakoruru (fighter 30): the animations, PL1E_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl1e_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl1e_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl1e.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl1e_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl1e_shot_NN, pl1e_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl1e_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl1e_hit.c)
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

extern const Sint32 pl1e_nml_00[], pl1e_nml_01[], pl1e_nml_02[], pl1e_nml_03[], pl1e_nml_04[], pl1e_nml_05[],
	pl1e_nml_06[], pl1e_nml_06_loop[], pl1e_nml_07[], pl1e_nml_08[], pl1e_nml_09[], pl1e_nml_09_loop[],
	pl1e_nml_10[], pl1e_nml_11[], pl1e_nml_12[], pl1e_nml_12_loop[], pl1e_nml_13[], pl1e_nml_14[],
	pl1e_nml_15[], pl1e_nml_15_loop[], pl1e_nml_16[], pl1e_nml_16_loop[], pl1e_nml_17[], pl1e_nml_17_loop[],
	pl1e_nml_18[], pl1e_nml_51[], pl1e_nml_19[], pl1e_nml_19_loop[], pl1e_nml_20[], pl1e_nml_20_loop[],
	pl1e_nml_32[], pl1e_nml_34[], pl1e_nml_37[], pl1e_nml_38[], pl1e_nml_33[], pl1e_nml_35[], pl1e_nml_21[],
	pl1e_nml_22[], pl1e_nml_23[], pl1e_nml_23_loop[], pl1e_nml_24[], pl1e_nml_25[], pl1e_nml_26[],
	pl1e_nml_26_loop[], pl1e_nml_30[], pl1e_nml_30_loop[], pl1e_nml_31[], pl1e_nml_31_loop[], pl1e_nml_39[],
	pl1e_nml_39_loop[], pl1e_nml_40[], pl1e_nml_36[], pl1e_nml_44[], pl1e_unused_00[], pl1e_nml_45[],
	pl1e_nml_45_loop[], pl1e_nml_42[], pl1e_nml_42_loop[], pl1e_dm_00[], pl1e_dm_01[], pl1e_dm_01_loop[],
	pl1e_dm_02[], pl1e_dm_02_loop[], pl1e_dm_03[], pl1e_dm_03_loop[], pl1e_dm_04[], pl1e_dm_04_loop[],
	pl1e_dm_05[], pl1e_dm_05_loop[], pl1e_dm_06[], pl1e_dm_06_loop[], pl1e_dm_07[], pl1e_dm_07_loop[],
	pl1e_dm_08[], pl1e_dm_08_loop[], pl1e_dm_09[], pl1e_dm_09_loop[], pl1e_dm_34[], pl1e_dm_19[],
	pl1e_dm_19_loop[], pl1e_dm_20[], pl1e_dm_20_loop[], pl1e_dm_21[], pl1e_dm_22[], pl1e_dm_27[], pl1e_dm_32[],
	pl1e_dm_32_loop[], pl1e_dm_33[], pl1e_dm_33_loop[], pl1e_nml_52[], pl1e_dm_44[], pl1e_dm_23[],
	pl1e_dm_23_loop[], pl1e_dm_46[], pl1e_dm_36[], pl1e_dm_37[], pl1e_dm_39[], pl1e_dm_41[], pl1e_dm_42[],
	pl1e_dm_24[], pl1e_dm_24_loop[], pl1e_dm_26[], pl1e_dm_25[], pl1e_dm_25_loop[], pl1e_dm_47[],
	pl1e_dm_47_loop[], pl1e_dm_48[], pl1e_dm_48_loop[], pl1e_own_00[], pl1e_own_00_loop[], pl1e_own_03[],
	pl1e_own_01[], pl1e_atck_00[], pl1e_atck_01[], pl1e_atck_02[], pl1e_atck_03[], pl1e_atck_04[],
	pl1e_atck_05[], pl1e_atck_06[], pl1e_atck_07[], pl1e_atck_08[], pl1e_atck_09[], pl1e_atck_10[],
	pl1e_atck_11[], pl1e_atck_12[], pl1e_atck_12_loop[], pl1e_atck_16[], pl1e_atck_16_loop[], pl1e_atck_13[],
	pl1e_atck_17[], pl1e_atck_14[], pl1e_atck_14_loop[], pl1e_atck_18[], pl1e_atck_18_loop[], pl1e_atck_15[],
	pl1e_unused_01[], pl1e_atck_19[], pl1e_unused_02[], pl1e_atck_20[], pl1e_nml_27[], pl1e_nml_54[],
	pl1e_nml_55[], pl1e_nml_56[], pl1e_nml_57[], pl1e_own_02[], pl1e_own_04[], pl1e_own_05[], pl1e_own_06[],
	pl1e_own_10[], pl1e_own_10_loop[], pl1e_own_08[], pl1e_own_08_loop[], pl1e_own_09[], pl1e_own_12[],
	pl1e_own_12_loop[], pl1e_own_13[], pl1e_own_13_loop[], pl1e_own_14[], pl1e_own_15[], pl1e_own_16[],
	pl1e_own_30[], pl1e_own_31[], pl1e_own_17[], pl1e_own_17_loop[], pl1e_own_32[], pl1e_own_19[],
	pl1e_own_20[], pl1e_own_21[], pl1e_own_22[], pl1e_own_23[], pl1e_own_24[], pl1e_own_25[], pl1e_own_26[],
	pl1e_own_27[], pl1e_own_28[], pl1e_own_33[], pl1e_ef_01[], pl1e_ef_01_loop[], pl1e_ef_00[], pl1e_ef_02[],
	pl1e_ef_03[], pl1e_ef_05[], pl1e_ef_06[], pl1e_ef_06_loop[], pl1e_ef_07[], pl1e_ef_08[], pl1e_ef_09[],
	pl1e_ef_10[], pl1e_ef_11[], pl1e_ef_12[], pl1e_ef_16[], pl1e_ef_17[], pl1e_ef_13[], pl1e_ef_18[],
	pl1e_ef_14[], pl1e_ef_15[], pl1e_nml_64[], pl1e_nml_66[], pl1e_nml_67[], pl1e_nml_68[], pl1e_nml_69[],
	pl1e_nml_70[], pl1e_nml_71[], pl1e_nml_72[], pl1e_nml_73[], pl1e_nml_78[], pl1e_nml_74[], pl1e_nml_75[],
	pl1e_nml_76[], pl1e_nml_77[], pl1e_nml_79[], pl1e_shot_00[], pl1e_shot_00_loop[], pl1e_shot_02[],
	pl1e_shot_03[], pl1e_shot_04[], pl1e_shot_05[], pl1e_shot_06[], pl1e_shot_07[], pl1e_shot_08[],
	pl1e_shot_09[];
extern const Sint32 *const pl1e_unk_04[], *const pl1e_nml_tbl[], *const pl1e_own_tbl[], *const pl1e_atck_tbl[],
	*const pl1e_dm_tbl[], *const pl1e_ef_tbl[], *const pl1e_shot_tbl[];
extern const Sint32 *const *const pl1e_grp_tbl[];
extern const void *const pl1e_char_head[];

const void *const pl1e_char_head[] = {
	pl1e_grp_tbl, pl1e_unk_04, pl1e_shot_tbl, pl1e_ef_tbl,
};

const Sint32 *const pl1e_unk_04[] = {
	pl1e_nml_00, pl1e_own_00, pl1e_own_01, 0,
};

const Sint32 *const *const pl1e_grp_tbl[] = {
	pl1e_nml_tbl, pl1e_dm_tbl, pl1e_own_tbl, pl1e_atck_tbl, pl1e_nml_tbl, pl1e_dm_tbl,
	pl1e_own_tbl, pl1e_atck_tbl, pl1e_nml_tbl, pl1e_dm_tbl, pl1e_own_tbl, pl1e_atck_tbl,
};

const Sint32 *const pl1e_nml_tbl[] = {
	pl1e_nml_00, pl1e_nml_01, pl1e_nml_02, pl1e_nml_03, pl1e_nml_04, pl1e_nml_05,
	pl1e_nml_06, pl1e_nml_07, pl1e_nml_08, pl1e_nml_09, pl1e_nml_10, pl1e_nml_11,
	pl1e_nml_12, pl1e_nml_13, pl1e_nml_14, pl1e_nml_15, pl1e_nml_16, pl1e_nml_17,
	pl1e_nml_18, pl1e_nml_19, pl1e_nml_20, pl1e_nml_21, pl1e_nml_22, pl1e_nml_23,
	pl1e_nml_24, pl1e_nml_25, pl1e_nml_26, pl1e_nml_27, pl1e_nml_27, pl1e_nml_27,
	pl1e_nml_30, pl1e_nml_31, pl1e_nml_32, pl1e_nml_33, pl1e_nml_34, pl1e_nml_35,
	pl1e_nml_36, pl1e_nml_37, pl1e_nml_38, pl1e_nml_39, pl1e_nml_40, pl1e_nml_02,
	pl1e_nml_42, pl1e_nml_42, pl1e_nml_44, pl1e_nml_45, pl1e_nml_44, pl1e_nml_45,
	pl1e_nml_44, pl1e_nml_45, pl1e_nml_27, pl1e_nml_51, pl1e_nml_52, pl1e_nml_52,
	pl1e_nml_54, pl1e_nml_55, pl1e_nml_56, pl1e_nml_57, pl1e_nml_27, pl1e_nml_27,
	pl1e_nml_00, pl1e_nml_00, pl1e_nml_00, pl1e_nml_00, pl1e_nml_64, pl1e_nml_64,
	pl1e_nml_66, pl1e_nml_67, pl1e_nml_68, pl1e_nml_69, pl1e_nml_70, pl1e_nml_71,
	pl1e_nml_72, pl1e_nml_73, pl1e_nml_74, pl1e_nml_75, pl1e_nml_76, pl1e_nml_77,
	pl1e_nml_78, pl1e_nml_79, 0,
};

const Sint32 *const pl1e_own_tbl[] = {
	pl1e_own_00, pl1e_own_01, pl1e_own_02, pl1e_own_03, pl1e_own_04, pl1e_own_05,
	pl1e_own_06, pl1e_own_06, pl1e_own_08, pl1e_own_09, pl1e_own_10, pl1e_own_10,
	pl1e_own_12, pl1e_own_13, pl1e_own_14, pl1e_own_15, pl1e_own_16, pl1e_own_17,
	pl1e_own_17, pl1e_own_19, pl1e_own_20, pl1e_own_21, pl1e_own_22, pl1e_own_23,
	pl1e_own_24, pl1e_own_25, pl1e_own_26, pl1e_own_27, pl1e_own_28, pl1e_own_28,
	pl1e_own_30, pl1e_own_31, pl1e_own_32, pl1e_own_33, 0,
};

const Sint32 *const pl1e_atck_tbl[] = {
	pl1e_atck_00, pl1e_atck_01, pl1e_atck_02, pl1e_atck_03, pl1e_atck_04, pl1e_atck_05,
	pl1e_atck_06, pl1e_atck_07, pl1e_atck_08, pl1e_atck_09, pl1e_atck_10, pl1e_atck_11,
	pl1e_atck_12, pl1e_atck_13, pl1e_atck_14, pl1e_atck_15, pl1e_atck_16, pl1e_atck_17,
	pl1e_atck_18, pl1e_atck_19, pl1e_atck_20, 0,
};

const Sint32 *const pl1e_dm_tbl[] = {
	pl1e_dm_00, pl1e_dm_01, pl1e_dm_02, pl1e_dm_03, pl1e_dm_04, pl1e_dm_05,
	pl1e_dm_06, pl1e_dm_07, pl1e_dm_08, pl1e_dm_09, pl1e_nml_21, pl1e_nml_22,
	pl1e_nml_23, pl1e_nml_24, pl1e_nml_25, pl1e_nml_26, pl1e_nml_27, pl1e_nml_27,
	pl1e_nml_27, pl1e_dm_19, pl1e_dm_20, pl1e_dm_21, pl1e_dm_22, pl1e_dm_23,
	pl1e_dm_24, pl1e_dm_25, pl1e_dm_26, pl1e_dm_27, pl1e_dm_19, pl1e_dm_21,
	pl1e_nml_30, pl1e_nml_31, pl1e_dm_32, pl1e_dm_33, pl1e_dm_34, pl1e_nml_00,
	pl1e_dm_36, pl1e_dm_37, pl1e_dm_37, pl1e_dm_39, pl1e_dm_39, pl1e_dm_41,
	pl1e_dm_42, pl1e_nml_52, pl1e_dm_44, pl1e_nml_00, pl1e_dm_46, pl1e_dm_47,
	pl1e_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl1e_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set */
const Sint32 pl1e_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,    46,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    2,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    3,    0,    48,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    4,    0,    49,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    6,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl1e_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    85,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl1e_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,  14,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0, 152,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl1e_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0, 102,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0, 144,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl1e_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    85,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    86,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl1e_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    85,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl1e_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    88,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    89,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    90,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    45,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl1e_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    91,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    92,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    93,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    85,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl1e_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl1e_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl1e_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl1e_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl1e_nml_19[] = {
	CG_FRAME(     2,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl1e_nml_20[] = {
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl1e_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   8,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl1e_catch1 */
const Sint32 pl1e_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl1e_nml_37[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,  16,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   119, 0x1336,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   121, 0x1337,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_37 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl1e_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl1e_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0, 102,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    71,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    70,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl1e_catch1 */
const Sint32 pl1e_nml_35[] = {
	CG_FRAME(     6,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1e_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl1e_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1e_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl1e_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl1e_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   111,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl1e_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   111,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_26_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl1e_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   368,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    86,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_30_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl1e_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   144,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   138,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    86,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    87,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_31_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl1e_nml_39[] = {
	CG_FRAME(     6,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl1e_nml_40[] = {
	CG_FRAME(     6,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 36: pl1e_app_int */
const Sint32 pl1e_nml_36[] = {
	CG_FRAME(    16,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172, 0xf000,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    1,   172,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   172,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 44: pl1e_win3 */
const Sint32 pl1e_nml_44[] = {
	CG_FRAME(    26,          0,    0,    1,   174,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176, 0x3012,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    22,  FRAME_END,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_00[] = {	/* nothing reaches it */
	0x00000f70,
};

/* nml 45: pl1e_win4 */
const Sint32 pl1e_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   186, 0x3014,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0, 145,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl1e_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   166,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   167, 0x1340,   9,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   168,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   169,     -1,   9,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   170,     -1,   9,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_42_loop ),
};

const Sint32 pl1e_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   557,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   558,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   559,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   560,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   561,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   562,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   563,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   564,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   565,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   589,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   588,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   587,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   586,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   573,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   574,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   575,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   576,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   577,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   578,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   579,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   580,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   581,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   582,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   582,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   571,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   572,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   570,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_00 ),
};

const Sint32 pl1e_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   557,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_01_loop ),
};

const Sint32 pl1e_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   558,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   559,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   558,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   557,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl1e_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   559,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   560,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   559,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   558,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl1e_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   557,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_03_loop ),
};

const Sint32 pl1e_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   561,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   561,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_04_loop ),
};

const Sint32 pl1e_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   562,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   563,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   562,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   561,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl1e_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   563,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   564,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   563,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   562,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl1e_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   561,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl1e_dm_06_loop ),
};

const Sint32 pl1e_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   566,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   566,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_07_loop ),
};

const Sint32 pl1e_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   567,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   568,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   567,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   566,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_08_loop ),
};

const Sint32 pl1e_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   568,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   569,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   568,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   567,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl1e_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   566,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl1e_dm_09_loop ),
};

const Sint32 pl1e_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   563,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl1e_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   574,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1e_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   575,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl1e_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl1e_dm_20[] = {
	CG_FRAME(     2,          0,    0,    0,   578,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl1e_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   578,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1e_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl1e_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   579,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1e_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl1e_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   580,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   581,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl1e_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   582,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl1e_dm_27 ),
};

const Sint32 pl1e_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   565,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   565,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_32_loop ),
};

const Sint32 pl1e_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   563,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   587,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   586,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   575,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1e_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   576,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl1e_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl1e_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   105,     -1,   1,    0,  22,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl1e_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   111,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   162,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   161,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   162,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   163,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   110,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_23[] = {
	CG_FRAME(    12,          0,    0,    0,   571,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   572,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_23_loop ),
};

const Sint32 pl1e_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   570,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   580,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   581,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl1e_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   573,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl1e_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   574,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl1e_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   575,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl1e_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   576,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl1e_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   577,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl1e_dm_42 ),
};

const Sint32 pl1e_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   574,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   575,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    71,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    72,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl1e_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   584,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl1e_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl1e_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   591,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   579,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   582,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    95,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    86,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl1e_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   557,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   590,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   591,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   592,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   593,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   579,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   580, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   581,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl1e_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   582,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_dm_48_loop ),
};

/* own 0: pl1e_nage_int */
const Sint32 pl1e_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   475,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   476,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   477,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   478,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   479,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     5,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   480,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     6,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   480, 0x1027,   0,    0,   3,     0,   0,     0,   0,     40,     6,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    2,   481, 0x300b,   0,    0,   3,     0,   0,     0,   0,     40,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   475,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     7,      0,    0,     0 ),
};

const Sint32 pl1e_own_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    79,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    73,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_00_loop ),
};

/* own 3: ruten_mv01 */
const Sint32 pl1e_own_03[] = {
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    80,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    81,     -1,   3,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 1: pl1e_nage_int */
const Sint32 pl1e_own_01[] = {
	CG_FRAME(     8,          0,    0,    0,   226,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     8,      0,    0,     0 ),
	CG_FRAME(     8,          0,   42,    0,   227, 0x300b,   0,    0,   3,     0,   0,     0,   0,     40,     9,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   228,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    10,      0,    0,     0 ),
	CG_FRAME(     8,          0,   43,    0,   230,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    11,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    12,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   482,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    13,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   483,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    14,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   484,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    15,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    16,      0,    0,     0 ),
	CG_FRAME(     8,          0,   44,    3,    81,     -1,   0,    0,   3,     0,   0,     0,   0,     40,    17,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    70,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    71,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    70,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    80,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   0,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    81,     -1,   0,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   194, 0x1120,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   195,     -1,  28,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   196,     -1,  28,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   239, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   240,     -1,  29,    2,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   241,     -1,  29,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   242,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   239,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216, 0x1227,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   217,     -1,  30,    5,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   218,     -1,  30,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,  30,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220, 0x1027,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,  31,   22,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,  31,    0,   5,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   224,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_03[] = {
	CG_FRAME(     1,          0,    0,    0,   225,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   256,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257, 0x1227,  32,    0,   0,     0,   0,     0, 157,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   258,     -1,  32,    6,   4,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  32,   24,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   260,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   261,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_04[] = {
	CG_FRAME(     3,          0,    0,    0,   226, 0x1123,   1,    0,   0,     0,   0,     0, 162,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,  33,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  33,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   263, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,  34,    4,   4,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   265,     -1,  34,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   226,     -1,   1,    0,   0,     0,   0,     0, 160,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   229, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,  35,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,  35,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   232, 0x1024,  36,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233,     -1,  36,   21,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   270, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271,     -1,  38,    8,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,  38,    8,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   273,     -1,  38,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   274,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   275,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl1e_sit_p00 */
const Sint32 pl1e_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   276, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   277,     -1,  40,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   278,     -1,  40,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   279,     -1,  40,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   276,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   276,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl1e_sit_p00 */
const Sint32 pl1e_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   294,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1227,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  41,   11,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   297,     -1,  41,   25,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   298,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   299,     -1,  41,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   300,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    84,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    84,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl1e_sit_k00 */
const Sint32 pl1e_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   301, 0x1123,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   302,     -1,  42,   10,   4,     0,   0,     0, 121,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   303,     -1,  42,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,    92,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    92,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl1e_sit_k00 */
const Sint32 pl1e_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   304,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306, 0x1224,   2,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307,     -1,  43,   12,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  43,   12,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   309,     -1,  43,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   310,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    84,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl1e_jatck_set */
const Sint32 pl1e_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   312, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,  44,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   314,     -1,  44,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_12_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   312,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_12_loop ),
};

/* atck 16: pl1e_jatck_set */
const Sint32 pl1e_atck_16[] = {
	CG_FRAME(     2,          0,    0,    0,   312, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,  44,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   314,     -1,  44,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_16_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   312,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_16_loop ),
};

/* atck 13: pl1e_jatck_set */
const Sint32 pl1e_atck_13[] = {
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330, 0x1227,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  45,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  45,   26,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  45,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* atck 17: pl1e_jatck_set */
const Sint32 pl1e_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   329,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330, 0x1227,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  45,   19,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  45,   26,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  45,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   335,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* atck 14: pl1e_jatck_set */
const Sint32 pl1e_atck_14[] = {
	CG_FRAME(     3,          0,    0,    0,   336, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  46,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   338,     -1,  46,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_14_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   336,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_14_loop ),
};

/* atck 18: pl1e_jatck_set */
const Sint32 pl1e_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   336, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  46,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   338,     -1,  46,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
};

const Sint32 pl1e_atck_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   336,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_atck_18_loop ),
};

/* atck 15: pl1e_jatck_set */
const Sint32 pl1e_atck_15[] = {
	CG_FRAME(     5,          0,    0,    0,   339, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  47,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  47,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_01[] = {	/* nothing reaches it */
	0x00002a94,
};

/* atck 19: pl1e_jatck_set */
const Sint32 pl1e_atck_19[] = {
	CG_FRAME(     5,          0,    0,    0,   339, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  47,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   341,     -1,  47,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl1e_unused_02[] = {	/* nothing reaches it */
	0x00002a94,
};

/* atck 20: pl1e_sit_p00 */
const Sint32 pl1e_atck_20[] = {
	CG_FRAME(     4,          0,    0,    1,    84,     -1,   2,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358, 0x133e,   2,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365, 0x1227,   2,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   2,   27,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   2,   28,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,   2,   29,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   361,     -1,   2,   30,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   360,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   359,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   294, 0x1337,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    84,     -1,   2,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl1e_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl1e_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl1e_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21 */
const Sint32 pl1e_nml_56[] = {
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 57: pl_move21 */
const Sint32 pl1e_nml_57[] = {
	CG_FRAME(     3,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 2: pl1e_sp00 */
const Sint32 pl1e_own_02[] = {
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   165, 0x3010,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    87,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 4: pl1e_sp10 (4 + atck_level) */
const Sint32 pl1e_own_04[] = {
	CG_FRAME(     5,          0,    0,    0,   374, 0x3019,   2,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   377, 0x3028,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   378,     -1,  54,   31,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_05[] = {
	CG_FRAME(     5,          0,    0,    0,   374, 0x3019,   2,    0,   2,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   377, 0x3028,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   378,     -1,  54,   32,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 6: pl1e_sp12 (6 + atck_level) */
const Sint32 pl1e_own_06[] = {
	CG_FRAME(     7,          0,    0,    0,   377,     -1,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   376,     -1,   2,    0,   3,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_06 ),
};

/* own 10: pl1e_sp30 (10 + atck_level) */
const Sint32 pl1e_own_10[] = {
	CG_FRAME(     5,          0,    0,    0,   385, 0x301b,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   387,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   389,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_10_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_10_loop ),
};

/* own 8: pl1e_sp20 */
const Sint32 pl1e_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   454, 0x301f,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   454,     -1,   9,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   455,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   456,     -1,   1,    0,   0,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_08_loop ),
};

/* own 9: pl1e_sp25 */
const Sint32 pl1e_own_09[] = {
	CG_FRAME(     5,          0,    0,    0,   459, 0x302d,   1,    0,   3,     0,   0,     0, 160,    208,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,   460, 0x3020,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(    14,          0,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   461,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
};

/* own 12: pl1e_sp40 (12 + atck_level) */
const Sint32 pl1e_own_12[] = {
	CG_FRAME(     3,          0,    0,    0,   374, 0x301a,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   383, 0x3028,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_12_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   384,     -1,  53,   33,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_12_loop ),
};

const Sint32 pl1e_own_13[] = {
	CG_FRAME(     3,          0,    0,    0,   374, 0x301a,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   383, 0x3028,   2,    0,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_13_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   384,     -1,  53,   34,   2,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_13_loop ),
};

/* own 14: pl1e_sp42 */
const Sint32 pl1e_own_14[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    82,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_14 ),
};

/* own 15: pl1e_sp43 */
const Sint32 pl1e_own_15[] = {
	CG_FRAME(     5,          0,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   376,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_15 ),
};

const Sint32 pl1e_own_16[] = {
	CG_FRAME(     2,          0,    0,    0,    82,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    73,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_16 ),
};

/* own 30: pl1e_sp80 */
const Sint32 pl1e_own_30[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    79,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    74,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_30 ),
};

/* own 31: pl1e_sp81 */
const Sint32 pl1e_own_31[] = {
	CG_FRAME(     5,          0,    0,    0,   374,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   376,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_31 ),
};

/* own 17: pl1e_sp50 (17 + atck_level) */
const Sint32 pl1e_own_17[] = {
	CG_FRAME(     5,          0,    0,    0,   385, 0x301c,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   387,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   388,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   389,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_17_loop[] = {
	CG_FRAME(    16,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_17_loop ),
};

/* own 32: pl1e_sp90 */
const Sint32 pl1e_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   385,     -1,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   386, 0x301d,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   387,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    1,   388,     -1,   9,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    2,   389,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   390,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   391,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0, 160,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   392,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_32 ),
};

/* own 19: pl1e_sp60, pl1e_sp63 */
const Sint32 pl1e_own_19[] = {
	CG_FRAME(     2,          0,    0,    0,    73,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    78,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    79,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_19 ),
};

/* own 20: pl1e_sp61 */
const Sint32 pl1e_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   405,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 21: pl1e_sp62, pl1e_sp66 */
const Sint32 pl1e_own_21[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   406,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_21 ),
};

/* own 22: pl1e_sp64 */
const Sint32 pl1e_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   375,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   376,     -1,   2,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_22 ),
};

/* own 23: pl1e_sp63 */
const Sint32 pl1e_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408, 0x1126,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409,     -1,  49,   35,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  49,    0,   5,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   411,     -1,  49,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   407,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_23 ),
};

/* own 24: pl1e_sp63 */
const Sint32 pl1e_own_24[] = {
	CG_FRAME(     4,          0,    0,    0,   407,     -1,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421, 0x1227,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,  50,   36,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,  50,    0,   5,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   424,     -1,  50,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   421,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    1,   407,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_24 ),
};

/* own 25: pl1e_sp63 */
const Sint32 pl1e_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   425, 0x1123,  48,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   426,     -1,  51,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   427,     -1,  51,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   425,     -1,  48,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_25 ),
};

/* own 26: pl1e_sp70 (26 + atck_level) */
const Sint32 pl1e_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   430,     -1,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   430,     -1,  52,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl1e_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   430,     -1,  52,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   430,     -1,  52,   39,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 28: pl1e_sp71 (28 + atck_level) */
const Sint32 pl1e_own_28[] = {
	CG_FRAME(     8,          0,    0,    0,   366,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   367,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   368,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   366,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_own_28 ),
};

const Sint32 pl1e_own_33[] = {
	CG_FRAME(    16,          0,    0,    1,    99,     -1,   1,    0,   1,     0,   0,     0, 160,    200,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    99,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 *const pl1e_ef_tbl[] = {
	pl1e_ef_00, pl1e_ef_01, pl1e_ef_02, pl1e_ef_03, pl1e_ef_03, pl1e_ef_05,
	pl1e_ef_06, pl1e_ef_07, pl1e_ef_08, pl1e_ef_09, pl1e_ef_10, pl1e_ef_11,
	pl1e_ef_12, pl1e_ef_13, pl1e_ef_14, pl1e_ef_15, pl1e_ef_16, pl1e_ef_17,
	pl1e_ef_18, 0,
};

const Sint32 pl1e_ef_01[] = {
	CG_EF_FRAME(     4,          0,    0,    1,     0,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     1,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     2,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     3,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     4,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,     5,     -1 ),
};

const Sint32 pl1e_ef_01_loop[] = {
	CG_EF_FRAME(     3,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    15,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,    21,     -1 ),
	CG_NEXT( pl1e_ef_01_loop ),
};

const Sint32 pl1e_ef_00[] = {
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
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,    37,     -1 ),
	CG_NEXT( pl1e_ef_00 ),
};

const Sint32 pl1e_ef_02[] = {
	CG_EF_FRAME(     4,          0,    0,    1,    38,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,    39,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,    40,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,    41,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,    42,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    1,    43,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    44,     -1 ),
};

const Sint32 pl1e_ef_03[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   491,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   492, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   485,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   486,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   487,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   488,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   489,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   490,     -1 ),
	CG_NEXT( pl1e_ef_03 ),
};

const Sint32 pl1e_ef_05[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   485,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   486,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   487,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   488,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   489,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   490,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   491,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   492, 0x302a ),
	CG_NEXT( pl1e_ef_05 ),
};

const Sint32 pl1e_ef_06[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   499,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   500, 0x302a ),
	CG_EF_FRAME(     1,          0,    0,    0,   493,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   494,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   495,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   496,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   497,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   498,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   499,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   500, 0x302a ),
	CG_EF_FRAME(     1,          0,    0,    0,   493,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   494,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   495,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   496,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   497,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   498,     -1 ),
};

const Sint32 pl1e_ef_06_loop[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   499,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   500, 0x302a ),
	CG_EF_FRAME(     3,          0,    0,    0,   493,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   494,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   495,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   496,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   497,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   498,     -1 ),
	CG_NEXT( pl1e_ef_06_loop ),
};

const Sint32 pl1e_ef_07[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   501,     -1 ),
	CG_EF_FRAME(     4,          0,    1,    0,   502,     -1 ),
	CG_EF_FRAME(     4,          0,    2,    0,   503,     -1 ),
	CG_EF_FRAME(     4,          0,    3,    0,   504,     -1 ),
	CG_EF_FRAME(     4,          0,    4,    0,   505,     -1 ),
	CG_EF_FRAME(     4,          0,    5,    0,   506,     -1 ),
	CG_EF_FRAME(     4,          0,    6,    0,   507,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    7,    0,   508, 0x302a ),
	CG_NEXT( pl1e_ef_07 ),
};

const Sint32 pl1e_ef_08[] = {
	CG_FRAME(    10,          0,    0,    0,   509,     -1,   5,    0,   0,     0, 254,     1, 255,    255,     5,      0,    0,     0 ),
	CG_FRAME(    -1,          1,   -1,   -1,     5, 0x0000,   0,    2, 255,   255,   5,     0,   0,      0,     1,      2,  255,   255 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,   4,    0,   0,     0,   3,     2, 255,    255,     1,    128,    0,     0 ),
	0xffff0203,
	0x00003c10,
};

const Sint32 pl1e_ef_09[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   516,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   517,     -1 ),
	CG_NEXT( pl1e_ef_09 ),
};

const Sint32 pl1e_ef_10[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   518,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   519,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   520,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   521,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   522,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   523,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   524,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   525, 0x302a ),
	CG_NEXT( pl1e_ef_10 ),
};

const Sint32 pl1e_ef_11[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   526,     -1 ),
};

const Sint32 pl1e_ef_12[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   543,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   544, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   545,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   546,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   547,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   547,     -1 ),
};

const Sint32 pl1e_ef_16[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   547,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   546,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   545, 0x302a ),
	CG_EF_FRAME(     4,          0,    0,    0,   544,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   543,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   543,     -1 ),
};

const Sint32 pl1e_ef_17[] = {
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   4,    0,   0,     0,  34,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    33,          2,   -1,   -1,     6, 0x0000,  32,    2,  42,    48,  12,     0,   0,      0,    31,      2,  255,   255 ),
	CG_FRAME(     8,          0,    0,    0,   544,     -1,   8,    0,   0,     0,  33,     2, 255,    255,     8,      0,    0,     0 ),
	CG_FRAME(    34,          2,   -1,   -1,     8, 0x0000,  35,    2, 255,   255,   4,    64,   0,      0,    35,      2,  255,   255 ),
};

const Sint32 pl1e_ef_13[] = {
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   4,    0,   0,     0,  37,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    38,          2,   -1,   -1,     4, 0x0000,  39,    2, 255,   255,   4,     0,   0,      0,    37,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   4,    0,   0,     0,  39,     2, 255,    255,     4,     64,    0,     0 ),
	0xffff0227,
};

const Sint32 pl1e_ef_18[] = {
	CG_FRAME(     6,          0,    0,    0,   548,     -1,   6,    0,   0,     0,  37,     2,  42,     48,     6,      0,    0,     0 ),
	CG_FRAME(    38,          2,   -1,   -1,    24, 0x0000,  39,    2, 255,   255,   9,     0,   0,      0,    37,      2,  255,   255 ),
	CG_EF_FRAME(     7,          0,    0,    0,   548,     -1 ),
	CG_EF_FRAME(     6,  FRAME_END,    0,    0,   548,     -1 ),
};

const Sint32 pl1e_ef_14[] = {
	CG_FRAME(     6,          0,    0,    0,   552,     -1,  14,    0,   0,     0,  41,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    42,          2,   43,   48,     4, 0x0000,  43,    2, 255,   255,   4,     0,   0,      0,    44,      2,  255,   255 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   4,    0,   0,     0,  44,     2, 255,    255,     4,      0,    0,     0 ),
	CG_FRAME(    42,          2,   -1,   -1,    16, 0x0000,  41,    2, 255,   255,   6,     0,   0,      0,    40,      2,  255,   255 ),
	CG_EF_FRAME(     8,          0,    0,    0,   547,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   547,     -1 ),
};

const Sint32 pl1e_ef_15[] = {
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,   499,     -1 ),
};

const Sint32 pl1e_nml_64[] = {
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   490,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_64 ),
};

const Sint32 pl1e_nml_66[] = {
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   490,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   491,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   492, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_66 ),
};

const Sint32 pl1e_nml_67[] = {
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   493,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   494,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   495,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   496,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   497,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   498,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_67 ),
};

const Sint32 pl1e_nml_68[] = {
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   506,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   508, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_68 ),
};

const Sint32 pl1e_nml_69[] = {
	CG_FRAME(    10,          0,    0,    0,   509,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   510,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   511,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   514,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   515,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_69 ),
};

const Sint32 pl1e_nml_70[] = {
	CG_FRAME(     4,          0,    0,    0,   516,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   517,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_70 ),
};

const Sint32 pl1e_nml_71[] = {
	CG_FRAME(     4,          0,    0,    0,   518,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   519,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   520,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   521,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   522,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   523,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   524,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   525, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_nml_71 ),
};

const Sint32 pl1e_nml_72[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   526,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_73[] = {
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_78[] = {
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   544,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   544,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   545,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   546,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_74[] = {
	CG_FRAME(     4,          0,    0,    0,   548,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   550,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   551,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   551,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_75[] = {
	CG_FRAME(     6,          0,    0,    0,   552,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   553,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554, 0x302b,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   555,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   556,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   554,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   553,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   552,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_76[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   499,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_77[] = {
	CG_FRAME(     4,          0,    0,    0,   547,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   544,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   543,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 pl1e_nml_79[] = {
	CG_FRAME(     6,          0,    0,    0,   548,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   549, 0x302a,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   550,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   551,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   549,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   548,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   548,     -1,   1,    0,   1,     0,   0,     0,   0,    200,     0,      0,    0,     0 ),
};

const Sint32 *const pl1e_shot_tbl[] = {
	pl1e_shot_00, pl1e_shot_00, pl1e_shot_02, pl1e_shot_03, pl1e_shot_04, pl1e_shot_05,
	pl1e_shot_06, pl1e_shot_07, pl1e_shot_08, pl1e_shot_09, 0,
};

const Sint32 pl1e_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_00_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   527,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   528,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   529,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   530,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   533,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   534,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   535,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   536,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   537,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   538,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   541,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   542,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl1e_shot_00_loop ),
};

const Sint32 pl1e_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    3,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    4,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_04[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    5,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_05[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    6,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_06[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    7,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_07[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    8,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_08[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    9,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl1e_shot_09[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,   10,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};
