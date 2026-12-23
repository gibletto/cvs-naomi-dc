/* Terry Bogard (fighter 18): the animations, PL12_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl12_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl12_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl12.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl12_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl12_shot_NN, pl12_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl12_hit.c)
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

extern const Sint32 pl12_nml_00[], pl12_nml_01[], pl12_nml_02[], pl12_nml_03[], pl12_nml_04[], pl12_nml_05[],
	pl12_nml_06[], pl12_nml_06_loop[], pl12_nml_07[], pl12_nml_08[], pl12_nml_09[], pl12_nml_09_loop[],
	pl12_nml_10[], pl12_nml_11[], pl12_nml_12[], pl12_nml_12_loop[], pl12_nml_16[], pl12_nml_16_loop[],
	pl12_nml_17[], pl12_nml_17_loop[], pl12_nml_18[], pl12_nml_51[], pl12_nml_19[], pl12_nml_19_loop[],
	pl12_nml_20[], pl12_nml_20_loop[], pl12_nml_32[], pl12_nml_34[], pl12_nml_37[], pl12_nml_38[],
	pl12_nml_33[], pl12_nml_35[], pl12_nml_30[], pl12_nml_30_loop[], pl12_nml_31[], pl12_nml_31_loop[],
	pl12_nml_36[], pl12_nml_64[], pl12_nml_65[], pl12_nml_66[], pl12_nml_67[], pl12_nml_68[], pl12_nml_44[],
	pl12_nml_44_loop[], pl12_nml_45[], pl12_nml_42[], pl12_nml_13[], pl12_nml_14[], pl12_nml_15[],
	pl12_nml_15_loop[], pl12_nml_21[], pl12_nml_22[], pl12_nml_23[], pl12_nml_23_loop[], pl12_nml_24[],
	pl12_nml_25[], pl12_nml_26[], pl12_nml_26_loop[], pl12_nml_27[], pl12_dm_00[], pl12_dm_01[],
	pl12_dm_01_loop[], pl12_dm_02[], pl12_dm_02_loop[], pl12_dm_03[], pl12_dm_03_loop[], pl12_dm_04[],
	pl12_dm_04_loop[], pl12_dm_05[], pl12_dm_05_loop[], pl12_dm_06[], pl12_dm_06_loop[], pl12_dm_07[],
	pl12_dm_07_loop[], pl12_dm_08[], pl12_dm_08_loop[], pl12_dm_09[], pl12_dm_09_loop[], pl12_dm_34[],
	pl12_dm_19[], pl12_dm_19_loop[], pl12_dm_20[], pl12_dm_21[], pl12_dm_22[], pl12_dm_27[], pl12_dm_32[],
	pl12_dm_32_loop[], pl12_dm_33[], pl12_dm_33_loop[], pl12_dm_43[], pl12_dm_44[], pl12_nml_52[],
	pl12_dm_23[], pl12_dm_23_loop[], pl12_dm_46[], pl12_dm_36[], pl12_dm_37[], pl12_dm_39[], pl12_dm_41[],
	pl12_dm_42[], pl12_dm_24[], pl12_dm_26[], pl12_dm_25[], pl12_dm_25_loop[], pl12_dm_47[], pl12_dm_47_loop[],
	pl12_dm_48[], pl12_dm_48_loop[], pl12_atck_00[], pl12_atck_01[], pl12_atck_02[], pl12_atck_03[],
	pl12_atck_04[], pl12_atck_05[], pl12_atck_06[], pl12_atck_07[], pl12_atck_08[], pl12_atck_09[],
	pl12_atck_10[], pl12_atck_11[], pl12_atck_20[], pl12_atck_12[], pl12_atck_13[], pl12_atck_14[],
	pl12_atck_15[], pl12_nml_39[], pl12_nml_39_loop[], pl12_nml_40[], pl12_own_00[], pl12_own_00_loop[],
	pl12_own_01[], pl12_own_01_loop[], pl12_nml_54[], pl12_nml_55[], pl12_nml_56[], pl12_own_02[],
	pl12_own_02_loop[], pl12_own_03[], pl12_own_03_loop[], pl12_own_04[], pl12_own_04_loop[], pl12_own_05[],
	pl12_own_05_loop[], pl12_own_06[], pl12_own_29[], pl12_own_29_loop[], pl12_own_30[], pl12_own_30_loop[],
	pl12_own_31[], pl12_own_31_loop[], pl12_own_08[], pl12_own_08_loop[], pl12_own_09[], pl12_own_09_loop[],
	pl12_own_10[], pl12_own_11[], pl12_own_12[], pl12_own_13[], pl12_own_14[], pl12_own_15[], pl12_own_17[],
	pl12_own_17_loop[], pl12_own_18[], pl12_own_18_loop[], pl12_own_19[], pl12_own_19_loop[], pl12_own_20[],
	pl12_own_20_loop[], pl12_own_21[], pl12_own_33[], pl12_own_34[], pl12_own_22[], pl12_own_22_loop[],
	pl12_own_38[], pl12_own_38_loop[], pl12_own_23[], pl12_own_24[], pl12_own_25[], pl12_own_25_loop[],
	pl12_own_26[], pl12_own_26_loop[], pl12_own_27[], pl12_nml_50[], pl12_shot_00[], pl12_shot_01[],
	pl12_shot_02[], pl12_shot_03[], pl12_shot_04[], pl12_shot_05[], pl12_shot_06[], pl12_shot_07[],
	pl12_shot_09[], pl12_shot_09_loop[], pl12_shot_10[], pl12_shot_10_loop[], pl12_ef_00[], pl12_ef_02[],
	pl12_ef_03[], pl12_ef_04[], pl12_ef_10[], pl12_ef_17[], pl12_ef_18[];
extern const Sint32 *const pl12_unk_04[], *const pl12_nml_tbl[], *const pl12_own_tbl[], *const pl12_atck_tbl[],
	*const pl12_dm_tbl[], *const pl12_shot_tbl[], *const pl12_ef_tbl[];
extern const Sint32 *const *const pl12_grp_tbl[];
extern const void *const pl12_char_head[];

const void *const pl12_char_head[] = {
	pl12_grp_tbl, pl12_unk_04, pl12_shot_tbl, pl12_ef_tbl,
};

const Sint32 *const pl12_unk_04[] = {
	pl12_own_00, pl12_own_01, 0,
};

const Sint32 *const *const pl12_grp_tbl[] = {
	pl12_nml_tbl, pl12_dm_tbl, pl12_own_tbl, pl12_atck_tbl, pl12_nml_tbl, pl12_dm_tbl,
	pl12_own_tbl, pl12_atck_tbl, pl12_nml_tbl, pl12_dm_tbl, pl12_own_tbl, pl12_atck_tbl,
};

const Sint32 *const pl12_nml_tbl[] = {
	pl12_nml_00, pl12_nml_01, pl12_nml_02, pl12_nml_03, pl12_nml_04, pl12_nml_05,
	pl12_nml_06, pl12_nml_07, pl12_nml_08, pl12_nml_09, pl12_nml_10, pl12_nml_11,
	pl12_nml_12, pl12_nml_13, pl12_nml_14, pl12_nml_15, pl12_nml_16, pl12_nml_17,
	pl12_nml_18, pl12_nml_19, pl12_nml_20, pl12_nml_21, pl12_nml_22, pl12_nml_23,
	pl12_nml_24, pl12_nml_25, pl12_nml_26, pl12_nml_27, pl12_nml_27, pl12_nml_27,
	pl12_nml_30, pl12_nml_31, pl12_nml_32, pl12_nml_33, pl12_nml_34, pl12_nml_35,
	pl12_nml_36, pl12_nml_37, pl12_nml_38, pl12_nml_39, pl12_nml_40, pl12_nml_02,
	pl12_nml_42, pl12_nml_42, pl12_nml_44, pl12_nml_45, pl12_nml_44, pl12_nml_45,
	pl12_nml_44, pl12_nml_45, pl12_nml_50, pl12_nml_51, pl12_nml_52, pl12_nml_52,
	pl12_nml_54, pl12_nml_55, pl12_nml_56, pl12_nml_56, pl12_nml_50, pl12_nml_50,
	pl12_nml_00, pl12_nml_00, pl12_nml_00, pl12_nml_00, pl12_nml_64, pl12_nml_65,
	pl12_nml_66, pl12_nml_67, pl12_nml_68, 0,
};

const Sint32 *const pl12_own_tbl[] = {
	pl12_own_00, pl12_own_01, pl12_own_02, pl12_own_03, pl12_own_04, pl12_own_05,
	pl12_own_06, pl12_own_06, pl12_own_08, pl12_own_09, pl12_own_10, pl12_own_11,
	pl12_own_12, pl12_own_13, pl12_own_14, pl12_own_15, pl12_nml_56, pl12_own_17,
	pl12_own_18, pl12_own_19, pl12_own_20, pl12_own_21, pl12_own_22, pl12_own_23,
	pl12_own_24, pl12_own_25, pl12_own_26, pl12_own_27, pl12_own_27, pl12_own_29,
	pl12_own_30, pl12_own_31, pl12_own_21, pl12_own_33, pl12_own_34, pl12_own_22,
	pl12_own_22, pl12_own_22, pl12_own_38, pl12_own_38, pl12_own_38, pl12_nml_00,
	pl12_nml_00, pl12_nml_00, 0,
};

const Sint32 *const pl12_atck_tbl[] = {
	pl12_atck_00, pl12_atck_01, pl12_atck_02, pl12_atck_03, pl12_atck_04, pl12_atck_05,
	pl12_atck_06, pl12_atck_07, pl12_atck_08, pl12_atck_09, pl12_atck_10, pl12_atck_11,
	pl12_atck_12, pl12_atck_13, pl12_atck_14, pl12_atck_15, pl12_atck_12, pl12_atck_13,
	pl12_atck_14, pl12_atck_15, pl12_atck_20, pl12_nml_00, pl12_nml_00, pl12_nml_00,
	pl12_nml_00, pl12_nml_00, pl12_nml_00, pl12_nml_00, pl12_nml_00, pl12_nml_00,
	pl12_nml_00, pl12_nml_00, 0,
};

const Sint32 *const pl12_dm_tbl[] = {
	pl12_dm_00, pl12_dm_01, pl12_dm_02, pl12_dm_03, pl12_dm_04, pl12_dm_05,
	pl12_dm_06, pl12_dm_07, pl12_dm_08, pl12_dm_09, pl12_nml_21, pl12_nml_22,
	pl12_nml_23, pl12_nml_24, pl12_nml_25, pl12_nml_26, pl12_nml_27, pl12_nml_27,
	pl12_nml_27, pl12_dm_19, pl12_dm_20, pl12_dm_21, pl12_dm_22, pl12_dm_23,
	pl12_dm_24, pl12_dm_25, pl12_dm_26, pl12_dm_27, pl12_dm_19, pl12_dm_21,
	pl12_nml_30, pl12_nml_31, pl12_dm_32, pl12_dm_33, pl12_dm_34, pl12_nml_00,
	pl12_dm_36, pl12_dm_37, pl12_dm_37, pl12_dm_39, pl12_dm_39, pl12_dm_41,
	pl12_dm_42, pl12_dm_43, pl12_dm_44, pl12_nml_00, pl12_dm_46, pl12_dm_47,
	pl12_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl12_win0, pl12_appear1, vs01_appear1, vs16_appear1, vs17_appear3, pl_init, pl_mv000,
   plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl12_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    48,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    49,     -1,   1,    0,   3,     0,   0,     0, 148,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl12_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    53,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl12_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,  21,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   5,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl12_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0, 115,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   1,    0,   3,     0,   0,     0,  99,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl12_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    53,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl12_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    82,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    53,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    53,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl12_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    41,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_12_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl12_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl12_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl12_nml_18[] = {
	CG_FRAME(    10,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl12_nml_51[] = {
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl12_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    80,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_19_loop[] = {
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl12_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    80,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_20_loop[] = {
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl12_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl12_spb1 */
const Sint32 pl12_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl12_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   100,     -1,  14,    0,   3,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   102,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   103,     -1,  14,    0,   3,     0,   0,     0,  25,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   104, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   105,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_37 ),
};

/* nml 38: pl12_sp93, pl12_spc1, pl_dash_ism1 */
const Sint32 pl12_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,   106,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl12_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl12_spb1 */
const Sint32 pl12_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    99,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl12_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   121,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   122,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   123,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   124,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   125,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl12_nml_31[] = {
	CG_FRAME(     4,          0,    0,    1,   129,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,  13,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   135,     -1,  13,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    82,     -1,   5,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_31_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    1,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_31_loop ),
};

/* nml 36: pl12_appear0 */
const Sint32 pl12_nml_36[] = {
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   148, 0xf000,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0, 152,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0, 155,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 64: vs16_appear0 */
const Sint32 pl12_nml_64[] = {
	CG_FRAME(    56,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177, 0xf001,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 65: vs01_appear0 */
const Sint32 pl12_nml_65[] = {
	CG_FRAME(    60,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   182,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0, 146,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0, 157,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 66: vs17_appear0 */
const Sint32 pl12_nml_66[] = {
	CG_FRAME(  -112,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    25,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   350,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352, 0x3009,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   354, 0x1334,   1,    0,   1,     0,   0,     0, 168,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   355,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,   356,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 67: vs17_appear1 */
const Sint32 pl12_nml_67[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   1,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0, 156,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_67 ),
};

/* nml 68: vs17_appear2 */
const Sint32 pl12_nml_68[] = {
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    81,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     1,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

const Sint32 pl12_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,   152, 0x3012,   1,    0,   3,     0,   0,     0,  17,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 144,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   155, 0x302b,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    5,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_44_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     1,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_44_loop ),
};

const Sint32 pl12_nml_45[] = {
	CG_FRAME(     8,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168, 0x302b,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   168, 0x302b,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0, 127,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   172, 0x3014,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl12_nml_42[] = {
	CG_FRAME(    12,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    91,     -1,   1,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
};

/* nml 13: pl_turn_set */
const Sint32 pl12_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    87,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    88,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    88,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_15_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl12_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl12_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     1, 148,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     1, 156,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl12_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    93,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    92,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl12_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl12_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    95,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl12_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    95,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_26_loop ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl12_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_27 ),
};

const Sint32 pl12_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   393,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   394,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   395,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   396,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   397,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   398,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   421,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   422,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   423,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   424,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   407,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   408,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   409,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   410,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   411,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   412,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   413,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   414,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   415,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   415,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   415,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   404,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   405,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   406,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_00 ),
};

const Sint32 pl12_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   390,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl12_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   390,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_01_loop ),
};

const Sint32 pl12_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   392,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   391,     -1,  21,    0,  22,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl12_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   390,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl12_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   392,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   393,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   392,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   391,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl12_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   390,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_03_loop ),
};

const Sint32 pl12_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   394,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl12_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   394,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl12_dm_04_loop ),
};

const Sint32 pl12_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   396,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   395,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl12_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   394,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl12_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl12_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   396,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   397,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   396,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   395,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl12_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   394,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl12_dm_06_loop ),
};

const Sint32 pl12_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   399,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl12_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   399,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl12_dm_07_loop ),
};

const Sint32 pl12_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   401,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl12_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   399,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl12_dm_08_loop ),
};

const Sint32 pl12_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   402,     -1,  31,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   401,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl12_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   399,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl12_dm_09_loop ),
};

const Sint32 pl12_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   396,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl12_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   408,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl12_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   409,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl12_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl12_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   415,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl12_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl12_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   412,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   413,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl12_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl12_dm_27[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    89,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl12_dm_27 ),
};

const Sint32 pl12_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   398,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   398,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_32_loop ),
};

const Sint32 pl12_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   396,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   421,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl12_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   410,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl12_dm_33_loop ),
};

/* dm 43: pl_dm10 */
const Sint32 pl12_dm_43[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl12_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set */
const Sint32 pl12_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    93,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,  21,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   404,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   405,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   406,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_23_loop ),
};

const Sint32 pl12_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   403,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   413,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   414,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl12_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   407,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl12_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   408,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl12_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   409,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl12_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl12_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   411,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl12_dm_42 ),
};

const Sint32 pl12_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   408,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    79,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    78,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    75,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl12_dm_26[] = {
	CG_FRAME(    11,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   420,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   419,     -1,   1,    0,   3,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(    11, FRAME_LOOP,    0,    0,   418,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl12_dm_25[] = {
	CG_FRAME(     8,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl12_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   390,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   425,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   426, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   428,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   413, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    89,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    82,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl12_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   390,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   425,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   426, 0x1340,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   428,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   413, 0x1333,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl12_dm_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    89,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl12_dm_48_loop ),
};

/* atck 0: pl12_nml_p00 */
const Sint32 pl12_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   199, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   200,     -1,   1,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   201,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   202,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 1: pl12_nml_p00 */
const Sint32 pl12_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   221, 0x1120,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   222,     -1,  46,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   223,     -1,  46,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   224,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 2: pl12_nml_p00 */
const Sint32 pl12_atck_02[] = {
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   1,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   206,     -1,  16,    4,   4,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,  16,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   208,     -1,  16,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   209,     -1,  16,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 3: pl12_nml_p00 */
const Sint32 pl12_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   225,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   226, 0x1221,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   227,     -1,  32,   15,   4,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  32,   15,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,  32,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl12_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   212, 0x1123,  17,    0,   0,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   213,     -1,  17,    5,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   214,     -1,  17,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl12_atck_05[] = {
	CG_FRAME(     3,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1123,  18,    0,   0,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   233,     -1,  19,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   234,     -1,  19,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   235,     -1,  18,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl12_atck_06[] = {
	CG_FRAME(     1,          0,    0,    0,   211,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   212,     -1,  33,    0,   0,     0,   0,     0,  13,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216, 0x1224,  33,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   217,     -1,  34,    7,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   218,     -1,  34,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  34,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   220,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   214,     -1,  33,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl12_atck_07[] = {
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   237,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    0,   238,     -1,   1,    0,   0,     0,   0,     0,   1,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240, 0x1224,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,  35,    8,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,  35,    8,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  35,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,  36,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* atck 8: pl12_sit_p00 */
const Sint32 pl12_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   247, 0x1120,  37,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   248,     -1,  55,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   249,     -1,  55,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   250,     -1,  37,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   250,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 9: pl12_sit_p00 */
const Sint32 pl12_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   251,     -1,  37,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252, 0x1221,  37,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   253,     -1,  38,   16,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   254,     -1,  38,   16,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   255,     -1,  38,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   256,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   256,     -1,  37,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 10: pl12_sit_k00 */
const Sint32 pl12_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   257, 0x1123,  39,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   258,     -1,  39,   10,   0,     0,   0,     0, 212,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   259,     -1,  39,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   260,     -1,  39,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   260,     -1,  39,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 11: pl12_sit_k00 */
const Sint32 pl12_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   261,     -1,  40,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   262,     -1,  40,    0,   0,     0,   0,     0,   9,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x1224,  40,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   264,     -1,  41,   11,   4,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   265,     -1,  41,   11,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266,     -1,  41,   11,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   263,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   262,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,  40,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   268,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 20: pl12_sit_p00 */
const Sint32 pl12_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0,  17,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   295, 0x1221,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296,     -1,  47,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   297,     -1,  56,   13,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   298,     -1,  56,   13,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   299,     -1,  56,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    82,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl12_jatck_set; atck 16: pl12_jatck_set */
const Sint32 pl12_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   269,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270, 0x1120,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   271,     -1,  42,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   272,     -1,  42,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  42,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   272,     -1,  42,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   271,     -1,  42,   17,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   273,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* atck 13: pl12_jatck_set; atck 17: pl12_jatck_set */
const Sint32 pl12_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   274,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   275,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   276, 0x1221,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   277,     -1,  43,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   278,     -1,  43,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   279,     -1,  43,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   280,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* atck 14: pl12_jatck_set; atck 18: pl12_jatck_set */
const Sint32 pl12_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   281,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282, 0x1123,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   283,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   284,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   284,     -1,  44,   19,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   285,     -1,  44,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   286,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   280,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* atck 15: pl12_jatck_set; atck 19: pl12_jatck_set */
const Sint32 pl12_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,   287,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288,     -1,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   289, 0x1224,   3,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   290,     -1,  45,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,  45,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   292,     -1,  45,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   280,     -1,   3,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl12_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_nml_39_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0, 147,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0, 156,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl12_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_00 ),
};

/* own 0: pl12_spa0, pl12_nage0 */
const Sint32 pl12_own_00[] = {
	CG_FRAME(    15,          0,    0,    0,   381,     -1,   1,    0,   3,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   296, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   297, 0x1001,   1,    0,   3,     0,   0,     0,   0,    208,     3,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    1,   298,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    1,   299,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     5,      0,    0,     0 ),
};

const Sint32 pl12_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   202,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_00_loop ),
};

/* own 1: pl12_spa0, pl12_nage0 */
const Sint32 pl12_own_01[] = {
	CG_FRAME(     8,          0,    0,    0,   382,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    2,   383,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384, 0x300c,   1,    0,   3,     0,   0,     0, 111,    208,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   385,     -1,   1,    0,   3,     0,   0,     0,  21,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   386,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   387,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   388,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     9,      0,    0,     0 ),
};

const Sint32 pl12_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   389,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_01_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl12_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl12_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   379,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21; own 16: pl12_spa0 */
const Sint32 pl12_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_02[] = {
	CG_FRAME(     2,          0,    0,    0,   300, 0x3018,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  48,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   306, 0x3028,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_02_loop ),
};

const Sint32 pl12_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   300, 0x3018,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   301,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   302,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   305,     -1,  48,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   306, 0x3028,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_03_loop ),
};

const Sint32 pl12_own_04[] = {
	CG_FRAME(     2,          0,    0,    0,   310, 0x301b,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x3029,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_04_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   317,     -1,  49,   21,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   318,     -1,  49,   21,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_04_loop ),
};

const Sint32 pl12_own_05[] = {
	CG_FRAME(     3,          0,    0,    0,   310, 0x301b,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   311,     -1,   1,    0,   0,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316, 0x3029,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   316, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_05_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   317,     -1,  49,   22,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   318,     -1,  49,   22,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_05_loop ),
};

/* own 6: pl12_sp12; own 7: pl12_sp12 */
const Sint32 pl12_own_06[] = {
	CG_FRAME(     5,          0,    0,    0,   316, 0x1341,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   315,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   314,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   360, 0x301f,   9,    0,   0,     0,   0,     0, 107,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   361,     -1,   9,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   362,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366, 0x3029,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   367, 0x1050,  49,   43,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_29_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   368,     -1,  49,   43,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   367,     -1,  49,   43,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_29_loop ),
};

const Sint32 pl12_own_30[] = {
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   360, 0x301f,   9,    0,   0,     0,   0,     0, 107,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   361,     -1,   9,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   362,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366, 0x3029,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   367, 0x1050,  49,   44,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_30_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   368,     -1,  49,   44,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   367,     -1,  49,   44,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_30_loop ),
};

const Sint32 pl12_own_31[] = {
	CG_FRAME(     4,          0,    0,    0,   359,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   360, 0x301f,   9,    0,   0,     0,   0,     0, 107,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   361,     -1,   9,    0,   0,     0,   0,     0, 147,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   362,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   363,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   364,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   365,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   366, 0x3029,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   366, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   367, 0x1050,  49,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_31_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   368,     -1,  49,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   367,     -1,  49,   45,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_31_loop ),
};

const Sint32 pl12_own_08[] = {
	CG_FRAME(     2,          0,    8,    1,   319, 0x3019,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    1,   320,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   321,     -1,   9,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322, 0x133a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   323, 0x1024,  50,   37,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_08_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  52,   24,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   325, 0x1024,  52,   24,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  52,   23,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   323, 0x1024,  52,   23,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_08_loop ),
};

const Sint32 pl12_own_09[] = {
	CG_FRAME(     2,          0,    8,    1,   319, 0x3019,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    1,   320,     -1,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    8,    1,   321,     -1,   9,    0,   0,     0,   0,     0,   9,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322, 0x133a,   9,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   323, 0x1024,   9,   38,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_09_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   324,     -1,  52,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x1024,  52,   26,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,  52,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   323, 0x1024,  52,   25,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_09_loop ),
};

/* own 10: pl12_sp22 */
const Sint32 pl12_own_10[] = {
	CG_FRAME(     5,          0,    0,    0,   327,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   328,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    72,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    75,     -1,   3,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_51 ),
};

/* own 11: pl12_sp23 */
const Sint32 pl12_own_11[] = {
	CG_FRAME(     7,          0,    0,    0,    81, 0x1340,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_12[] = {
	CG_FRAME(     2,          0,    0,    1,   329, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   330,     -1,   1,    0,   0,     0,   0,     0,  25,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   332,     -1,   1,   27,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,  53,   28,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334, 0x1024,  54,   29,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   335,     -1,  54,   30,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

const Sint32 pl12_own_13[] = {
	CG_FRAME(     2,          0,    0,    1,   329, 0x301a,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   330,     -1,   1,    0,   0,     0,   0,     0,  25,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331, 0x133c,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   332,     -1,   1,   31,   0,     0,   0,     0,   0,    208,     0,      0,    2,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,  53,   32,   0,     0,   0,     0,   0,    208,     0,      0,    3,     0 ),
	CG_FRAME(     3,          0,    0,    0,   334, 0x1024,  54,   33,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   335,     -1,  54,   34,   0,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
};

/* own 14: pl12_sp32 */
const Sint32 pl12_own_14[] = {
	CG_FRAME(     5,          0,    0,    0,   336, 0x1341,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    4,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 15: pl12_sp40 */
const Sint32 pl12_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148, 0x3010,   1,    0,   3,     0,   0,     0, 153,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0, 148,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   231,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_17[] = {
	CG_FRAME(     4,          0,    0,    0,   300, 0x301d,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   301,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   302,     -1,   9,    0,   1,     0,   0,     0, 115,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305, 0x301e,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   306, 0x302a,  48,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_17_loop ),
};

const Sint32 pl12_own_18[] = {
	CG_FRAME(     4,          0,    0,    0,   300, 0x301d,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   301,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   302,     -1,   9,    0,   1,     0,   0,     0, 115,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305, 0x301e,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   306, 0x302a,  48,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   354, 0x302a,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   356,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    85,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    85,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_18_loop ),
};

const Sint32 pl12_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   300, 0x301d,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   301,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,    2,   302,     -1,   9,    0,   1,     0,   0,     0, 115,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305, 0x301e,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   306, 0x302a,  48,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   348,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   349,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   350,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   354, 0x302a,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   355,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   356,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   358,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   301,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   302,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   303,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   306, 0x302a,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   307,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   308,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,  48,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_19_loop ),
};

const Sint32 pl12_own_20[] = {
	CG_FRAME(     5,          0,    0,    0,   359, 0x301f,   1,    0,   1,     0,   0,     0, 111,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   363,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   364,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   365,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   366, 0x3029,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_20_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   367,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   368,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_20_loop ),
};

/* own 32: pl12_sp64 (32 + atck_level) */
const Sint32 pl12_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370, 0x1341,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   373, 0x3020,   1,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374, 0x302a,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   374,     -1,   1,   50,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370, 0x1341,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   373, 0x3020,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374, 0x302a,   1,   51,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   52,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   374,     -1,   1,   53,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   369,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   370,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,  17,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   372,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   373, 0x3020,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374, 0x302a,   1,   54,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   55,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   56,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   57,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   373,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   374,     -1,   1,   58,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 35: pl12_sp66 (35 + atck_level) */
const Sint32 pl12_own_22[] = {
	CG_FRAME(     5,          0,    0,    0,   375,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   230,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   231,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_22_loop ),
};

/* own 38: pl12_sp64 (38 + atck_level) */
const Sint32 pl12_own_38[] = {
	CG_FRAME(     5,          0,    0,    0,   376, 0x1336,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   377,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   378,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   209,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_38_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   210,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_38_loop ),
};

const Sint32 pl12_own_23[] = {
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315, 0x301c,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   338, 0x133c,  57,   39,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   339,     -1,   1,   46,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_24[] = {
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315, 0x301c,   9,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338, 0x133c,   9,   40,   1,     0,   0,     0,  13,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,   339,     -1,   1,   47,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* own 25: pl12_sp72 (25 + atck_level) */
const Sint32 pl12_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x3029,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1050,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_25_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   346,     -1,   1,   48,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   347,     -1,   1,   48,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_25_loop ),
};

const Sint32 pl12_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344, 0x3029,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1050,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_own_26_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   346,     -1,   1,   49,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   347,     -1,   1,   49,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_own_26_loop ),
};

/* own 27: pl12_sp74 (27 + atck_level) */
const Sint32 pl12_own_27[] = {
	CG_FRAME(     5,          0,    0,    0,   309, 0x1341,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl12_nml_50[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl12_nml_27 ),
};

const Sint32 *const pl12_shot_tbl[] = {
	pl12_shot_00, pl12_shot_01, pl12_shot_02, pl12_shot_03, pl12_shot_04, pl12_shot_05,
	pl12_shot_06, pl12_shot_07, pl12_shot_07, pl12_shot_09, pl12_shot_10, 0,
};

const Sint32 pl12_shot_00[] = {
	CG_FRAME(     5,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_01[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     5,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   2,    1,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_02[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     5,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   2,    2,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_03[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     4,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     5,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     6,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     7,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     8,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     9,     -1,   2,    3,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_04[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_05[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_06[] = {
	CG_FRAME(     1,          0,    0,    0,     0,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     1,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     2,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,     3,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     4,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     5,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     6,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     7,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     8,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,     9,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    10,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    11,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    12,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    13,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    14,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    15,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_07[] = {
	CG_FRAME(     1,          0,    0,    0,    16,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    17,     -1,   1,    7,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    18,     -1,   1,    7,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    19,     -1,   1,    8,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    20,     -1,   1,    8,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    21,     -1,   1,    8,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    22,     -1,   1,    8,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    23,     -1,   1,    8,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    24,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    25,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    26,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    27,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    28,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    29,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    30,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    31,     -1,   0,    0,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_09[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    9,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,   10,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_shot_09_loop ),
};

const Sint32 pl12_shot_10[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,   11,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl12_shot_10_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,   12,   0,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl12_shot_10_loop ),
};

const Sint32 *const pl12_ef_tbl[] = {
	pl12_ef_00, pl12_ef_00, pl12_ef_02, pl12_ef_03, pl12_ef_04, pl12_ef_04,
	pl12_ef_04, pl12_ef_04, pl12_ef_04, pl12_ef_04, pl12_ef_10, pl12_ef_10,
	pl12_ef_10, pl12_ef_10, pl12_ef_10, pl12_ef_10, pl12_ef_10, pl12_ef_17,
	pl12_ef_18, 0,
};

const Sint32 pl12_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    32,     -1 ),
};

const Sint32 pl12_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    33,     -1 ),
};

const Sint32 pl12_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    34,     -1 ),
};

const Sint32 pl12_ef_04[] = {
	CG_EF_FRAME(     4,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    39,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,    40,     -1 ),
	CG_EF_FRAME(     4,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl12_ef_10[] = {
	CG_EF_FRAME(     4,          0,    0,    0,   159,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   160,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   161,     -1 ),
	CG_EF_FRAME(     4, FRAME_LOOP,    0,    0,   162,     -1 ),
	CG_NEXT( pl12_ef_10 ),
};

const Sint32 pl12_ef_17[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   163,     -1 ),
};

const Sint32 pl12_ef_18[] = {
	CG_EF_FRAME(    23,          0,    0,    0,   191,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   192,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   193,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   194,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   195,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   196,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   197, 0x302b ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};
