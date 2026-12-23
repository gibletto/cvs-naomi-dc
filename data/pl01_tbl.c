/* Ken (fighter 01): the animations, PL01_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl01_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl01_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl01.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl01_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl01_shot_NN, pl01_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl01_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl01_hit.c)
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

extern const Sint32 pl01_nml_27[], pl01_nml_00[], pl01_nml_01[], pl01_nml_04[], pl01_nml_05[], pl01_nml_06[],
	pl01_nml_06_loop[], pl01_nml_07[], pl01_nml_08[], pl01_nml_09[], pl01_nml_09_loop[], pl01_nml_10[],
	pl01_nml_11[], pl01_nml_12[], pl01_nml_12_loop[], pl01_nml_13[], pl01_nml_14[], pl01_nml_15[],
	pl01_nml_15_loop[], pl01_nml_02[], pl01_nml_03[], pl01_nml_16[], pl01_nml_16_loop[], pl01_nml_17[],
	pl01_nml_17_loop[], pl01_nml_18[], pl01_nml_51[], pl01_nml_19[], pl01_nml_19_loop[], pl01_nml_20[],
	pl01_nml_20_loop[], pl01_nml_37[], pl01_nml_21[], pl01_nml_22[], pl01_nml_23[], pl01_nml_23_loop[],
	pl01_nml_24[], pl01_nml_25[], pl01_nml_26[], pl01_nml_26_loop[], pl01_nml_30[], pl01_nml_30_loop[],
	pl01_nml_32[], pl01_nml_34[], pl01_nml_54[], pl01_nml_55[], pl01_nml_56[], pl01_nml_33[], pl01_nml_35[],
	pl01_nml_36[], pl01_nml_64[], pl01_nml_65[], pl01_nml_39[], pl01_nml_39_loop[], pl01_nml_40[],
	pl01_nml_44[], pl01_nml_44_loop[], pl01_nml_45[], pl01_nml_42[], pl01_own_46[], pl01_own_09[],
	pl01_own_09_loop[], pl01_own_10[], pl01_own_10_loop[], pl01_own_49[], pl01_own_49_loop[], pl01_own_50[],
	pl01_own_50_loop[], pl01_own_00[], pl01_own_00_loop[], pl01_own_01[], pl01_own_01_loop[], pl01_dm_00[],
	pl01_dm_01[], pl01_dm_01_loop[], pl01_dm_02[], pl01_dm_02_loop[], pl01_dm_03[], pl01_dm_03_loop[],
	pl01_dm_04[], pl01_dm_04_loop[], pl01_dm_05[], pl01_dm_05_loop[], pl01_dm_06[], pl01_dm_06_loop[],
	pl01_dm_07[], pl01_dm_07_loop[], pl01_dm_08[], pl01_dm_08_loop[], pl01_dm_09[], pl01_dm_09_loop[],
	pl01_dm_34[], pl01_dm_19[], pl01_dm_19_loop[], pl01_dm_20[], pl01_dm_20_loop[], pl01_dm_21[], pl01_dm_22[],
	pl01_dm_27[], pl01_dm_32[], pl01_dm_32_loop[], pl01_dm_33[], pl01_dm_33_loop[], pl01_nml_52[],
	pl01_dm_44[], pl01_dm_23[], pl01_dm_46[], pl01_dm_36[], pl01_dm_37[], pl01_dm_39[], pl01_dm_41[],
	pl01_dm_42[], pl01_dm_24[], pl01_dm_24_loop[], pl01_dm_26[], pl01_dm_25[], pl01_dm_25_loop[], pl01_dm_47[],
	pl01_dm_47_loop[], pl01_dm_48[], pl01_dm_48_loop[], pl01_unused_00[], pl01_own_47[], pl01_own_02[],
	pl01_own_02_loop[], pl01_own_03[], pl01_own_04[], pl01_own_05[], pl01_own_06[], pl01_own_06_loop[],
	pl01_own_07[], pl01_own_07_loop[], pl01_own_08[], pl01_own_11[], pl01_own_11_loop[], pl01_own_12[],
	pl01_own_12_loop[], pl01_own_13[], pl01_own_19[], pl01_own_20[], pl01_atck_00[], pl01_atck_01[],
	pl01_atck_02[], pl01_atck_03[], pl01_atck_04[], pl01_atck_05[], pl01_atck_06[], pl01_atck_08[],
	pl01_atck_09[], pl01_atck_10[], pl01_atck_11[], pl01_atck_12[], pl01_atck_13[], pl01_atck_14[],
	pl01_atck_15[], pl01_atck_18[], pl01_atck_19[], pl01_atck_20[], pl01_own_48[], pl01_atck_21[],
	pl01_own_21[], pl01_own_22[], pl01_own_51[], pl01_own_23[], pl01_own_25[], pl01_own_26[], pl01_own_28[],
	pl01_own_29[], pl01_own_31[], pl01_own_32[], pl01_own_32_loop[], pl01_own_33[], pl01_own_33_loop[],
	pl01_own_34[], pl01_own_34_loop[], pl01_own_38[], pl01_own_39[], pl01_own_39_loop[], pl01_own_40[],
	pl01_own_40_loop[], pl01_own_41[], pl01_own_41_loop[], pl01_own_42[], pl01_own_42_loop[], pl01_own_43[],
	pl01_own_35[], pl01_own_15[], pl01_own_16[], pl01_own_17[], pl01_own_18[], pl01_ef_00[], pl01_ef_01[],
	pl01_ef_02[], pl01_shot_00[], pl01_shot_00_loop[], pl01_shot_01[], pl01_shot_01_loop[], pl01_shot_02[],
	pl01_shot_02_loop[], pl01_unused_01[];
extern const Sint32 *const pl01_unk_04[], *const pl01_nml_tbl[], *const pl01_own_tbl[], *const pl01_atck_tbl[],
	*const pl01_dm_tbl[], *const pl01_ef_tbl[], *const pl01_shot_tbl[];
extern const Sint32 *const *const pl01_grp_tbl[];
extern const void *const pl01_char_head[];

const void *const pl01_char_head[] = {
	pl01_grp_tbl, pl01_unk_04, pl01_shot_tbl, pl01_ef_tbl,
};

const Sint32 *const pl01_unk_04[] = {
	pl01_own_09, pl01_own_10, 0,
};

const Sint32 *const *const pl01_grp_tbl[] = {
	pl01_nml_tbl, pl01_dm_tbl, pl01_own_tbl, pl01_atck_tbl, pl01_nml_tbl, pl01_dm_tbl,
	pl01_own_tbl, pl01_atck_tbl, pl01_nml_tbl, pl01_dm_tbl, pl01_own_tbl, pl01_atck_tbl,
};

const Sint32 *const pl01_nml_tbl[] = {
	pl01_nml_00, pl01_nml_01, pl01_nml_02, pl01_nml_03, pl01_nml_04, pl01_nml_05,
	pl01_nml_06, pl01_nml_07, pl01_nml_08, pl01_nml_09, pl01_nml_10, pl01_nml_11,
	pl01_nml_12, pl01_nml_13, pl01_nml_14, pl01_nml_15, pl01_nml_16, pl01_nml_17,
	pl01_nml_18, pl01_nml_19, pl01_nml_20, pl01_nml_21, pl01_nml_22, pl01_nml_23,
	pl01_nml_24, pl01_nml_25, pl01_nml_26, pl01_nml_27, pl01_nml_27, pl01_nml_27,
	pl01_nml_30, pl01_nml_30, pl01_nml_32, pl01_nml_33, pl01_nml_34, pl01_nml_35,
	pl01_nml_36, pl01_nml_37, pl01_nml_27, pl01_nml_39, pl01_nml_40, pl01_nml_02,
	pl01_nml_42, pl01_nml_42, pl01_nml_44, pl01_nml_45, pl01_nml_44, pl01_nml_44,
	pl01_nml_45, pl01_nml_44, pl01_nml_27, pl01_nml_51, pl01_nml_52, pl01_nml_52,
	pl01_nml_54, pl01_nml_55, pl01_nml_56, pl01_nml_56, pl01_nml_27, pl01_nml_27,
	pl01_nml_00, pl01_nml_00, pl01_nml_00, pl01_nml_00, pl01_nml_64, pl01_nml_65,
	0,
};

const Sint32 *const pl01_own_tbl[] = {
	pl01_own_00, pl01_own_01, pl01_own_02, pl01_own_03, pl01_own_04, pl01_own_05,
	pl01_own_06, pl01_own_07, pl01_own_08, pl01_own_09, pl01_own_10, pl01_own_11,
	pl01_own_12, pl01_own_13, pl01_own_13, pl01_own_15, pl01_own_16, pl01_own_17,
	pl01_own_18, pl01_own_19, pl01_own_20, pl01_own_21, pl01_own_22, pl01_own_23,
	pl01_own_23, pl01_own_25, pl01_own_26, pl01_own_26, pl01_own_28, pl01_own_29,
	pl01_own_29, pl01_own_31, pl01_own_32, pl01_own_33, pl01_own_34, pl01_own_35,
	pl01_own_35, pl01_own_35, pl01_own_38, pl01_own_39, pl01_own_40, pl01_own_41,
	pl01_own_42, pl01_own_43, pl01_own_43, pl01_own_43, pl01_own_46, pl01_own_47,
	pl01_own_48, pl01_own_49, pl01_own_50, pl01_own_51, pl01_own_51, pl01_nml_00,
	0,
};

const Sint32 *const pl01_atck_tbl[] = {
	pl01_atck_00, pl01_atck_01, pl01_atck_02, pl01_atck_03, pl01_atck_04, pl01_atck_05,
	pl01_atck_06, pl01_atck_06, pl01_atck_08, pl01_atck_09, pl01_atck_10, pl01_atck_11,
	pl01_atck_12, pl01_atck_13, pl01_atck_14, pl01_atck_15, pl01_atck_12, pl01_atck_13,
	pl01_atck_18, pl01_atck_19, pl01_atck_20, pl01_atck_21, pl01_nml_00, pl01_nml_00,
	pl01_nml_00, pl01_nml_00, pl01_nml_00, pl01_nml_00, pl01_nml_00, pl01_nml_00,
	pl01_nml_00, pl01_nml_00, 0,
};

const Sint32 *const pl01_dm_tbl[] = {
	pl01_dm_00, pl01_dm_01, pl01_dm_02, pl01_dm_03, pl01_dm_04, pl01_dm_05,
	pl01_dm_06, pl01_dm_07, pl01_dm_08, pl01_dm_09, pl01_nml_21, pl01_nml_22,
	pl01_nml_23, pl01_nml_24, pl01_nml_25, pl01_nml_26, pl01_nml_27, pl01_nml_27,
	pl01_nml_27, pl01_dm_19, pl01_dm_20, pl01_dm_21, pl01_dm_22, pl01_dm_23,
	pl01_dm_24, pl01_dm_25, pl01_dm_26, pl01_dm_27, pl01_dm_19, pl01_dm_21,
	pl01_nml_30, pl01_nml_30, pl01_dm_32, pl01_dm_33, pl01_dm_34, pl01_nml_00,
	pl01_dm_36, pl01_dm_37, pl01_dm_37, pl01_dm_39, pl01_dm_39, pl01_dm_41,
	pl01_dm_42, pl01_nml_52, pl01_dm_44, pl01_nml_27, pl01_dm_46, pl01_dm_47,
	pl01_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 38: pl01_roll1, pl_dash_ism1; nml 58: pl_nage_on; nml 59: pl_nage_on; dm 18: dm_grd_init,
   dm_grd_piyo */
const Sint32 pl01_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 0: pl01_win0, pl01_appear2, vs00_appear4, vs12_appear1, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl01_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   0,     0, 129,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0, 128,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    45,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl01_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    46,     -1,   2,    0,   3,     0,   0,     0, 160,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_01 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl01_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    46,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 6: pl01_sp82 */
const Sint32 pl01_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl01_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    39,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    80,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    81,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl01_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    84,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    85,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    86,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    39,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl01_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    87,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    88,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    89,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    89,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_15_loop ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl01_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    50,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   9,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,  41,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    48,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    49,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl01_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    60,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0, 104,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,  72,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_03 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl01_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_16_loop ),
};

/* nml 17: pl01_sp23, pl01_sp97, pl_mv031, pl_mv033 */
const Sint32 pl01_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl01_nml_18[] = {
	CG_FRAME(     5,          0,    0,    0,    63,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    70,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 51: pl01_sp32, pl_to_ochi */
const Sint32 pl01_nml_51[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    71,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl01_nml_19[] = {
	CG_FRAME(     5,          0,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_19_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl01_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    79,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    78,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    76,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    75,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    74,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    73,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    72,     -1,   3,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_20_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl01_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   106,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   107, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   108,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   109,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   110, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   111,     -1,  14,    0,   3,     0,   0,     0,   6,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_37 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl01_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl01_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     1, 146,     64,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     1, 155,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl01_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    98,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     1,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl01_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl01_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     2, 160,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl01_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     2,   0,     64,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_26_loop ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl01_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,  12,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   134,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_30_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_30_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl01_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   101,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   102,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   103,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   103,     -1,  15,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl01_catch1 */
const Sint32 pl01_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,   104,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   105,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 54: pl_move20 */
const Sint32 pl01_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl01_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   118,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl01_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   121,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

/* nml 33: vs00_appear1, read1a, pl_bdash_set */
const Sint32 pl01_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   112,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: vs00_appear3, pl01_catch1 */
const Sint32 pl01_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   116,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 36: pl01_appear0 */
const Sint32 pl01_nml_36[] = {
	CG_FRAME(    10,          0,    0,    0,   158,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   159,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   160,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   161,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   162,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   164,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   165,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 64: vs00_appear0 */
const Sint32 pl01_nml_64[] = {
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 65: vs12_appear0 */
const Sint32 pl01_nml_65[] = {
	CG_FRAME(    24,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   181, 0xf002,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   184,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   185,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl01_nml_39[] = {
	CG_FRAME(     5,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_39_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   124,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl01_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_00 ),
};

const Sint32 pl01_nml_44[] = {
	CG_FRAME(     6,          0,    0,    0,   168,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   169,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_nml_44_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   170,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_44_loop ),
};

const Sint32 pl01_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   175, 0x3012,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl01_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0, 129,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0, 128,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 46: pl01_sp70 */
const Sint32 pl01_own_46[] = {
	CG_FRAME(     4,          0,    0,    1,   146,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   147,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   148,     -1,   1,    0,   0,     0,   0,     0, 129,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   149,     -1,   1,    0,   0,     0,   0,     0, 128,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   150,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   151,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   150,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   151,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   152,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   148,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   147,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   147,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 9: pl01_nage00 */
const Sint32 pl01_own_09[] = {
	CG_FRAME(    15,          0,    0,    0,   445,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   446,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     2,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   447,     -1,   1,    0,   3,     0,   0,     0,  82,    208,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   448,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   449,     -1,   1,    0,   3,     0,   0,     0,  64,    208,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   450, 0x300a,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   451,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   452,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     6,      0,    0,     0 ),
};

const Sint32 pl01_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   453,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_09_loop ),
};

/* own 10: pl01_nage10 */
const Sint32 pl01_own_10[] = {
	CG_FRAME(    15,          0,    0,    0,   454, 0x300b,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   463, 0x1333,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   463, 0x1333,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   457, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   458,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   459,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   460,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   461,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
};

const Sint32 pl01_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_10_loop ),
};

/* own 49: pl01_jnage0 */
const Sint32 pl01_own_49[] = {
	CG_FRAME(    10,          0,    0,    0,   454, 0x300b,   1,    0,   3,     0,   0,     0,   0,    208,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     8,      0,    0,     0 ),
};

const Sint32 pl01_own_49_loop[] = {
	CG_FRAME(     6,          0,    1,    0,   463,     -1,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   464,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   465,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    11,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    1,    0,   466,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    12,      0,    0,     0 ),
	CG_NEXT( pl01_own_49_loop ),
};

/* own 50: pl01_jnage3 */
const Sint32 pl01_own_50[] = {
	CG_FRAME(     6,          0,    1,    0,   463, 0x1333,   1,    0,   3,     0,   0,     0, 168,    208,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457, 0x300d,   1,    0,   3,     0,   0,     0,   0,    208,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   458,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   458,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   459,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   460,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   461,     -1,   1,    0,   3,     0,   0,     0,   0,    208,    14,      0,    0,     0 ),
};

const Sint32 pl01_own_50_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   462,     -1,   1,    0,   3,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_50_loop ),
};

const Sint32 pl01_own_00[] = {
	CG_FRAME(     3,          0,    0,    0,   323,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x3018,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   327,     -1,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   327, 0x3028,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   330,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_00_loop ),
};

const Sint32 pl01_own_01[] = {
	CG_FRAME(     3,          0,    0,    0,   323,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   324,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   325,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326, 0x3018,  36,    0,   1,     0,   0,     0,  63,    208,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   327,     -1,  37,    0,   1,     0,   0,     0,   8,    208,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   327, 0x3028,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   330,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   331,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   333,     -1,  37,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    208,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_01_loop ),
};

const Sint32 pl01_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   467,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   468,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   469,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   470,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   471,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   472,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   473,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   474,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   475,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   500,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   501,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   502,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   503,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   483,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   484,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   485,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   486,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   487,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   488,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   489,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   490,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   491,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   492,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   493,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   481,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   482,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   480,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_00 ),
};

const Sint32 pl01_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl01_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   467,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_01_loop ),
};

const Sint32 pl01_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   468,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   469,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   468,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl01_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   467,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl01_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   469,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   470,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   469,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   468,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl01_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   467,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_03_loop ),
};

const Sint32 pl01_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   471,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl01_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl01_dm_04_loop ),
};

const Sint32 pl01_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   473,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   472,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl01_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl01_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl01_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   473,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   474,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   473,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   472,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl01_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   471,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl01_dm_06_loop ),
};

const Sint32 pl01_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   476,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl01_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   476,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl01_dm_07_loop ),
};

const Sint32 pl01_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   478,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   477,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl01_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   476,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl01_dm_08_loop ),
};

const Sint32 pl01_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   479,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   478,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   477,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl01_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   476,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl01_dm_09_loop ),
};

const Sint32 pl01_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   473,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl01_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl01_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_NEXT( pl01_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl01_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   488,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
};

const Sint32 pl01_dm_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   491,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl01_dm_20_loop ),
};

/* dm 21: pl_dm42 */
const Sint32 pl01_dm_21[] = {
	CG_FRAME(     4,          0,    0,    0,   489,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl01_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   493,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl01_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   493,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl01_dm_27 ),
};

const Sint32 pl01_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   475,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   475,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_32_loop ),
};

const Sint32 pl01_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   473,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   501,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   502,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   503,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl01_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl01_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl01_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl01_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   100,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   481,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   482,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl01_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   480,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   491,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   492,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl01_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   483,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl01_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   484,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl01_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   485,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl01_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   486,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl01_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   487,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl01_dm_42 ),
};

const Sint32 pl01_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   484,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    76,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    75,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    74,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    68,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    70,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    71,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl01_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   494,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   495,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   496,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   497,     -1,   1,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   498,     -1,   1,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl01_dm_25[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   0,     0, 129,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   6,    0,   3,     0,   0,     0, 128,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl01_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   504,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   505, 0x1341,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   506,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   507,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    96,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl01_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   467,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   504,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   505, 0x1341,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   506,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   507,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   490,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   491, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   492,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl01_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   493,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl01_dm_48_loop ),
};

const Sint32 pl01_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	0x0000242c,
};

/* own 47: pl01_sp80 */
const Sint32 pl01_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   353, 0x133a,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353, 0x3007,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   356,     -1,  32,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 2: pl01_sp20 */
const Sint32 pl01_own_02[] = {
	CG_FRAME(     1,          0,    0,    0,   353, 0x133a,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   353, 0x1224,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353, 0x3019,   1,   47,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   354,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   355,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   356,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_02_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   357,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_02_loop ),
};

/* own 3: pl01_sp22, pl01_sp31, pl01_sp81 */
const Sint32 pl01_own_03[] = {
	CG_FRAME(     2,          0,    0,    0,   364, 0x1024,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   369,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_03 ),
};

/* own 4: pl01_sp21 */
const Sint32 pl01_own_04[] = {
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  34,   38,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  35,   39,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   363,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_04 ),
};

/* own 5: pl01_sp21 */
const Sint32 pl01_own_05[] = {
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  34,   40,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  35,   41,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   363,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_05 ),
};

/* own 6: pl01_sp30 (6 + atck_level) */
const Sint32 pl01_own_06[] = {
	CG_FRAME(     1,          0,    0,    0,   355, 0x300a,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_06_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  34,   42,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  35,   43,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   363,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_06_loop ),
};

const Sint32 pl01_own_07[] = {
	CG_FRAME(     1,          0,    0,    0,   355, 0x300a,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   356,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   357,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_07_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  34,   44,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  35,   45,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   363,     -1,  33,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_07_loop ),
};

/* own 8: pl01_sp3_e */
const Sint32 pl01_own_08[] = {
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    82,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    82,     -1,   1,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 11: pl01_sp00 (11 + atck_level) */
const Sint32 pl01_own_11[] = {
	CG_FRAME(     1,          0,    0,    1,   336, 0x301a,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   337, 0x1021,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   338,     -1,  75,   34,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   339,     -1,  28,   35,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_11_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_11_loop ),
};

const Sint32 pl01_own_12[] = {
	CG_FRAME(     2,          0,    0,    1,   336, 0x301a,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   337, 0x1021,  77,   36,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   338,     -1,  77,   37,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   351, 0x1050,  30,   46,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    1,    0,   352,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_12_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_12_loop ),
};

/* own 13: pl01_sp03 (13 + atck_level) */
const Sint32 pl01_own_13[] = {
	CG_FRAME(     2,          0,    0,    1,   345,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 19: pl01_sp60 (19 + atck_level) */
const Sint32 pl01_own_19[] = {
	CG_FRAME(     4,          0,    0,    1,    80, 0x133f,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128, 0x3009,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   130,     -1,  38,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   133,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   134,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_20[] = {
	CG_FRAME(     4,          0,    0,    1,    80, 0x133f,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   128, 0x3009,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   129,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   130,     -1,  38,    0,   3,     0,   0,     0, 168,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   131,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   132,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   133,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   134,     -1,  38,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,    80,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   195, 0x1120,   1,    0,   0,     0,   0,     0, 113,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   196,     -1,   1,    1,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   197,     -1,   1,    1,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   198,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   199,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_01[] = {
	CG_FRAME(     2,          0,    0,    0,   217, 0x1120,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   218,     -1,  71,    2,   4,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   219,     -1,  71,    2,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   220,     -1,  71,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_02[] = {
	CG_FRAME(     1,          0,    0,    0,   200,     -1,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201, 0x1221,  39,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202,     -1,  39,    5,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  39,   25,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204,     -1,  39,   25,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   205,     -1,  39,   25,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   206,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   207,     -1,  39,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   224, 0x1221,  40,    0,   0,     0,   0,     0, 111,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225,     -1,  72,    6,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,  72,    6,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   227,     -1,  72,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   228,     -1,  40,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   230,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   210,     -1,   1,    0,   0,     0,   0,     0,  12,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1123,  41,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   212,     -1,  76,    3,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   213,     -1,  76,    3,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,  76,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   216,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_05[] = {
	CG_FRAME(     2,          0,    0,    0,   231,     -1,   1,    0,   0,     0,   0,     0, 103,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1123,  42,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  43,    4,   4,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   234,     -1,  43,    4,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  42,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   237,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_06[] = {
	CG_FRAME(     4,          0,    8,    0,   238,     -1,   1,    0,   0,     0,   0,     0,  14,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   240, 0x1224,  44,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,  45,    7,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,  45,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   244,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   245,     -1,  44,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   249, 0x1120,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   250,     -1,  73,    9,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   251,     -1,  73,    9,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   252,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   253,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_09[] = {
	CG_FRAME(     1,          0,    0,    0,   254,     -1,  52,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1221,  52,    0,   0,     0,   0,     0,   7,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,  53,   11,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,  54,   28,   4,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   258,     -1,  54,   28,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  54,   28,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   260,     -1,  54,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,  53,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,  52,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   249,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   253,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   265, 0x1123,  55,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   266,     -1,  74,   10,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   267,     -1,  74,   10,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   268,     -1,  74,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   269,     -1,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   269,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   315,     -1,   2,    0,   0,     0,   0,     0,  18,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   316, 0x1224,  56,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   317,     -1,  56,   12,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,  56,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,  56,   12,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   320,     -1,  56,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   321,     -1,  56,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   322,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   322,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* atck 12: pl01_jatck_set; atck 16: pl01_jatck_set */
const Sint32 pl01_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   280, 0x1120,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  57,   13,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   283,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   282,     -1,  57,   13,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   280,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* atck 13: pl01_jatck_set; atck 17: pl01_jatck_set */
const Sint32 pl01_atck_13[] = {
	CG_FRAME(     1,          0,    0,    0,   285,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   286,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   287, 0x1221,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   288,     -1,  57,   15,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   289,     -1,  57,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   290,     -1,  57,   15,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   291,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   292,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    71,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* atck 14: pl01_jatck_set */
const Sint32 pl01_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   293, 0x1123,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   294,     -1,  58,   14,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  58,   14,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   293,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* atck 15: pl01_jatck_set */
const Sint32 pl01_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   299, 0x1224,  58,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   300,     -1,  58,   16,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,  59,   30,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   302,     -1,  59,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   304,     -1,  58,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* atck 18: pl01_jatck_set */
const Sint32 pl01_atck_18[] = {
	CG_FRAME(     3,          0,    0,    0,   305,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306, 0x1123,  57,   18,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   307,     -1,  57,   18,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   305,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

/* atck 19: pl01_jatck_set */
const Sint32 pl01_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   310,     -1,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311, 0x1224,  57,    0,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   312,     -1,  57,   20,   4,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   313,     -1,  57,   20,   0,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   314,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    71,     -1,  57,    0,   3,     0,   0,     0,   0,    184,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

const Sint32 pl01_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   270,     -1,   2,    0,   0,     0,   0,     0, 160,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271, 0x1224,   2,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272,     -1,  64,    8,   4,     0,   0,     0, 208,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,  64,    8,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   274,     -1,  64,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   276,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   277,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    89,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 48: pl01_spb1 */
const Sint32 pl01_own_48[] = {
	CG_FRAME(    10,          0,    0,    0,   420,     -1,  47,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   421,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422, 0x1224,  48,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   423,     -1,  49,   99,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  50,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl01_atck_21[] = {
	CG_FRAME(     3,          0,    0,    0,   381,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   382,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   383,     -1,  46,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,  46,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   394,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   420,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   421,     -1,  47,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   422, 0x1024,  48,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   423, 0x3009,  49,  101,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   424,     -1,  50,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   425,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   426,     -1,  46,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   427,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   428,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 21: pl01_spa0 (21 + atck_level) */
const Sint32 pl01_own_21[] = {
	CG_FRAME(     2,          0,    0,    1,   370, 0x300b,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   372,     -1,  61,    0,   0,     0,   0,     0,  72,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   373,     -1,  62,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   374, 0x1024,  62,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   375,     -1,  63,   21,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   376,     -1,  65,   22,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_22[] = {
	CG_FRAME(     3,          0,    0,    1,   370, 0x300b,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   371,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   372,     -1,  61,    0,   0,     0,   0,     0,  72,    160,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   373,     -1,  62,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   374, 0x1024,  62,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   375,     -1,  63,   23,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   376,     -1,  65,   24,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 51: pl01_spa2 (51 + atck_level) */
const Sint32 pl01_own_51[] = {
	CG_FRAME(     7,          0,    0,    2,   377, 0x1333,  66,    0,   3,     0,   0,     0, 168,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   378,     -1,  66,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   379,     -1,   2,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   380,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 23: pl01_spb0 (23 + atck_level) */
const Sint32 pl01_own_23[] = {
	CG_FRAME(     2,          0,    8,    0,   381,     -1,   1,    0,   0,     0,   0,     0,  45,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  67,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  67,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385, 0x1224,  67,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   386,     -1,  68,   26,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   387,     -1,  68,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   388,     -1,  67,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   389,     -1,  67,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 25: pl01_spb1 */
const Sint32 pl01_own_25[] = {
	CG_FRAME(     3,          0,    0,    0,   383,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   393,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_48 ),
};

/* own 26: pl01_spb0 (26 + atck_level) */
const Sint32 pl01_own_26[] = {
	CG_FRAME(     3,          0,    8,    0,   395,     -1,   1,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   396, 0x1224,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,  69,   94,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   398,     -1,  68,   95,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   399,     -1,  68,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   400,     -1,  69,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   401,     -1,  69,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   402,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   403,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   404,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   405,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 28: pl01_spb1 */
const Sint32 pl01_own_28[] = {
	CG_FRAME(     3,          0,    0,    0,   397,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_48 ),
};

/* own 29: pl01_spb0 (29 + atck_level) */
const Sint32 pl01_own_29[] = {
	CG_FRAME(     2,          0,    0,    0,   407,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   408,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   409,     -1,   1,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   410, 0x1224,  69,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  68,   31,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   412,     -1,  68,   31,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   413,     -1,  69,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,  69,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   416,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   417,     -1,   1,    0,   3,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 31: pl01_spb1 */
const Sint32 pl01_own_31[] = {
	CG_FRAME(     3,          0,    0,    0,   409,     -1,   1,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   419,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   419,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_48 ),
};

/* own 32: pl01_sp50 (32 + atck_level) */
const Sint32 pl01_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   336, 0x301b,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   336,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337, 0x301c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338, 0x1021,   1,   50,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339, 0x133a,  29,   51,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1340,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   336,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   337, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   338,     -1,   1,   52,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   339, 0x133a,  29,   53,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_32_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_32_loop ),
};

const Sint32 pl01_own_33[] = {
	CG_FRAME(     3,          0,    0,    0,   336, 0x301b,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   336,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   336, 0x301c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337, 0x1021,   1,   54,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,   55,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339, 0x133a,  29,   56,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1340,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   336, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   337,     -1,   1,   57,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   338,     -1,   1,   58,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   339, 0x133a,  29,   59,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_33_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_33_loop ),
};

const Sint32 pl01_own_34[] = {
	CG_FRAME(     3,          0,    0,    0,   336, 0x301b,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   336,     -1,   9,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   337, 0x301c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338, 0x1021,   1,   60,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339, 0x133a,  29,   61,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1340,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   336,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   337, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,   1,   62,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   339, 0x133a,  29,   63,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   342,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   343,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1340,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   336, 0x1021,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   337,     -1,   1,   64,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   338, 0x133a,  29,   65,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   351, 0x1050,  29,   66,   0,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    1,     0 ),
	CG_FRAME(     3,          0,    0,    0,   341,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   342,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   343,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_34_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   345,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_34_loop ),
};

/* own 38: pl01_sp40 */
const Sint32 pl01_own_38[] = {
	CG_FRAME(     4,          0,    0,    0,   353,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   353, 0x301e,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   354,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   355,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    38,          0,    1,    0,   429,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    2,    0,   429,     -1,   9,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 39: pl01_sp42 (39 + atck_level) */
const Sint32 pl01_own_39[] = {
	CG_FRAME(     2,          0,    0,    0,   429, 0x301d,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1021,   1,   67,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,   1,   68,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431, 0x1021,   1,   69,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_39_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   432,     -1,  29,   70,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   433,     -1,  29,   71,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   434, 0x1021,  29,   72,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   435,     -1,  29,   73,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   436,     -1,  29,   74,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   437, 0x1021,  29,   75,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_39_loop ),
};

const Sint32 pl01_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,   429, 0x301d,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1021,   1,   76,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,   1,   77,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431, 0x1021,   1,   78,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   432,     -1,  29,   79,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   433,     -1,  29,   80,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   434, 0x1021,  29,   81,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   435,     -1,  29,   82,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   436,     -1,  29,   83,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   437, 0x1021,  29,   84,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_40_loop ),
};

const Sint32 pl01_own_41[] = {
	CG_FRAME(     2,          0,    0,    0,   429, 0x301d,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x133c,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   429, 0x1021,   1,   85,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   430,     -1,   1,   86,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   431, 0x1021,   1,   87,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_41_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   432,     -1,  29,   88,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   433,     -1,  29,   89,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   434, 0x1021,  29,   90,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   435,     -1,  29,   91,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   436,     -1,  29,   92,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    1,   437, 0x1021,  29,   93,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_41_loop ),
};

/* own 42: pl01_sp44 */
const Sint32 pl01_own_42[] = {
	CG_FRAME(     2,          0,    0,    0,   438,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   439,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   440,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   441,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

const Sint32 pl01_own_42_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   442,     -1,  29,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   443,     -1,  29,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_42_loop ),
};

/* own 43: pl01_sp45 (43 + atck_level) */
const Sint32 pl01_own_43[] = {
	CG_FRAME(     4,          0,    0,    1,   345, 0x1340,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 35: pl01_sp55 (35 + atck_level) */
const Sint32 pl01_own_35[] = {
	CG_FRAME(     3,          0,    0,    1,   345, 0x1340,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    1,   346,     -1,  31,    0,   3,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
};

/* own 15: pl01_sp90 */
const Sint32 pl01_own_15[] = {
	CG_FRAME(     4,          0,    8,    0,   395,     -1,   9,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   395, 0x300b,   9,    0,   0,     0,   0,     0,  53,    160,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   396, 0x301f,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397, 0x1024,   1,  102,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   398,     -1,   1,  103,   0,     0,   0,     0,  45,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   399,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   400,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   401,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   402,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   403,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   404,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   28,    1,   238,     -1,   1,    0,   0,     0,   0,     0,  14,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   239,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   240, 0x1024,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   241,     -1,   1,  104,   0,     0,   0,     0,  45,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   243,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   244,     -1,   1,    0,   0,     0,   0,     0,  45,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   246,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   247,     -1,   1,    0,   0,     0,   0,     0,   0,    136,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   28,    1,   381,     -1,   1,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   383,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   384,     -1,   1,    0,   0,     0,   0,     0,  45,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   385, 0x1024,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   386,     -1,   1,  105,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   387,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   388,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   389,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   390,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   28,    1,   381,     -1,   1,    0,   0,     0,   0,     0,  14,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   382,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   383,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   393,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   394,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   420,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   421, 0x1024,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   422,     -1,   1,  106,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   423,     -1,   1,  107,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   424,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   425,     -1,   1,    0,   0,     0,   0,     0,   2,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   426,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   427,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    8,   -1,   428,     -1,   1,    0,   0,     0,   0,     0,   0,    160,     0,      0,    0,     0 ),
};

/* own 16: pl01_sp94 */
const Sint32 pl01_own_16[] = {
	CG_FRAME(     2,          0,    6,    0,   353, 0x1024,  32,  108,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   354,     -1,  32,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   355,     -1,  32,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    6,    0,   356,     -1,  32,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   356,     -1,  32,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* own 17: pl01_sp95 */
const Sint32 pl01_own_17[] = {
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  70,  109,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  70,  110,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   363,     -1,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   358, 0x1024,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   359,     -1,  70,  111,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   360,     -1,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   361, 0x1024,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   362,     -1,  70,  112,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   363,     -1,  70,    0,   0,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_own_17 ),
};

/* own 18: pl01_sp96 */
const Sint32 pl01_own_18[] = {
	CG_FRAME(     2,          0,    0,    0,   364,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   365,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   369,     -1,  33,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl01_nml_51 ),
};

const Sint32 *const pl01_ef_tbl[] = {
	pl01_ef_00, pl01_ef_01, pl01_ef_02, 0,
};

const Sint32 pl01_ef_00[] = {
	CG_EF_FRAME(     1,          0,    0,    0,     0,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     1,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     2,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     3,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     4,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     5,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     6,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     7,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     8,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,     9,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    10,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    11,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    12,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    13,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    14,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 pl01_ef_01[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    16,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    17,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    18,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    19,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    20,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    21,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    22,     -1 ),
	CG_EF_FRAME(     1, FRAME_LOOP,    0,    0,    23,     -1 ),
	CG_NEXT( pl01_ef_01 ),
};

const Sint32 pl01_ef_02[] = {
	CG_EF_FRAME(     1,          0,    0,    0,    24,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    25,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    26,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    27,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    28,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    29,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    30,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    31,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    32,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    33,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    34,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    35,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    36,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    37,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,    38,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    -1,     -1 ),
};

const Sint32 *const pl01_shot_tbl[] = {
	pl01_shot_00, pl01_shot_01, pl01_shot_02, 0,
};

const Sint32 pl01_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl01_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl01_shot_00_loop ),
};

const Sint32 pl01_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl01_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl01_shot_01_loop ),
};

const Sint32 pl01_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl01_shot_02_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl01_shot_02_loop ),
};

const Sint32 pl01_unused_01[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};
