/* Morrigan (fighter 14): the animations, PL0E_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl0e_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl0e_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl0e.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl0e_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl0e_shot_NN, pl0e_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl0e_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl0e_hit.c)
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

extern const Sint32 pl0e_nml_27[], pl0e_nml_00[], pl0e_nml_02[], pl0e_nml_02_loop[], pl0e_nml_03[],
	pl0e_nml_03_loop[], pl0e_nml_10[], pl0e_nml_11[], pl0e_nml_12[], pl0e_nml_36[], pl0e_nml_21[],
	pl0e_nml_22[], pl0e_nml_23[], pl0e_nml_24[], pl0e_nml_25[], pl0e_nml_26[], pl0e_nml_32[],
	pl0e_nml_32_loop[], pl0e_nml_37[], pl0e_nml_37_loop[], pl0e_nml_34[], pl0e_nml_33[], pl0e_nml_33_loop[],
	pl0e_nml_39[], pl0e_nml_40[], pl0e_nml_30[], pl0e_nml_30_loop[], pl0e_nml_44[], pl0e_nml_44_loop[],
	pl0e_nml_45[], pl0e_nml_45_loop[], pl0e_nml_46[], pl0e_nml_46_loop[], pl0e_nml_47[], pl0e_nml_47_loop[],
	pl0e_nml_48[], pl0e_nml_48_loop[], pl0e_nml_42[], pl0e_nml_42_loop[], pl0e_nml_18[], pl0e_nml_51[],
	pl0e_nml_16[], pl0e_nml_16_loop[], pl0e_nml_17[], pl0e_nml_17_loop[], pl0e_nml_20[], pl0e_nml_20_loop[],
	pl0e_nml_04[], pl0e_nml_05[], pl0e_nml_06[], pl0e_nml_01[], pl0e_nml_07[], pl0e_nml_08[], pl0e_nml_09[],
	pl0e_nml_13[], pl0e_nml_14[], pl0e_nml_15[], pl0e_dm_00[], pl0e_dm_01[], pl0e_dm_01_loop[], pl0e_dm_02[],
	pl0e_dm_02_loop[], pl0e_dm_03[], pl0e_dm_03_loop[], pl0e_dm_04[], pl0e_dm_04_loop[], pl0e_dm_05[],
	pl0e_dm_05_loop[], pl0e_dm_06[], pl0e_dm_06_loop[], pl0e_dm_07[], pl0e_dm_07_loop[], pl0e_dm_08[],
	pl0e_dm_08_loop[], pl0e_dm_09[], pl0e_dm_09_loop[], pl0e_dm_34[], pl0e_dm_19[], pl0e_dm_20[], pl0e_dm_21[],
	pl0e_dm_22[], pl0e_dm_27[], pl0e_dm_32[], pl0e_dm_32_loop[], pl0e_dm_33[], pl0e_dm_33_loop[],
	pl0e_nml_52[], pl0e_dm_44[], pl0e_dm_23[], pl0e_dm_46[], pl0e_dm_36[], pl0e_dm_37[], pl0e_dm_39[],
	pl0e_dm_41[], pl0e_dm_42[], pl0e_dm_24[], pl0e_dm_26[], pl0e_dm_25[], pl0e_dm_25_loop[], pl0e_dm_47[],
	pl0e_dm_47_loop[], pl0e_dm_48[], pl0e_dm_48_loop[], pl0e_atck_00[], pl0e_atck_01[], pl0e_atck_20[],
	pl0e_atck_21[], pl0e_atck_02[], pl0e_atck_03[], pl0e_atck_04[], pl0e_atck_22[], pl0e_atck_06[],
	pl0e_atck_07[], pl0e_atck_08[], pl0e_atck_24[], pl0e_atck_09[], pl0e_atck_10[], pl0e_atck_25[],
	pl0e_atck_11[], pl0e_atck_12[], pl0e_atck_16[], pl0e_atck_13[], pl0e_atck_13_loop[],
	pl0e_atck_13_loop_loop[], pl0e_atck_17[], pl0e_atck_17_loop[], pl0e_atck_14[], pl0e_atck_18[],
	pl0e_atck_15[], pl0e_atck_15_loop[], pl0e_atck_19[], pl0e_atck_19_loop[], pl0e_nml_54[], pl0e_nml_55[],
	pl0e_nml_56[], pl0e_own_02[], pl0e_own_02_loop[], pl0e_own_00[], pl0e_own_01[], pl0e_own_01_loop[],
	pl0e_own_37[], pl0e_own_03[], pl0e_own_05[], pl0e_own_06[], pl0e_own_07[], pl0e_own_08[], pl0e_own_42[],
	pl0e_own_43[], pl0e_own_44[], pl0e_own_09[], pl0e_own_27[], pl0e_own_27_loop[], pl0e_own_28[],
	pl0e_own_29[], pl0e_own_31[], pl0e_own_31_loop[], pl0e_own_32[], pl0e_own_32_loop[], pl0e_own_33[],
	pl0e_own_34[], pl0e_unused_00[], pl0e_own_24[], pl0e_unused_01[], pl0e_own_11[], pl0e_own_41[],
	pl0e_own_41_loop[], pl0e_own_12[], pl0e_own_13[], pl0e_own_13_loop[], pl0e_own_16[], pl0e_own_16_loop[],
	pl0e_own_19[], pl0e_own_19_loop[], pl0e_own_20[], pl0e_own_20_loop[], pl0e_own_21[], pl0e_own_21_loop[],
	pl0e_own_38[], pl0e_own_38_loop[], pl0e_own_39[], pl0e_own_40[], pl0e_own_22[], pl0e_own_23[],
	pl0e_own_25[], pl0e_own_26[], pl0e_unused_02[], pl0e_shot_00[], pl0e_shot_01[], pl0e_shot_01_loop[],
	pl0e_shot_02[], pl0e_shot_03[], pl0e_shot_03_loop[], pl0e_shot_05[], pl0e_shot_05_loop[], pl0e_shot_07[],
	pl0e_shot_08[], pl0e_ef_00[], pl0e_ef_01[], pl0e_ef_02[], pl0e_ef_03[], pl0e_ef_04[], pl0e_ef_05[],
	pl0e_ef_06[], pl0e_ef_07[], pl0e_ef_07_loop[];
extern const Sint32 *const pl0e_unk_04[], *const pl0e_nml_tbl[], *const pl0e_own_tbl[], *const pl0e_atck_tbl[],
	*const pl0e_dm_tbl[], *const pl0e_shot_tbl[], *const pl0e_ef_tbl[];
extern const Sint32 *const *const pl0e_grp_tbl[];
extern const void *const pl0e_char_head[];

const void *const pl0e_char_head[] = {
	pl0e_grp_tbl, pl0e_unk_04, pl0e_shot_tbl, pl0e_ef_tbl,
};

const Sint32 *const pl0e_unk_04[] = {
	pl0e_own_00, pl0e_own_01, pl0e_own_11, pl0e_own_12, 0,
};

const Sint32 *const *const pl0e_grp_tbl[] = {
	pl0e_nml_tbl, pl0e_dm_tbl, pl0e_own_tbl, pl0e_atck_tbl, pl0e_nml_tbl, pl0e_dm_tbl,
	pl0e_own_tbl, pl0e_atck_tbl, pl0e_nml_tbl, pl0e_dm_tbl, pl0e_own_tbl, pl0e_atck_tbl,
};

const Sint32 *const pl0e_nml_tbl[] = {
	pl0e_nml_00, pl0e_nml_01, pl0e_nml_02, pl0e_nml_03, pl0e_nml_04, pl0e_nml_05,
	pl0e_nml_06, pl0e_nml_07, pl0e_nml_08, pl0e_nml_09, pl0e_nml_10, pl0e_nml_11,
	pl0e_nml_12, pl0e_nml_13, pl0e_nml_14, pl0e_nml_15, pl0e_nml_16, pl0e_nml_17,
	pl0e_nml_18, pl0e_nml_18, pl0e_nml_20, pl0e_nml_21, pl0e_nml_22, pl0e_nml_23,
	pl0e_nml_24, pl0e_nml_25, pl0e_nml_26, pl0e_nml_27, pl0e_nml_27, pl0e_nml_27,
	pl0e_nml_30, pl0e_nml_30, pl0e_nml_32, pl0e_nml_33, pl0e_nml_34, pl0e_nml_34,
	pl0e_nml_36, pl0e_nml_37, pl0e_nml_34, pl0e_nml_39, pl0e_nml_40, pl0e_nml_27,
	pl0e_nml_42, pl0e_nml_42, pl0e_nml_44, pl0e_nml_45, pl0e_nml_46, pl0e_nml_47,
	pl0e_nml_48, pl0e_nml_44, pl0e_nml_27, pl0e_nml_51, pl0e_nml_52, pl0e_nml_52,
	pl0e_nml_54, pl0e_nml_55, pl0e_nml_56, pl0e_nml_56, pl0e_nml_55, pl0e_nml_55,
	pl0e_nml_00, pl0e_nml_00, pl0e_nml_00, pl0e_nml_00, 0,
};

const Sint32 *const pl0e_own_tbl[] = {
	pl0e_own_00, pl0e_own_01, pl0e_own_02, pl0e_own_03, pl0e_own_03, pl0e_own_05,
	pl0e_own_06, pl0e_own_07, pl0e_own_08, pl0e_own_09, pl0e_own_09, pl0e_own_11,
	pl0e_own_12, pl0e_own_13, pl0e_own_13, pl0e_own_13, pl0e_own_16, pl0e_own_16,
	pl0e_own_16, pl0e_own_19, pl0e_own_20, pl0e_own_21, pl0e_own_22, pl0e_own_23,
	pl0e_own_24, pl0e_own_25, pl0e_own_26, pl0e_own_27, pl0e_own_28, pl0e_own_29,
	pl0e_own_24, pl0e_own_31, pl0e_own_32, pl0e_own_33, pl0e_own_34, pl0e_own_24,
	pl0e_own_31, pl0e_own_37, pl0e_own_38, pl0e_own_39, pl0e_own_40, pl0e_own_41,
	pl0e_own_42, pl0e_own_43, pl0e_own_44, 0,
};

const Sint32 *const pl0e_atck_tbl[] = {
	pl0e_atck_00, pl0e_atck_01, pl0e_atck_02, pl0e_atck_03, pl0e_atck_04, pl0e_atck_04,
	pl0e_atck_06, pl0e_atck_07, pl0e_atck_08, pl0e_atck_09, pl0e_atck_10, pl0e_atck_11,
	pl0e_atck_12, pl0e_atck_13, pl0e_atck_14, pl0e_atck_15, pl0e_atck_16, pl0e_atck_17,
	pl0e_atck_18, pl0e_atck_19, pl0e_atck_20, pl0e_atck_21, pl0e_atck_22, pl0e_atck_22,
	pl0e_atck_24, pl0e_atck_25, pl0e_nml_00, pl0e_nml_00, pl0e_nml_00, pl0e_nml_00,
	pl0e_nml_00, pl0e_nml_00, 0,
};

const Sint32 *const pl0e_dm_tbl[] = {
	pl0e_dm_00, pl0e_dm_01, pl0e_dm_02, pl0e_dm_03, pl0e_dm_04, pl0e_dm_05,
	pl0e_dm_06, pl0e_dm_07, pl0e_dm_08, pl0e_dm_09, pl0e_nml_21, pl0e_nml_22,
	pl0e_nml_23, pl0e_nml_24, pl0e_nml_25, pl0e_nml_26, pl0e_nml_27, pl0e_nml_27,
	pl0e_nml_27, pl0e_dm_19, pl0e_dm_20, pl0e_dm_21, pl0e_dm_22, pl0e_dm_23,
	pl0e_dm_24, pl0e_dm_25, pl0e_dm_26, pl0e_dm_27, pl0e_dm_19, pl0e_dm_21,
	pl0e_nml_30, pl0e_nml_30, pl0e_dm_32, pl0e_dm_33, pl0e_dm_34, pl0e_nml_00,
	pl0e_dm_36, pl0e_dm_37, pl0e_dm_37, pl0e_dm_39, pl0e_dm_39, pl0e_dm_41,
	pl0e_dm_42, pl0e_nml_52, pl0e_dm_44, pl0e_nml_27, pl0e_dm_46, pl0e_dm_47,
	pl0e_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 41: pl_swalk_set; dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0e_nml_27[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     0,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_27 ),
};

/* nml 0: pl0e_win0, pl0e_appear2, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over,
   pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl0e_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,     0,     -1,   1,    0,   3,     0,   1,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     1,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     2,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     3,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     4,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     5,     -1,   1,    0,   3,     0,   1,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     6,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     7,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     9,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   3,     0,   1,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    11,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   3,     0,   1,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    13,     -1,   1,    0,   3,     0,   1,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_00 ),
};

/* nml 2: em_mv20, pl_walk_set */
const Sint32 pl0e_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   1,    0,   3,     0,   5,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_02_loop[] = {
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   1,    0,   3,     0,   2,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    26,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    27,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    28,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,   1,    0,   3,     0,   2,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    31,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    32,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    33,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    22,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    23,     -1,   1,    0,   3,     0,   2,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    24,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    25,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    26,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    27,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    28,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    29,     -1,   1,    0,   3,     0,   2,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    30,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    31,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    32,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    33,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    22,     -1,   1,    0,   3,     0,   2,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_02_loop ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl0e_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   6,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_03_loop[] = {
	CG_FRAME(     3,          0,    0,    0,    35,     -1,   1,    0,   3,     0,   3,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    37,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   3,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    34,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    35,     -1,   1,    0,   3,     0,   3,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    36,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    37,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    38,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    39,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    40,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   3,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    44,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    45,     -1,   1,    0,   3,     0,   3,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    34,     -1,   1,    0,   3,     0,   3,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_03_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0e_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    80,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_11[] = {
	CG_FRAME(     2,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_12[] = {
	CG_FRAME(     2,  FRAME_END,    0,    0,    82,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 36: pl0e_appear0 */
const Sint32 pl0e_nml_36[] = {
	CG_FRAME(     3,          0,    0,    0,   159,     -1,   1,    0,   3,     0,  10,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   160,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   161,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   162,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   163,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   164,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   165,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   166,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   167,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   168,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   1,    0,   3,     0,  10,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    0,   170,     -1,   1,    0,   3,     0,  11,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   171,     -1,   1,    0,   3,     0,  11,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   171,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0e_nml_21[] = {
	CG_FRAME(     4,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0e_nml_22[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     1, 160,     88,     0,      0,    0,     0 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0e_nml_23[] = {
	CG_FRAME(     4,          0,    0,    0,    97,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    96,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    95,     -1,   1,    0,   3,     0,   0,     1,   0,     40,     0,      0,    0,     0 ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0e_nml_24[] = {
	CG_FRAME(     4,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0e_nml_25[] = {
	CG_FRAME(    22,  FRAME_END,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     2, 160,     88,     0,      0,    0,     0 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0e_nml_26[] = {
	CG_FRAME(     4,          0,    0,    0,   100,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    98,     -1,   2,    0,   3,     0,   0,     2,   0,     88,     0,      0,    0,     0 ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0e_nml_32[] = {
	CG_FRAME(     1,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47, 0x3028,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_32_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   101,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   102,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_32_loop ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl0e_nml_37[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,  14,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52,     -1,  14,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    53, 0x3028,  14,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_37_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   103,     -1,  14,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   104,     -1,  14,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_37_loop ),
};

/* nml 34: pl0e_catch1; nml 35: pl0e_catch1; nml 38: pl0e_roll1, pl_dash_ism1 */
const Sint32 pl0e_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,    60, 0x3036,   1,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    61,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    62,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0e_nml_33[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    47, 0x3028,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_33_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   107,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   108,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_33_loop ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0e_nml_39[] = {
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   2,     0, 144,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   116,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   117,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   118,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   119,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   120,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   121,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   122,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   123,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   124,     -1,   1,    0,   3,     0,   2,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_39 ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0e_nml_40[] = {
	CG_FRAME(     3,          0,    0,    0,   115,     -1,   1,    0,   3,     0,   2,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   125,     -1,   1,    0,   3,     0,   2,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_00 ),
};

/* nml 30: pl_escape_set; nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl0e_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   138,     -1,   1,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   139,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   140,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   141,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   143,     -1,  12,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   144,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   145,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   144,     -1,  12,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_30_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_30_loop ),
};

const Sint32 pl0e_nml_44[] = {
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   1,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   176,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   177,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   178,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   179,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180, 0x1340,   1,    0,   3,     0,   0,     0, 152,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182, 0x3014,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_44_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   1,    0,   3,     0,  13,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   1,    0,   3,     0,  13,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   186,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   184,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   186,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_44_loop ),
};

const Sint32 pl0e_nml_45[] = {
	CG_FRAME(     3,          0,    0,    0,   187,     -1,   1,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   189,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   190,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   191,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   192,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   193,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   195, 0x1340,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   197, 0x3013,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_45_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   198,     -1,   1,    0,   3,     0,  13,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   1,    0,   3,     0,  13,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   201,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   198,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   201,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_45_loop ),
};

const Sint32 pl0e_nml_46[] = {
	CG_FRAME(     3,          0,    0,    0,   202,     -1,   1,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   206,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   210, 0x1340,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   211,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212, 0x3013,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_46_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   1,    0,   3,     0,  13,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,   1,    0,   3,     0,  13,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   215,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   214,     -1,   1,    0,   3,     0,  13,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   215,     -1,   1,    0,   3,     0,  13,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_46_loop ),
};

const Sint32 pl0e_nml_47[] = {
	CG_FRAME(    20,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   7,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    40,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   7,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   218, 0x3012,   1,    0,   3,     0,   7,     0, 127,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_47_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,   219,     -1,   1,    0,   3,     0,   7,     0, 127,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_47_loop ),
};

const Sint32 pl0e_nml_48[] = {
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   8,     0, 146,     40,     0,      0,    0,     0 ),
	CG_FRAME(    69,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   8,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   221, 0x300f,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_48_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   8,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   223,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   228, 0x1340,   1,    0,   3,     0,   8,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   229,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   230,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   232,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   233,     -1,   1,    0,   3,     0,   8,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   234,     -1,   1,    0,   3,     0,   8,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_48_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0e_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   3,     0,  12,     0, 153,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_42_loop[] = {
	CG_FRAME(     1,          0,    0,    0,   158,     -1,   1,    0,   3,     0,  12,     0, 149,     88,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   158,     -1,   1,    0,   3,     0,  12,     0, 153,     88,     0,      0,    0,     0 ),
	CG_FRAME(    38, FRAME_LOOP,    0,    0,   158,     -1,   1,    0,   3,     0,  12,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_42_loop ),
};

/* nml 18: pl_mv030, pl_mv039; nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0e_nml_18[] = {
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    48,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    49,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    50,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    52,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    53,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl0e_nml_51[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_51 ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0e_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_16_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_16_loop ),
};

/* nml 17: pl0e_sp062, pl0e_land_sub, pl_mv031, pl_mv033 */
const Sint32 pl0e_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_17_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_17_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0e_nml_20[] = {
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_20_loop[] = {
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_20_loop ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0e_nml_04[] = {
	CG_FRAME(     2,          0,    0,    0,    77,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_05[] = {
	CG_FRAME(     2,          0,    0,    0,    78,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_06[] = {
	CG_FRAME(     3,  FRAME_END,    0,    0,    79,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0e_nml_01[] = {
	CG_FRAME(     3,          0,    0,    0,    14,     -1,   2,    0,   3,     0,   9,     0, 160,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    15,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    16,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    19,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    21,     -1,   2,    0,   3,     0,   9,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_01 ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0e_nml_07[] = {
	CG_FRAME(     3,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_08[] = {
	CG_FRAME(     3,          0,    0,    0,    75,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_09[] = {
	CG_FRAME(     3,  FRAME_END,    0,    0,    76,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0e_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    84,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_14[] = {
	CG_FRAME(     2,          0,    0,    0,    85,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_nml_15[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    86,     -1,   2,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_01 ),
};

const Sint32 pl0e_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   583,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   584,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   585,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   586,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   587,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   588,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   589,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   590,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   591,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   627,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   628,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   629,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   630,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   603,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   604,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   605,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   606,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   607,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   608,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   609,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   610,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   611,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   612,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   613,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   599,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   600,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   601,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   596,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   597,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   598,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_00 ),
};

const Sint32 pl0e_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   583,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   584,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0e_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   583,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_01_loop ),
};

const Sint32 pl0e_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   584,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   585,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   584,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0e_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   583,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl0e_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   585,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   586,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   585,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   584,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0e_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   583,     -1,  16,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_03_loop ),
};

const Sint32 pl0e_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   587,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0e_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   587,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0e_dm_04_loop ),
};

const Sint32 pl0e_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   588,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   589,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   588,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0e_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   587,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0e_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0e_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   589,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   590,     -1,  23,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   589,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   588,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0e_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   587,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0e_dm_06_loop ),
};

const Sint32 pl0e_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   592,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0e_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   592,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0e_dm_07_loop ),
};

const Sint32 pl0e_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   593,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   594,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   593,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0e_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   592,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0e_dm_08_loop ),
};

const Sint32 pl0e_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   594,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   595,     -1,  27,    0,   3,     0,   0,     0,   0,     40,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   594,     -1,  26,    0,   3,     0,   0,     0,   0,     40,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   593,     -1,  25,    0,   3,     0,   0,     0,   0,     40,     0,      9,    0,     0 ),
};

const Sint32 pl0e_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   592,     -1,  24,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_NEXT( pl0e_dm_09_loop ),
};

const Sint32 pl0e_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   589,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
};

const Sint32 pl0e_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   604,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   605,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0e_dm_20[] = {
	CG_FRAME(     4,          0,    0,    0,   608,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      8,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   609,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0e_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   610,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0e_dm_22[] = {
	CG_FRAME(     1,          0,    0,    0,   611,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   612,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   613,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   614,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0e_dm_27[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    89,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,     12,    0,     0 ),
	CG_NEXT( pl0e_dm_27 ),
};

const Sint32 pl0e_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   591,     -1,   4,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   591,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_32_loop ),
};

const Sint32 pl0e_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   589,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   627,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   628,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   630,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   627,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   628,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   630,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   605,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0e_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   606,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl0e_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl0e_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    95,     -1,   1,    0,  22,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0, 149,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   125,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl0e_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    98,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   150,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   151,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   152,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   153,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   599,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   600,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   601,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   597,     -1,   8,    0,   3,     0,   0,    -1, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   598,     -1,   8,    0,   3,     0,   0,    -1,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl0e_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   603,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     13,    0,     0 ),
};

const Sint32 pl0e_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   604,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     14,    0,     0 ),
};

const Sint32 pl0e_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   605,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0e_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   606,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
};

const Sint32 pl0e_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   607,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     17,    0,     0 ),
	CG_NEXT( pl0e_dm_42 ),
};

const Sint32 pl0e_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   604,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    64,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    65,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    66,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    68,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1,   7,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0e_dm_26[] = {
	CG_FRAME(    12,          0,    0,    0,   623,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   624,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   625,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   626,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0e_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   4,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   4,     0,   0,     40,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    0,    92,     -1,   6,    0,   3,     0,   4,     0,   0,     40,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   4,     0,   0,     40,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   4,     0,   0,     40,     0,      0,    4,     0 ),
};

const Sint32 pl0e_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0e_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   587,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   631,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   632,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   633, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   634,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   635,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   636,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   637,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   638,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   639,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   640,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   613, 0x1332,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   614,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    89,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    90,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    91,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    92,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    93,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    94,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0e_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   587,     -1,   6,    0,   3,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   631,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   632,     -1,   6,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   633, 0x1340,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   634,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   635,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   636,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   637,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   638,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   639,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   640,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   613, 0x1332,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   614,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_dm_48_loop[] = {
	CG_FRAME(    40, FRAME_LOOP,    0,    0,    89,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_dm_48_loop ),
};

const Sint32 pl0e_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   243, 0x1120,  48,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   244,     -1,  48,    1,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   245,     -1,  48,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   245,     -1,  48,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_01[] = {
	CG_FRAME(     3,          0,    0,    0,   266, 0x1120,  28,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   267,     -1,  28,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   268,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   268,     -1,  28,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   334,     -1,   1,    0,   0,     0,   0,     0, 126,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   335,     -1,  49,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336, 0x1221,  49,    0,   1,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   338,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   339,     -1,  50,   99,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,  50,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   341,     -1,  49,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   342,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,   349,     -1,  51,    0,   0,     0,   0,     0, 126,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350, 0x1221,  51,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   351,     -1,  52,  100,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   352,     -1,  52,  100,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  51,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   354,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   246,     -1,   2,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   247, 0x1221,  29,    5,   4,     0,   0,     0, 155,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   248,     -1,  29,   68,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   249,     -1,  29,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   250,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_03[] = {
	CG_FRAME(     2,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,  30,    0,   0,     0,   0,     0, 159,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   271,     -1,  30,    0,   0,     0,   0,     0, 208,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   272, 0x1221,  30,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   273,     -1,  31,    6,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   274,     -1,  31,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   275,     -1,  30,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   276,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_04[] = {
	CG_FRAME(     4,          0,    0,    0,   251, 0x1123,   1,    0,   0,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   252,     -1,  32,    3,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   253,     -1,  32,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   253,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   343,     -1,   1,    0,   0,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,  53,    0,   0,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   345, 0x1224,  53,    0,   0,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   346,     -1,  54,  101,   4,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   347,     -1,  54,  101,   0,     0,   0,     0, 108,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   348,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_06[] = {
	CG_FRAME(     4,          0,    0,    0,   254,     -1,   1,    0,   0,     0,   0,     0, 153,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   255, 0x1224,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   256,     -1,  33,    7,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   257,     -1,  33,   69,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   258,     -1,  33,   70,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   259,     -1,  33,   71,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   260,     -1,  33,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   261,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   263,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   265,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   265,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_07[] = {
	CG_FRAME(     3,          0,    0,    0,   277,     -1,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   278,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279, 0x1224,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   280,     -1,  34,    8,   4,     0,   0,     0, 211,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   281,     -1,  35,   72,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   282,     -1,  35,   72,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   283,     -1,  35,   72,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   284,     -1,  35,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   285,     -1,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   290,     -1,   2,    0,   0,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   288, 0x1120,   2,    9,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   289,     -1,   2,   73,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   290,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_24[] = {
	CG_FRAME(     4,          0,    0,    0,   356, 0x1221,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   357,     -1,  55,  102,   4,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   358,     -1,  55,  102,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,  55,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   359,     -1,  55,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   292,     -1,   2,    0,   0,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   293,     -1,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   294, 0x1221,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,  36,   11,   0,     0,   0,     0, 211,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   296,     -1,  36,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   297,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   298,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   299,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   301, 0x1123,   2,    0,   0,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   302,     -1,  37,   10,   0,     0,   0,     0, 126,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   303,     -1,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   -1,   303,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_25[] = {
	CG_FRAME(     4,          0,    0,    0,   361, 0x1224,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   362,     -1,  56,  103,   4,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  56,  103,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,  56,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   364,     -1,  56,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   305,     -1,   2,    0,   0,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   306,     -1,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   307, 0x1224,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   308,     -1,  38,   12,   0,     0,   0,     0, 211,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   309,     -1,  38,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   310,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   311,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   312,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* atck 12: pl0e_jatck_set */
const Sint32 pl0e_atck_12[] = {
	CG_FRAME(     4,          0,    0,    0,   313, 0x1120,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,  39,   13,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,  39,   13,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,  39,   13,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,  39,   13,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,  39,   13,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   315,     -1,  39,   13,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_13_loop ),
};

/* atck 16: pl0e_jatck_set */
const Sint32 pl0e_atck_16[] = {
	CG_FRAME(     4,          0,    0,    0,   313, 0x1120,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,  39,   17,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,  39,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,  39,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   315,     -1,  39,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   316,     -1,  39,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   315,     -1,  39,   17,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_13_loop ),
};

/* atck 13: pl0e_jatck_set */
const Sint32 pl0e_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1221,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,  40,   15,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   323,     -1,  40,   15,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_13_loop_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_13_loop_loop ),
};

/* atck 17: pl0e_jatck_set */
const Sint32 pl0e_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   317,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   318,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   319,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   320,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1221,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,  40,   19,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   323,     -1,  40,   19,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_17_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_17_loop ),
};

/* atck 14: pl0e_jatck_set */
const Sint32 pl0e_atck_14[] = {
	CG_FRAME(     2,          0,    0,    0,   324, 0x1123,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  41,   14,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  41,   14,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  41,   14,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  41,   14,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  41,   14,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   326,     -1,  41,   14,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_13_loop ),
};

/* atck 18: pl0e_jatck_set */
const Sint32 pl0e_atck_18[] = {
	CG_FRAME(     2,          0,    0,    0,   324, 0x1123,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,  41,   18,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  41,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  41,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   326,     -1,  41,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327,     -1,  41,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   326,     -1,  41,   18,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_13_loop ),
};

/* atck 15: pl0e_jatck_set */
const Sint32 pl0e_atck_15[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329, 0x1224,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  42,   16,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  42,   16,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   332,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_15_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_15_loop ),
};

/* atck 19: pl0e_jatck_set */
const Sint32 pl0e_atck_19[] = {
	CG_FRAME(     3,          0,    0,    0,   328,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329, 0x1224,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330,     -1,  42,   20,   4,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  42,   20,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   332,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   333,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_atck_19_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_atck_19_loop ),
};

/* nml 54: pl0e_sp040, pl_move20 */
const Sint32 pl0e_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl0e_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* nml 56: pl0e_sp041, pl_move21; nml 57: pl_move21 */
const Sint32 pl0e_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,   112,     -1,   1,    0,   3,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0, 154,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   113,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_02[] = {
	CG_FRAME(     3,          0,    0,    0,   126,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   127,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   128,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   130,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   131,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_02_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_02_loop ),
};

/* own 0: pl0e_nage00 */
const Sint32 pl0e_own_00[] = {
	CG_FRAME(     6,          0,    0,    0,   563,     -1,   1,    0,   0,     0,   0,     0,   0,     40,    11,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   564,     -1,   1,    0,   0,     0,   0,     0, 160,     40,    12,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   565,     -1,   1,    0,   0,     0,   0,     0,   0,     40,    13,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   566, 0x300a,   1,    0,   0,     0,   0,     0,   0,     40,    14,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   567,     -1,   1,    0,   0,     0,   0,     0,   0,     40,    15,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   568,     -1,   1,    0,   0,     0,   0,     0, 164,     40,    16,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   569,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   570,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 1: pl0e_nage10 */
const Sint32 pl0e_own_01[] = {
	CG_FRAME(     8,          0,    0,    0,   535,     -1,   1,    0,   0,     0,   0,     0, 147,     40,    17,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   537, 0x3013,   1,    0,   0,     0,   0,     0, 157,     40,    18,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   0,     0,   0,     0,   0,     40,    19,      0,    0,     0 ),
	CG_FRAME(    28,          0,    0,    1,   539,     -1,   1,    0,   0,     0,   0,     0,   0,     40,    20,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   539, 0x302a,   1,    0,   0,     0,   0,     0,   0,     40,    20,      0,    0,     0 ),
};

const Sint32 pl0e_own_01_loop[] = {
	CG_FRAME(     4,          0,    0,   -1,   539,     -1,   1,    0,   0,     0,   0,     0, 147,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,   1,    0,   0,     0,   0,     0, 157,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   539,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   539,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_01_loop ),
};

/* own 37: pl0e_nage14 */
const Sint32 pl0e_own_37[] = {
	CG_FRAME(     6,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_03[] = {
	CG_FRAME(     3,          0,    0,    0,   414, 0x3018,   1,    0,   3,     0,   0,     0, 153,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  57,    0,   3,     0,   0,     0, 151,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  57,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  57,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   418,     -1,  57,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   419, 0x3029,  57,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   420,     -1,  57,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   421,     -1,  57,    0,   3,     0,   0,     0, 153,     40,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   422,     -1,  57,    0,   3,     0,   0,     0, 151,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   422,     -1,  57,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_05[] = {
	CG_FRAME(     3,          0,    0,    0,   464, 0x3018,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   466,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   468,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   469,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   470, 0x3029,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   472,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    20,  FRAME_END,    0,    0,   472,     -1,  43,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_06[] = {
	CG_FRAME(     3,          0,    0,    0,   464, 0x3018,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   465,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   468,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   469,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   470, 0x3029,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   471,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   472,     -1,  43,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    20,  FRAME_END,    0,    0,   472,     -1,  43,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 7: pl0e_sp030 (7 + atck_level) */
const Sint32 pl0e_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   483, 0x3019,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,  58,   56,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485, 0x1021,   1,   57,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   486,     -1,  44,   58,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   486,     -1,  44,   58,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   486,     -1,  44,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   483, 0x3019,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   484,     -1,   9,   59,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   485, 0x1021,  44,   60,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   486,     -1,  44,   61,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   486,     -1,  44,   61,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   486,     -1,  44,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 42: pl0e_sp0d0 (42 + atck_level) */
const Sint32 pl0e_own_42[] = {
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   572, 0x3010,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   573,     -1,   1,   75,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   574, 0x1021,  44,   76,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x300a,  44,   77,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x1024,  44,   77,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,  44,   78,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,  44,   79,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  44,   80,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  44,   81,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  44,   82,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   582,     -1,  44,   82,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_43[] = {
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   572, 0x3010,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   573,     -1,   1,   83,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   574, 0x1021,  44,   84,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x300a,  44,   85,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x1024,  44,   85,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,  44,   86,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,  44,   87,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  44,   88,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  44,   89,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  44,   90,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   582,     -1,  44,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_44[] = {
	CG_FRAME(     4,          0,    0,    0,   571,     -1,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   572, 0x3010,   9,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   572,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   573,     -1,   1,   91,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   574, 0x1021,  44,   92,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x300a,  44,   93,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x1024,  44,   93,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   578,     -1,  44,   94,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,  44,   95,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  44,   96,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  44,   97,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  44,   98,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,   582,     -1,  44,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 9: pl0e_sp033 (9 + atck_level), pl0e_sp0d5 */
const Sint32 pl0e_own_09[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,  44,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,  44,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,  44,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_09 ),
};

const Sint32 pl0e_own_27[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52, 0x301d,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    53,     -1,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505, 0x3028,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_27_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   506,     -1,   3,   27,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_27_loop ),
};

const Sint32 pl0e_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0, 145,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0, 157,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_29[] = {
	CG_FRAME(     2,          0,    0,   16,   243,     -1,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244, 0x1024,   1,   28,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251, 0x1024,   1,    0,   0,     0,   0,     0, 123,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   1,   29,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266, 0x1024,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   267,     -1,   1,   30,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   268,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243, 0x1024,   1,    0,   0,     0,   0,     0, 127,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,   31,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251, 0x1024,   1,    0,   0,     0,   0,     0, 123,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   1,   32,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   253,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   349, 0x1024,   1,    0,   0,     0,   0,     0, 126,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,   33,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   352,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   353,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334, 0x1024,   1,    0,   0,     0,   0,     0, 126,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   335,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   336,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   337,     -1,   1,   34,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   340,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   341,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247, 0x1024,   1,    0,   0,     0,   0,     0, 119,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,   35,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   249,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   254,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1024,   1,    0,   0,     0,   0,     0, 208,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,   36,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   1,   37,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,   1,   38,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,   1,   39,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263, 0x301e,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1, -128,   203, 0x1024,   1,    0,   0,     0,   0,     0, 111,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   204,     -1,   1,   40,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   205,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   206,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   207,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   209,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1, -128,   203,     -1,   1,    0,   0,     0,   0,     0, 111,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   204,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   205,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   206,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   207,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0, -128,   209,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_31[] = {
	CG_FRAME(     3,          0,    0,    0,    54,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_31_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_31_loop ),
};

const Sint32 pl0e_own_32[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    52, 0x301d,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,    53,     -1,  11,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505, 0x3028,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_32_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   505,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   505,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   506,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,   506,     -1,   3,   27,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_32_loop ),
};

const Sint32 pl0e_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    54,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_34[] = {
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   370, 0x1024,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,   43,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   371,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   366, 0x1024,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   367,     -1,   1,   44,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   368,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   313, 0x1021,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   314,     -1,   1,   45,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   324, 0x1024,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325,     -1,   1,   46,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   321, 0x1021,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   322,     -1,   1,   47,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   323,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   255, 0x1024,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,   1,   48,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   257,     -1,   1,   49,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   258,     -1,   1,   50,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,   1,   51,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   260,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   344,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   345, 0x301e,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   204, 0x1024,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1, -128,   205,     -1,   1,   52,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   206,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   207,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   209,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   203,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   204,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   205,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   206,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   207,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0, -128,   208,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0, -128,   209,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_unused_00[] = {	/* nothing reaches it */
	0x00004758,
};

/* own 24: pl0e_sp049, pl0e_jnage5 */
const Sint32 pl0e_own_24[] = {
	CG_FRAME(     5,          0,    0,    0,    64,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    65,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    66,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    68,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    69,     -1,   3,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    70,     -1,   3,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_unused_01[] = {	/* nothing reaches it */
	0x000047e8,
};

/* own 11: pl0e_sp043 */
const Sint32 pl0e_own_11[] = {
	CG_FRAME(     3,          0,    0,    0,   487, 0x3028,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
};

/* own 41: pl0e_jnage0 */
const Sint32 pl0e_own_41[] = {
	CG_FRAME(     3,          0,    0,    1,   488,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   488,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    2,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   491,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   492,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   493,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   494,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     1,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   495,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     2,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   496,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   497,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   498,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     5,      0,    0,     0 ),
};

const Sint32 pl0e_own_41_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   499, 0x1021,   0,    0,   0,     0,   0,     0,   0,     40,     6,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   500,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   501,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     8,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   502,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     9,      0,    0,     0 ),
	CG_NEXT( pl0e_own_41_loop ),
};

/* own 12: pl0e_sp048, pl0e_jnage4 */
const Sint32 pl0e_own_12[] = {
	CG_FRAME(     3,  FRAME_END,    0,    0,   500, 0x3035,   0,    0,   0,     0,   0,     0,   0,     88,    10,      0,    0,     0 ),
};

/* own 13: pl0e_sp070 */
const Sint32 pl0e_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   508, 0x301c,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   507, 0x3028,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_13_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   507,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   508,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_13_loop ),
};

const Sint32 pl0e_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   506, 0x301c,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   505, 0x3028,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_16_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   505,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   506,     -1,   0,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_16_loop ),
};

/* own 19: pl0e_sp075 (19 + atck_level), pl0e_sp076 (19 + atck_level), pl0e_sp0c5 (19 + atck_level) */
const Sint32 pl0e_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   509,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   510,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510, 0x3035,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x3009,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1024,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,  45,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   513,     -1,  45,   62,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  45,   63,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   515,     -1,  45,   64,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_19_loop ),
};

const Sint32 pl0e_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   509,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   510,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510, 0x3035,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x3009,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1024,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,  45,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_20_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   513,     -1,  45,   62,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1,  45,   63,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   515,     -1,  45,   64,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_20_loop ),
};

const Sint32 pl0e_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   509,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   510,     -1,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   510, 0x3035,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x3009,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   511, 0x1024,   3,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,  45,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_21_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   513,     -1,  45,   62,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   514,     -1,  45,   63,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   515,     -1,  45,   64,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_21_loop ),
};

/* own 38: pl0e_jatck_set, pl0e_sp050 */
const Sint32 pl0e_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   513, 0x1024,  46,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   513, 0x3009,  46,   53,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  46,   54,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   515,     -1,  46,   55,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_38_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   513,     -1,  46,   53,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  46,   54,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   515,     -1,  46,   55,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_38_loop ),
};

/* own 39: pl0e_sp051 */
const Sint32 pl0e_own_39[] = {
	CG_FRAME(     4,          0,    0,    0,   513,     -1,  46,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  46,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   515,     -1,  46,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_own_39 ),
};

/* own 40: pl0e_sp051, pl0e_sp052 */
const Sint32 pl0e_own_40[] = {
	CG_FRAME(     2,          0,    0,    0,    47,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    46,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   535,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    46,          0,    0,    1,   536,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   539,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   539,     -1,  47,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_own_23[] = {
	CG_FRAME(     4,          0,    0,    0,   540,     -1,  47,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  47,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   542,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   544,     -1,   1,    0,   0,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 25: pl0e_sp0a0 */
const Sint32 pl0e_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   1,    0,   0,     0,   5,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   0,     0,   7,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   219,     -1,   1,    0,   0,     0,   7,     0,   0,     88,     0,      0,    0,     0 ),
};

/* own 26: pl0e_sp0a2 */
const Sint32 pl0e_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    56,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    58,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    59,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_nml_51 ),
};

const Sint32 pl0e_unused_02[] = {	/* nothing reaches it */
	0x00010002,
	0xffffffff,
	0x00000000,
};

const Sint32 *const pl0e_shot_tbl[] = {
	pl0e_shot_00, pl0e_shot_01, pl0e_shot_02, pl0e_shot_03, pl0e_shot_03, pl0e_shot_05,
	pl0e_shot_05, pl0e_shot_07, pl0e_shot_08, 0,
};

const Sint32 pl0e_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,   842,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   843,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   844,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   845,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   846,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   847,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   848,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   849,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   850,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   851,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   852,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   853,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   854,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   855,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   856,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   857,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   858,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   859,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   861,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   488,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   489,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   490,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_shot_01_loop ),
};

const Sint32 pl0e_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,   516,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   517,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   518,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   519,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   520,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   521,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   522,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   523,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   524,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   525,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   526,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   527,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   528,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   529,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   530,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   531,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   532,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   533,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_03[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_03_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_shot_03_loop ),
};

const Sint32 pl0e_shot_05[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_05_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0e_shot_05_loop ),
};

const Sint32 pl0e_shot_07[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0e_shot_08[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 *const pl0e_ef_tbl[] = {
	pl0e_ef_00, pl0e_ef_01, pl0e_ef_02, pl0e_ef_03, pl0e_ef_04, pl0e_ef_05,
	pl0e_ef_06, pl0e_ef_07, 0,
};

const Sint32 pl0e_ef_00[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   503,     -1 ),
	CG_EF_FRAME(     2,  FRAME_END,    0,    0,   504,     -1 ),
};

const Sint32 pl0e_ef_01[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   653,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   654,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   655,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   656,     -1 ),
	CG_NEXT( pl0e_ef_01 ),
};

const Sint32 pl0e_ef_02[] = {
	CG_EF_FRAME(     9,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   666,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   667,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   668,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   671,     -1 ),
	CG_EF_FRAME(     9, FRAME_LOOP,    0,    0,   672,     -1 ),
	CG_NEXT( pl0e_ef_02 ),
};

const Sint32 pl0e_ef_03[] = {
	CG_EF_FRAME(     9,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   666,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   667,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   668,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   671,     -1 ),
	CG_EF_FRAME(     9, FRAME_LOOP,    0,    0,   672,     -1 ),
	CG_NEXT( pl0e_ef_03 ),
};

const Sint32 pl0e_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    0,   665,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   666,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   667,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   668,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   669,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   670,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    0,   671,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,   672,     -1 ),
	CG_NEXT( pl0e_ef_04 ),
};

const Sint32 pl0e_ef_05[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   869,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   870,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   871,     -1 ),
};

const Sint32 pl0e_ef_06[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   648,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   649,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   650,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   651,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   652,     -1 ),
	CG_EF_FRAME(     3,  FRAME_END,    0,    0,   652,     -1 ),
};

const Sint32 pl0e_ef_07[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   865,     -1 ),
};

const Sint32 pl0e_ef_07_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   866,     -1,   3,  128,   0,     0,  99,     3, 255,    255,   168,     86,    0,     0 ),
};
