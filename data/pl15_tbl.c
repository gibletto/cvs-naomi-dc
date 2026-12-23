/* Kim Kaphwan (fighter 21): the animations, PL15_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl15_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl15_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl15.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl15_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl15_shot_NN, pl15_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl15_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl15_hit.c)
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

extern const Sint32 pl15_nml_00[], pl15_nml_01[], pl15_nml_02[], pl15_nml_03[], pl15_nml_04[], pl15_nml_05[],
	pl15_nml_06[], pl15_nml_06_loop[], pl15_nml_07[], pl15_nml_08[], pl15_nml_09[], pl15_nml_09_loop[],
	pl15_nml_10[], pl15_nml_11[], pl15_nml_12[], pl15_nml_12_loop[], pl15_nml_13[], pl15_nml_14[],
	pl15_nml_15[], pl15_nml_15_loop[], pl15_own_41[], pl15_own_42[], pl15_own_43[], pl15_nml_16[],
	pl15_nml_16_loop[], pl15_nml_17[], pl15_nml_17_loop[], pl15_nml_18[], pl15_nml_51[], pl15_nml_19[],
	pl15_nml_19_loop[], pl15_nml_20[], pl15_nml_20_loop[], pl15_nml_21[], pl15_nml_22[], pl15_nml_23[],
	pl15_nml_23_loop[], pl15_nml_24[], pl15_nml_25[], pl15_nml_26[], pl15_nml_26_loop[], pl15_nml_32[],
	pl15_nml_34[], pl15_nml_37[], pl15_nml_38[], pl15_nml_33[], pl15_nml_35[], pl15_nml_30[], pl15_unused_00[],
	pl15_nml_31[], pl15_nml_31_loop[], pl15_dm_00[], pl15_dm_01[], pl15_dm_01_loop[], pl15_dm_02[],
	pl15_dm_02_loop[], pl15_dm_03[], pl15_dm_03_loop[], pl15_dm_04[], pl15_dm_04_loop[], pl15_dm_05[],
	pl15_dm_05_loop[], pl15_dm_06[], pl15_dm_06_loop[], pl15_dm_07[], pl15_dm_07_loop[], pl15_dm_08[],
	pl15_dm_08_loop[], pl15_dm_09[], pl15_dm_09_loop[], pl15_dm_34[], pl15_dm_19[], pl15_dm_19_loop[],
	pl15_dm_20[], pl15_dm_21[], pl15_dm_22[], pl15_dm_27[], pl15_dm_32[], pl15_dm_32_loop[], pl15_dm_33[],
	pl15_dm_33_loop[], pl15_dm_43[], pl15_dm_44[], pl15_nml_52[], pl15_dm_23[], pl15_dm_23_loop[],
	pl15_dm_46[], pl15_dm_36[], pl15_dm_37[], pl15_dm_39[], pl15_dm_41[], pl15_dm_42[], pl15_dm_24[],
	pl15_dm_24_loop[], pl15_dm_26[], pl15_dm_25[], pl15_dm_25_loop[], pl15_dm_47[], pl15_dm_47_loop[],
	pl15_dm_48[], pl15_dm_48_loop[], pl15_atck_00[], pl15_atck_01[], pl15_atck_02[], pl15_atck_03[],
	pl15_atck_04[], pl15_atck_05[], pl15_atck_06[], pl15_atck_07[], pl15_atck_08[], pl15_atck_09[],
	pl15_atck_10[], pl15_atck_11[], pl15_atck_12[], pl15_atck_16[], pl15_atck_13[], pl15_atck_17[],
	pl15_atck_14[], pl15_atck_18[], pl15_atck_15[], pl15_atck_19[], pl15_atck_20[], pl15_nml_36[],
	pl15_nml_64[], pl15_nml_65[], pl15_nml_39[], pl15_nml_39_loop[], pl15_nml_40[], pl15_nml_44[],
	pl15_nml_44_loop[], pl15_nml_45[], pl15_nml_45_loop[], pl15_nml_42[], pl15_nml_27[], pl15_own_00[],
	pl15_own_01[], pl15_own_28[], pl15_own_29[], pl15_own_02[], pl15_own_03[], pl15_own_04[], pl15_own_30[],
	pl15_own_33[], pl15_own_33_loop[], pl15_own_45[], pl15_own_56[], pl15_own_46[], pl15_own_51[],
	pl15_own_52[], pl15_own_36[], pl15_own_39[], pl15_own_40[], pl15_own_47[], pl15_own_48[], pl15_own_49[],
	pl15_nml_54[], pl15_nml_55[], pl15_nml_56[], pl15_own_06[], pl15_own_07[], pl15_own_08[],
	pl15_own_08_loop[], pl15_own_44[], pl15_own_09[], pl15_own_10[], pl15_own_11[], pl15_own_12[],
	pl15_own_13[], pl15_own_14[], pl15_own_53[], pl15_own_53_loop[], pl15_own_15[], pl15_own_16[],
	pl15_own_17[], pl15_own_18[], pl15_own_19[], pl15_own_20[], pl15_own_21[], pl15_own_22[], pl15_own_23[],
	pl15_own_23_loop[], pl15_own_24[], pl15_own_24_loop[], pl15_own_25[], pl15_own_26[], pl15_own_27[],
	pl15_own_32[];
extern const Sint32 *const pl15_unk_04[], *const pl15_nml_tbl[], *const pl15_own_tbl[], *const pl15_atck_tbl[],
	*const pl15_dm_tbl[];
extern const Sint32 *const *const pl15_grp_tbl[];
extern const void *const pl15_char_head[];

const void *const pl15_char_head[] = {
	pl15_grp_tbl, pl15_unk_04, pl15_unk_04, pl15_unk_04,
};

const Sint32 *const pl15_unk_04[] = {
	pl15_own_06, pl15_own_07, pl15_own_45, 0,
};

const Sint32 *const *const pl15_grp_tbl[] = {
	pl15_nml_tbl, pl15_dm_tbl, pl15_own_tbl, pl15_atck_tbl, pl15_nml_tbl, pl15_dm_tbl,
	pl15_own_tbl, pl15_atck_tbl, pl15_nml_tbl, pl15_dm_tbl, pl15_own_tbl, pl15_atck_tbl,
};

const Sint32 *const pl15_nml_tbl[] = {
	pl15_nml_00, pl15_nml_01, pl15_nml_02, pl15_nml_03, pl15_nml_04, pl15_nml_05,
	pl15_nml_06, pl15_nml_07, pl15_nml_08, pl15_nml_09, pl15_nml_10, pl15_nml_11,
	pl15_nml_12, pl15_nml_13, pl15_nml_14, pl15_nml_15, pl15_nml_16, pl15_nml_17,
	pl15_nml_18, pl15_nml_19, pl15_nml_20, pl15_nml_21, pl15_nml_22, pl15_nml_23,
	pl15_nml_24, pl15_nml_25, pl15_nml_26, pl15_nml_27, pl15_nml_27, pl15_nml_27,
	pl15_nml_30, pl15_nml_31, pl15_nml_32, pl15_nml_33, pl15_nml_34, pl15_nml_35,
	pl15_nml_36, pl15_nml_37, pl15_nml_38, pl15_nml_39, pl15_nml_40, pl15_nml_02,
	pl15_nml_42, pl15_nml_42, pl15_nml_44, pl15_nml_45, pl15_nml_44, pl15_nml_45,
	pl15_nml_44, pl15_nml_45, pl15_nml_27, pl15_nml_51, pl15_nml_52, pl15_nml_52,
	pl15_nml_54, pl15_nml_55, pl15_nml_56, pl15_nml_56, pl15_nml_27, pl15_nml_27,
	pl15_nml_00, pl15_nml_00, pl15_nml_00, pl15_nml_00, pl15_nml_64, pl15_nml_65,
	0,
};

const Sint32 *const pl15_own_tbl[] = {
	pl15_own_00, pl15_own_01, pl15_own_02, pl15_own_03, pl15_own_04, pl15_nml_54,
	pl15_own_06, pl15_own_07, pl15_own_08, pl15_own_09, pl15_own_10, pl15_own_11,
	pl15_own_12, pl15_own_13, pl15_own_14, pl15_own_15, pl15_own_16, pl15_own_17,
	pl15_own_18, pl15_own_19, pl15_own_20, pl15_own_21, pl15_own_22, pl15_own_23,
	pl15_own_24, pl15_own_25, pl15_own_26, pl15_own_27, pl15_own_28, pl15_own_29,
	pl15_own_30, pl15_own_30, pl15_own_32, pl15_own_33, pl15_own_33, pl15_own_33,
	pl15_own_36, pl15_own_36, pl15_own_36, pl15_own_39, pl15_own_40, pl15_own_41,
	pl15_own_42, pl15_own_43, pl15_own_44, pl15_own_45, pl15_own_46, pl15_own_47,
	pl15_own_48, pl15_own_49, pl15_own_46, pl15_own_51, pl15_own_52, pl15_own_53,
	pl15_own_45, pl15_own_45, pl15_own_56, 0,
};

const Sint32 *const pl15_atck_tbl[] = {
	pl15_atck_00, pl15_atck_01, pl15_atck_02, pl15_atck_03, pl15_atck_04, pl15_atck_05,
	pl15_atck_06, pl15_atck_07, pl15_atck_08, pl15_atck_09, pl15_atck_10, pl15_atck_11,
	pl15_atck_12, pl15_atck_13, pl15_atck_14, pl15_atck_15, pl15_atck_16, pl15_atck_17,
	pl15_atck_18, pl15_atck_19, pl15_atck_20, pl15_nml_00, pl15_nml_00, pl15_nml_00,
	pl15_nml_00, pl15_nml_00, pl15_nml_00, pl15_nml_00, pl15_nml_00, pl15_nml_00,
	pl15_nml_00, pl15_nml_00, 0,
};

const Sint32 *const pl15_dm_tbl[] = {
	pl15_dm_00, pl15_dm_01, pl15_dm_02, pl15_dm_03, pl15_dm_04, pl15_dm_05,
	pl15_dm_06, pl15_dm_07, pl15_dm_08, pl15_dm_09, pl15_nml_21, pl15_nml_22,
	pl15_nml_23, pl15_nml_24, pl15_nml_25, pl15_nml_26, pl15_nml_27, pl15_nml_27,
	pl15_nml_27, pl15_dm_19, pl15_dm_20, pl15_dm_21, pl15_dm_22, pl15_dm_23,
	pl15_dm_24, pl15_dm_25, pl15_dm_26, pl15_dm_27, pl15_dm_19, pl15_dm_21,
	pl15_nml_30, pl15_nml_31, pl15_dm_32, pl15_dm_33, pl15_dm_34, pl15_nml_00,
	pl15_dm_36, pl15_dm_37, pl15_dm_37, pl15_dm_39, pl15_dm_39, pl15_dm_41,
	pl15_dm_42, pl15_dm_43, pl15_dm_44, pl15_nml_00, pl15_dm_46, pl15_dm_47,
	pl15_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl15_win0, pl15_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl15_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     1,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     2,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     3,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,     4,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     5,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     6,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl15_nml_01[] = {
	CG_FRAME(    24, FRAME_LOOP,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl15_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    10,     -1,   1,    0,   3,     0,   0,     0,  14,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    11,     -1,   1,    0,   3,     0,   0,     0,  42,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    12,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    13,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    15,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl15_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    16,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    17,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    18,     -1,   1,    0,   3,     0,   0,     0, 108,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    19,     -1,   1,    0,   3,     0,   0,     0,  74,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    21,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    22,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    23,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl15_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    41,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl15_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    40,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    41,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl15_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    43,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    44,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl15_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    46,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_15_loop ),
};

/* own 41: pl15_sp01, pl15_sp03_em */
const Sint32 pl15_own_41[] = {
	CG_FRAME(     2,          0,    0,    0,   142,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_42[] = {
	CG_FRAME(     2,          0,    0,    1,   143,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_43[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   144,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_15 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl15_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_16_loop ),
};

/* nml 17: pl15_sp62, pl15_sp78, pl15_sp79, pl_mv031, pl_mv033 */
const Sint32 pl15_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl15_nml_18[] = {
	CG_FRAME(    10,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    26,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    27,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    28,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl15_sp77, pl_to_ochi */
const Sint32 pl15_nml_51[] = {
	CG_FRAME(     6,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl15_nml_19[] = {
	CG_FRAME(    10,          0,    0,    0,    24,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    25,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    35,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_19_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    36,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    37,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl15_nml_20[] = {
	CG_FRAME(    10,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    39,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_20_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl15_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl15_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     1, 149,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     1, 155,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl15_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl15_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    52,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl15_nml_25[] = {
	CG_FRAME(    24, FRAME_LOOP,    0,    0,    53,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl15_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    53,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    52,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    52,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_26_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl15_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl15_catch1 */
const Sint32 pl15_nml_34[] = {
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl15_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,    57,     -1,  14,    0,   3,     0,   0,     0,  17,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    58, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    59,     -1,  14,    0,   3,     0,   0,     0,   2,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    60,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    61, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    62,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_37 ),
};

/* nml 38: pl15_sp91, pl_dash_ism1 */
const Sint32 pl15_nml_38[] = {
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl15_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl15_catch1 */
const Sint32 pl15_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl15_nml_30[] = {
	CG_FRAME(     1,          0,    0,    1,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    70,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    73,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    74,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    76,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_unused_00[] = {	/* nothing reaches it */
	0x00000c94,
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl15_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,    79,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    78,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    77,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    76,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    75,     -1,   5,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    74,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    72,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    71,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    70,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_31_loop ),
};

const Sint32 pl15_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   452,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   453,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   454,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   455,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   456,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   457,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   458,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   459,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   487,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   486,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   485,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   473,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   476,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   477,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   465,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   466,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   464,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_00 ),
};

const Sint32 pl15_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   451,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl15_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   451,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_01_loop ),
};

const Sint32 pl15_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   453,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   452,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl15_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   451,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl15_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   453,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   454,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   453,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   452,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl15_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   451,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_03_loop ),
};

const Sint32 pl15_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   455,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl15_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl15_dm_04_loop ),
};

const Sint32 pl15_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   456,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   456,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl15_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl15_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl15_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   457,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   458,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   457,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   456,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl15_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   455,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl15_dm_06_loop ),
};

const Sint32 pl15_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   460,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl15_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   460,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl15_dm_07_loop ),
};

const Sint32 pl15_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   462,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl15_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   460,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl15_dm_08_loop ),
};

const Sint32 pl15_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   462,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   463,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   462,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   461,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl15_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   460,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl15_dm_09_loop ),
};

const Sint32 pl15_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   457,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl15_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl15_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl15_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl15_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl15_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl15_dm_21[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   474,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl15_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl15_dm_22[] = {
	CG_FRAME(     3,          0,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   476,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl15_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   477,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl15_dm_27 ),
};

const Sint32 pl15_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   459,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   459,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_32_loop ),
};

const Sint32 pl15_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   457,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl15_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl15_dm_33_loop ),
};

/* dm 43: pl_dm10 */
const Sint32 pl15_dm_43[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    0,   5,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl15_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   2,    0,   5,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    87,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    88,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    47,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl15_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   1,    0,   5,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   465,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   467,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_23_loop ),
};

const Sint32 pl15_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   464,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   475,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   476,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl15_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   468,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl15_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl15_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   470,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl15_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   471,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl15_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   472,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl15_dm_42 ),
};

const Sint32 pl15_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   469,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    34,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    33,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    29,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_24_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    30,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    31,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl15_dm_26[] = {
	CG_FRAME(     9,          0,    0,    0,   478,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   479,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   480,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   481,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   483,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl15_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    40,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    40,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl15_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   489, 0x1340,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    48,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    40,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    40,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl15_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   452,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   489, 0x1340,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0, 156,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   475, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   476,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl15_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   477,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl15_dm_48_loop ),
};

const Sint32 pl15_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   257, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   258,     -1,  28,    1,   0,     0,   0,     0, 110,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   259,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   257, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   258,     -1,  28,    2,   0,     0,   0,     0, 110,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   259,     -1,  28,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x1224,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,  29,    5,   0,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   268,     -1,  30,   39,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   269,     -1,  30,    0,   3,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   270,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   271,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   272,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_03[] = {
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   280, 0x1224,  31,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  55,    6,   4,     0,   0,     0, 213,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  55,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   283,     -1,  55,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   284,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   273, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   274,     -1,  32,    3,   4,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,  32,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   278,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287, 0x1123,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   288,     -1,  33,    4,   4,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289,     -1,  33,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_06[] = {
	CG_FRAME(     3,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   292,     -1,   1,    0,   0,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   24,    0,   294, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   295,     -1,  34,    7,   4,     0,   0,     0, 208,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   296,     -1,  34,    7,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   297,     -1,  34,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,  -16,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -20,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl15_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   292,     -1,   1,    0,   0,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   24,    0,   294, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   295,     -1,  34,    8,   4,     0,   0,     0, 208,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   296,     -1,  34,    7,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   297,     -1,  34,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,  -16,    0,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,  -20,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl15_sit_p00 */
const Sint32 pl15_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   299, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   300,     -1,  35,    9,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   301,     -1,  35,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   302,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   302,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl15_sit_p00 */
const Sint32 pl15_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  57,    0,   0,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305, 0x1224,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,  36,   11,   4,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307,     -1,  36,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   308,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   2,    0,   3,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl15_sit_k00 */
const Sint32 pl15_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   311, 0x1123,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   312,     -1,  37,   10,   0,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   313,     -1,  37,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   311,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl15_sit_k00 */
const Sint32 pl15_atck_11[] = {
	CG_FRAME(     1,          0,    0,    0,   314,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   315,     -1,   2,    0,   0,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x1224,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   317,     -1,  38,   12,   0,     0,   0,     0, 213,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,  38,    0,   3,     0,   0,     0, 213,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   318,     -1,  38,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   319,     -1,  38,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   320,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   321,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   321,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl15_jatck_set */
const Sint32 pl15_atck_12[] = {
	CG_FRAME(     5,          0,    0,    0,   322, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,  39,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  39,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  39,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 16: pl15_jatck_set */
const Sint32 pl15_atck_16[] = {
	CG_FRAME(     5,          0,    0,    0,   322, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323,     -1,  39,   17,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  39,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325,     -1,  39,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  39,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 13: pl15_jatck_set */
const Sint32 pl15_atck_13[] = {
	CG_FRAME(     5,          0,    0,    0,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1224,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  40,   15,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  40,   15,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 17: pl15_jatck_set */
const Sint32 pl15_atck_17[] = {
	CG_FRAME(     5,          0,    0,    0,   326,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1224,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   328,     -1,  40,   19,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  40,   19,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   331,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 14: pl15_jatck_set */
const Sint32 pl15_atck_14[] = {
	CG_FRAME(     5,          0,    0,    0,   332, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,  41,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,  41,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,  41,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   332,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 18: pl15_jatck_set */
const Sint32 pl15_atck_18[] = {
	CG_FRAME(     5,          0,    0,    0,   332, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   333,     -1,  41,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,  41,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336,     -1,  41,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,  41,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   332,     -1,  41,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 15: pl15_jatck_set */
const Sint32 pl15_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  42,   16,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  42,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* atck 19: pl15_jatck_set */
const Sint32 pl15_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  42,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  42,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

const Sint32 pl15_atck_20[] = {
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   16,    0,   341,     -1,   1,    0,   0,     0,   0,     0, 116,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   342,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343, 0x3025,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    7,    0,   345, 0x1024,  56,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   346,     -1,  56,   40,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -7,    1,   347,     -1,  56,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -8,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -8,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 36: pl15_appear0 */
const Sint32 pl15_nml_36[] = {
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221, 0xf005,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   223, 0x1023,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   9,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232, 0x1023,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   233, 0x302d,   1,    0,   3,     0,   0,     0, 209,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   236, 0x1023,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237, 0x302d,   1,    0,   3,     0,   0,     0, 111,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0, 107,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245, 0x1023,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   245, 0x302d,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   255,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: pl15_appear0 */
const Sint32 pl15_nml_64[] = {
	CG_FRAME(     8,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    0,   154, 0xf001,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1021,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423, 0x3009,   1,    0,   3,     0,   0,     0, 170,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 65: pl15_appear0 */
const Sint32 pl15_nml_65[] = {
	CG_FRAME(    16,          0,    0,    0,    94,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,  32,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   104, 0x1024,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   422, 0xf000,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422, 0x1021,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0, 170,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl15_nml_39[] = {
	CG_FRAME(     2,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   425,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl15_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

const Sint32 pl15_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   421,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   422,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   421, 0x1021,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   110, 0x3014,   1,    0,   3,     0,   0,     0, 164,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_44_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_44_loop ),
};

const Sint32 pl15_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   3,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   136, 0x302c,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_nml_45_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl15_nml_42[] = {
	CG_FRAME(    16,          0,    0,    0,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   489, 0x1340,   1,    0,   3,     0,   0,     0, 163,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   490,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   491,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl15_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

const Sint32 pl15_own_00[] = {
	CG_FRAME(     3,          0,    0,    1,    70, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   390,     -1,   1,    0,   0,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x3028,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  44,   21,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   396,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_01[] = {
	CG_FRAME(     3,          0,    0,    1,    70, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   390,     -1,   1,    0,   0,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   392, 0x3028,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   393,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   394,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   395,     -1,  44,   22,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   396,     -1,  44,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 28: pl15_sp12 (28 + atck_level) */
const Sint32 pl15_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  45,   23,   4,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,  45,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   399,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_29[] = {
	CG_FRAME(     3,          0,    0,    0,   397,     -1,  45,   24,   4,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   398,     -1,  45,    0,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   399,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   400,     -1,  45,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 2: pl15_sp20 (2 + atck_level) */
const Sint32 pl15_own_02[] = {
	CG_FRAME(     4,          0,    0,    1,    63, 0x301b,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   401,     -1,   3,   25,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   402, 0x3029,  47,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   403,     -1,  47,   27,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   404,     -1,  47,   28,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

const Sint32 pl15_own_03[] = {
	CG_FRAME(     4,          0,    0,    1,    63, 0x301b,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   401,     -1,   9,   29,   0,     0,   0,     0, 126,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   402, 0x3029,  47,   30,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   403,     -1,  47,   31,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   404,     -1,  47,   32,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* own 4: pl15_sp23 */
const Sint32 pl15_own_04[] = {
	CG_FRAME(     4,          0,    0,    0,   408,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409, 0x302a,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  47,   52,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* own 30: pl15_sp2_sub (30 + atck_level) */
const Sint32 pl15_own_30[] = {
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,     7,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 33: pl15_sp70 (33 + atck_level) */
const Sint32 pl15_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   420, 0x301f,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   421,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   422,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   423,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   424,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    1,   425,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    62, 0x302b,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    62,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   426,     -1,  49,   55,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   427,     -1,  49,   55,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_33_loop ),
};

/* own 45: pl15_sp74 */
const Sint32 pl15_own_45[] = {
	CG_FRAME(     1,          0,    0,    0,   257, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   258,     -1,   1,   58,   0,     0,   0,     0, 110,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   259, 0x3020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   273, 0x1023,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   274,     -1,   1,   59,   0,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,   60,   0,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   263, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   264,     -1,   1,   61,   4,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   265,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   267, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   268,     -1,   1,   62,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   272,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   279,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   280, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   281,     -1,   1,   63,   0,     0,   0,     0, 213,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   292,     -1,   1,    0,   0,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   24,    0,   294, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   295,     -1,   1,   64,   0,     0,   0,     0, 208,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   297,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,  -16,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,  -20,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299, 0x1020,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   300,     -1,   2,   65,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   301,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   302,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311, 0x1023,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   312,     -1,   2,   66,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   313,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   304,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   305, 0x1024,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   306,     -1,   2,   67,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   309,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   310,     -1,   2,    0,   0,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    41,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_56[] = {
	CG_FRAME(     1,          0,    0,    0,   257, 0x1020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   258,     -1,   1,  109,   0,     0,   0,     0, 110,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   259, 0x3020,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   273, 0x1023,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   274,     -1,   1,  110,   0,     0,   0,     0, 123,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   275,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   276,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   287, 0x1023,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   288,     -1,   1,  111,   0,     0,   0,     0, 211,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   263, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   264,     -1,   1,  112,   4,     0,   0,     0, 126,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   265,     -1,   1,    0,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   266,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   267, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   268,     -1,   1,  113,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0, 209,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   270,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   271,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   272,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   279,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   280, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   281,     -1,   1,  114,   0,     0,   0,     0, 213,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   282,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   283,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   286,     -1,   1,    0,   0,     0,   0,     0, 168,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   292,     -1,   1,    0,   0,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   24,    0,   294, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   295,     -1,   1,  115,   0,     0,   0,     0, 208,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   297,     -1,   1,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,  -16,    0,   298,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,  -20,    0,   285,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299, 0x1020,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   300,     -1,   2,  116,   0,     0,   0,     0, 126,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   301,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   302,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   299,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311, 0x1023,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   312,     -1,   2,  117,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   313,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   303,     -1,   2,    0,   0,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   304,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   305, 0x1024,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   306,     -1,   2,  118,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   307,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   308,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   309,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   310,     -1,   2,    0,   0,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    41,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    41,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 50: pl15_sp76 (50 + atck_level) */
const Sint32 pl15_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x3029,   3,   56,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   401, 0x3021,   3,   56,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,   3,   57,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   3,   73,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   3,   74,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_51[] = {
	CG_FRAME(     2,          0,    0,    0,    63,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x3029,   3,  127,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x3008,   3,  127,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,   3,  127,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   3,  128,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,   3,  129,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    32,     -1,   3,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x3029,   3,  123,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   401, 0x3021,   3,  123,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,   3,  124,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   3,  125,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   404,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x302a,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x3009,  47,   82,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3008,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   412,     -1,  48,   83,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416, 0x3009,  48,   83,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412, 0x300c,  48,   84,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    9,   415,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x3029,   3,  119,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401, 0x301e,   3,  119,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,   3,  120,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,   3,  121,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   404,     -1,   3,  121,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   405,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,   407,     -1,   3,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   408,     -1,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   409, 0x302a,  47,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410,     -1,  47,   85,   4,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    29,     -1,  47,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 36: pl15_sp74 (36 + atck_level) */
const Sint32 pl15_own_36[] = {
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     7,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 39: pl15_sp60 (39 + atck_level) */
const Sint32 pl15_own_39[] = {
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411, 0x3018,  11,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   412,     -1,  48,   46,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  48,   47,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   439,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    9,   440,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    29,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

const Sint32 pl15_own_40[] = {
	CG_FRAME(     4,          0,    0,    0,    41,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   411, 0x3018,  11,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   412,     -1,  48,   48,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  48,   49,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   419, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   412,     -1,  48,   53,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   414,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    9,   415,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    28,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* own 47: pl15_spa0 (47 + atck_level) */
const Sint32 pl15_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   420, 0x3024,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   421,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   422,     -1,   9,    0,   0,     0,   0,     0, 170,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   423,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   424,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    1,   425,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303, 0x300c,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305, 0x1024,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  36,   69,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  36,   69,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   308,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   420, 0x3024,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   421,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   422,     -1,   9,    0,   0,     0,   0,     0, 170,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   423,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   424,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    1,   425,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303, 0x300c,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305, 0x1024,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  36,   70,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  36,   70,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   308,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   420, 0x3024,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   421,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   422,     -1,   9,    0,   0,     0,   0,     0, 170,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   423,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   424,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    1,   425,     -1,   9,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303, 0x300c,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   305, 0x1024,  57,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  36,   71,   0,     0,   0,     0, 209,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  36,   71,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   308,     -1,  36,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   1,    0,   3,     0,   0,     0,  11,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl15_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0, 113,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl15_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   441,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   442,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl15_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   261,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 6: pl15_nage00 */
const Sint32 pl15_own_06[] = {
	CG_FRAME(     8,          0,    0,    0,   443,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   444,     -1,   1,    0,   3,     0,   0,     0, 111,    112,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   445, 0x300c,   1,    0,   3,     0,   0,     0,   0,    112,     3,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   447,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     4,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   450,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 7: pl15_nage10 */
const Sint32 pl15_own_07[] = {
	CG_FRAME(    10,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     5,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   3,     0,   0,     0, 111,    112,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264, 0x3008,   1,    0,   3,     0,   0,     0, 126,    112,     7,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264, 0x1023,   1,    0,   3,     0,   0,     0, 126,    112,     8,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   265, 0x1004,   1,    0,   3,     0,   0,     0,   0,    112,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   266,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     6,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267, 0x3008,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267, 0x1024,   1,    0,   3,     0,   0,     0,   0,    112,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   268, 0x1004,   1,    0,   3,     0,   0,     0,  40,    112,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0, 209,    112,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270, 0x1024,   1,    0,   3,     0,   0,     0,   0,    112,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   270, 0x3009,   1,    0,   3,     0,   0,     0,   0,    112,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   367, 0x1004,   1,    0,   3,     0,   0,     0,   0,    112,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   368,     -1,   1,    0,   3,     0,   0,     0,  13,    112,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   3,     0,   0,     0,   0,    112,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 8: pl15_sp80 */
const Sint32 pl15_own_08[] = {
	CG_FRAME(     8,          0,    0,    0,    27, 0x3022,  11,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    2,    27,     -1,  11,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   388, 0x302a,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   387,     -1,   3,   54,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_08_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   387,     -1,  46,   54,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_08_loop ),
};

/* own 44: pl15_sp8_rate_sub, pl15_sp8_g */
const Sint32 pl15_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 9: pl15_sp83 (9 + atck_level) */
const Sint32 pl15_own_09[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x3021,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   50,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   50,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   51,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   51,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   411,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   411,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_10[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x3021,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   78,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   78,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   79,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   79,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   411,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   411,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_11[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x3021,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,  104,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,  104,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,  105,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,  105,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   411,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   411,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 12: pl15_sp84 (12 + atck_level) */
const Sint32 pl15_own_12[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x300f,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   86,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   89,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   87,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   90,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430, 0x3029,  54,   88,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   403,     -1,  54,   91,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x3021,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   437,     -1,  54,  122,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   440,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   440,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

const Sint32 pl15_own_13[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   92,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403, 0x3023,  54,   93,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   92,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,   93,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   92,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,   93,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   92,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,   93,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   94,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,   95,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   407,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   434,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   436, 0x301e,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   437,     -1,  54,  126,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   438,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   440,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   440,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

const Sint32 pl15_own_14[] = {
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   98,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403, 0x3023,  54,  101,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   98,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,  101,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   429, 0x1024,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   430, 0x3029,  54,   98,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,  54,  101,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   406,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   432,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   433,     -1,  54,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  48,   96,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  48,   96,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412,     -1,  48,   96,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   415, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   416,     -1,  48,  107,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   417,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   418,     -1,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419, 0x1024,  48,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   412,     -1,  48,  108,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   414,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   415,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    28,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    28,     -1,  48,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_51 ),
};

/* own 53: pl15_sp83 */
const Sint32 pl15_own_53[] = {
	CG_FRAME(     6,          0,    0,    0,    38,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    39,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    32,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    29,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_53_loop[] = {
	CG_FRAME(     6,          0,    0,    0,    30,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    31,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_53_loop ),
};

/* own 15: pl15_sp00, pl15_sp02_em */
const Sint32 pl15_own_15[] = {
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_15 ),
};

/* own 16: pl15_sp01, pl15_sp03_em */
const Sint32 pl15_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

/* own 17: pl15_sp30 (17 + atck_level) */
const Sint32 pl15_own_17[] = {
	CG_FRAME(     1,          0,    0,    0,   286, 0x3019,   1,    0,   0,     0,   0,     0,  11,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   380,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   381,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    2,   383,     -1,   1,    0,   0,     0,   0,     0, 111,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   384,     -1,   1,   33,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,   385,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -12,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -12,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,   -8,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

const Sint32 pl15_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   286, 0x3019,   1,    0,   0,     0,   0,     0,  11,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   380,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    8,    0,   381,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    2,   383,     -1,   1,    0,   0,     0,   0,     0, 111,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    3,   384,     -1,   1,   34,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   385,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -12,    0,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,  -12,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,   -8,    0,   291,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_nml_00 ),
};

const Sint32 pl15_own_19[] = {
	CG_FRAME(     8,          0,    0,    0,   385,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,   16,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_15 ),
};

/* own 20: pl15_sp01, pl15_sp03_em */
const Sint32 pl15_own_20[] = {
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   351,     -1,   3,    0,   0,     0,   0,     0, 111,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   352, 0x300c,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   352, 0x1024,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   353,     -1,  53,   41,   4,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   354,     -1,  53,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   355, 0x1340,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 21: pl15_sp01, pl15_sp03_em */
const Sint32 pl15_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    8,    0,   358,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   359,     -1,   1,    0,   0,     0,   0,     0, 114,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   360, 0x3025,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    9,    0,   361, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  52,   42,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    4,    0,   363,     -1,  52,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    5,    0,   364,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   10,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   365,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 22: pl15_sp01, pl15_sp03_em */
const Sint32 pl15_own_22[] = {
	CG_FRAME(     6,          0,    0,    0,   366,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   21,    0,   367, 0x1024,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   22,    0,   368, 0x3008,  51,   43,   4,     0,   0,     0, 126,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  51,   43,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   369,     -1,  51,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   370,     -1,  51,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   371,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   372,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   373,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   10,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   374,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 23: pl15_sp40 (23 + atck_level) */
const Sint32 pl15_own_23[] = {
	CG_FRAME(     8,          0,    0,    0,   388, 0x301c,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   387, 0x302a,  50,   35,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_23_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,   10,    0,   389,     -1,  50,   36,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   387,     -1,  50,   35,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_23_loop ),
};

const Sint32 pl15_own_24[] = {
	CG_FRAME(    10,          0,    0,    0,   388, 0x301c,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   387, 0x302a,  50,   37,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_24_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,   10,    0,   389,     -1,  50,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  50,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   387,     -1,  50,   37,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_24_loop ),
};

/* own 25: pl15_sp42 */
const Sint32 pl15_own_25[] = {
	CG_FRAME(     6,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl15_own_26[] = {
	CG_FRAME(     6,          0,   10,    0,   378,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   11,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    7,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_15 ),
};

const Sint32 pl15_own_27[] = {
	CG_FRAME(     7,          0,    0,    0,   375,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    5,    0,   376,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    5,    0,   377,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl15_own_15 ),
};

/* own 32: pl15_sp50 */
const Sint32 pl15_own_32[] = {
	CG_FRAME(     4,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    91, 0x3011,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};
