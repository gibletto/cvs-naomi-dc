/* Zangief (fighter 04): the animations, PL04_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl
   points here, at the head (PL_CHAR_HEAD).

   pl04_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl04_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl04.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl04_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl04_shot_NN, pl04_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl04_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl04_hit.c)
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

extern const Sint32 pl04_nml_00[], pl04_nml_01[], pl04_nml_02[], pl04_nml_03[], pl04_nml_04[], pl04_nml_05[],
	pl04_nml_06[], pl04_nml_06_loop[], pl04_nml_07[], pl04_nml_08[], pl04_nml_09[], pl04_nml_09_loop[],
	pl04_nml_10[], pl04_nml_11[], pl04_nml_12[], pl04_nml_12_loop[], pl04_nml_13[], pl04_nml_14[],
	pl04_nml_15[], pl04_nml_15_loop[], pl04_nml_16[], pl04_nml_16_loop[], pl04_nml_17[], pl04_nml_17_loop[],
	pl04_nml_18[], pl04_nml_51[], pl04_nml_19[], pl04_nml_19_loop[], pl04_nml_20[], pl04_nml_20_loop[],
	pl04_nml_21[], pl04_nml_22[], pl04_nml_23[], pl04_nml_23_loop[], pl04_nml_24[], pl04_nml_25[],
	pl04_nml_26[], pl04_nml_26_loop[], pl04_nml_27[], pl04_nml_28[], pl04_nml_29[], pl04_nml_29_loop[],
	pl04_dm_30[], pl04_dm_31[], pl04_nml_30[], pl04_nml_31[], pl04_unused_00[], pl04_nml_32[], pl04_nml_34[],
	pl04_nml_37[], pl04_nml_38[], pl04_nml_33[], pl04_nml_35[], pl04_nml_39[], pl04_nml_39_loop[],
	pl04_nml_40[], pl04_nml_36[], pl04_nml_36_loop[], pl04_nml_64[], pl04_nml_64_loop[], pl04_nml_44[],
	pl04_nml_44_loop[], pl04_nml_45[], pl04_nml_45_loop[], pl04_nml_46[], pl04_nml_46_loop[], pl04_nml_47[],
	pl04_nml_47_loop[], pl04_nml_48[], pl04_nml_48_loop[], pl04_nml_42[], pl04_nml_42_loop[], pl04_own_45[],
	pl04_own_45_loop[], pl04_own_66[], pl04_nml_66[], pl04_nml_66_loop[], pl04_nml_67[], pl04_nml_67_loop[],
	pl04_unused_01[], pl04_unused_02[], pl04_unused_03[], pl04_dm_00[], pl04_dm_01[], pl04_dm_01_loop[],
	pl04_dm_02[], pl04_dm_02_loop[], pl04_dm_03[], pl04_dm_03_loop[], pl04_dm_04[], pl04_dm_04_loop[],
	pl04_dm_05[], pl04_dm_05_loop[], pl04_dm_06[], pl04_dm_06_loop[], pl04_dm_07[], pl04_dm_07_loop[],
	pl04_dm_08[], pl04_dm_08_loop[], pl04_dm_09[], pl04_dm_09_loop[], pl04_dm_34[], pl04_dm_19[], pl04_dm_20[],
	pl04_dm_21[], pl04_dm_22[], pl04_dm_27[], pl04_dm_32[], pl04_dm_33[], pl04_dm_33_loop[], pl04_nml_52[],
	pl04_dm_44[], pl04_dm_45[], pl04_dm_45_loop[], pl04_dm_46[], pl04_dm_23[], pl04_dm_23_loop[], pl04_dm_36[],
	pl04_dm_37[], pl04_dm_39[], pl04_dm_41[], pl04_dm_42[], pl04_dm_24[], pl04_dm_24_loop[], pl04_dm_26[],
	pl04_dm_25[], pl04_dm_25_loop[], pl04_dm_47[], pl04_dm_47_loop[], pl04_dm_48[], pl04_dm_48_loop[],
	pl04_atck_00[], pl04_atck_20[], pl04_atck_02[], pl04_atck_04[], pl04_atck_25[], pl04_atck_06[],
	pl04_atck_08[], pl04_atck_28[], pl04_atck_09[], pl04_atck_10[], pl04_atck_29[], pl04_atck_11[],
	pl04_atck_34[], pl04_atck_35[], pl04_atck_12[], pl04_atck_30[], pl04_atck_13[], pl04_atck_16[],
	pl04_atck_32[], pl04_atck_17[], pl04_atck_14[], pl04_atck_31[], pl04_atck_21[], pl04_atck_15[],
	pl04_atck_15_loop[], pl04_atck_18[], pl04_atck_33[], pl04_atck_19[], pl04_own_52[], pl04_own_53[],
	pl04_own_54[], pl04_own_43[], pl04_own_55[], pl04_own_56[], pl04_own_64[], pl04_own_65[], pl04_own_44[],
	pl04_atck_37[], pl04_atck_36[], pl04_own_47[], pl04_own_48[], pl04_own_67[], pl04_own_49[], pl04_own_50[],
	pl04_own_51[], pl04_own_46[], pl04_own_00[], pl04_own_00_loop[], pl04_own_01[], pl04_own_02[],
	pl04_own_02_loop[], pl04_own_03[], pl04_own_04[], pl04_own_40[], pl04_own_41[], pl04_own_42[],
	pl04_own_05[], pl04_own_05_loop[], pl04_own_06[], pl04_own_07[], pl04_own_08[], pl04_own_09[],
	pl04_own_24[], pl04_own_25[], pl04_own_26[], pl04_own_27[], pl04_own_28[], pl04_own_31[], pl04_own_14[],
	pl04_own_15[], pl04_own_16[], pl04_own_10[], pl04_own_11[], pl04_own_12[], pl04_own_13[], pl04_own_17[],
	pl04_own_18[], pl04_own_18_loop[], pl04_own_19[], pl04_own_19_loop[], pl04_own_20[], pl04_own_21[],
	pl04_own_21_loop[], pl04_own_22[], pl04_own_22_loop[], pl04_own_23[], pl04_own_23_loop[], pl04_own_33[],
	pl04_own_33_loop[], pl04_own_68[], pl04_own_68_loop[], pl04_own_34[], pl04_own_34_loop[], pl04_own_35[],
	pl04_own_35_loop[], pl04_own_36[], pl04_own_37[], pl04_own_38[], pl04_own_39[], pl04_own_57[],
	pl04_own_57_loop[], pl04_nml_54[], pl04_nml_55[], pl04_nml_56[], pl04_nml_58[], pl04_own_62[],
	pl04_own_63[], pl04_shot_00[], pl04_shot_01[], pl04_ef_00[], pl04_ef_01[], pl04_ef_02[], pl04_ef_03[],
	pl04_ef_04[], pl04_ef_05[], pl04_ef_06[];
extern const Sint32 *const pl04_unk_04[], *const pl04_nml_tbl[], *const pl04_atck_tbl[], *const pl04_own_tbl[],
	*const pl04_dm_tbl[], *const pl04_shot_tbl[], *const pl04_ef_tbl[];
extern const Sint32 *const *const pl04_grp_tbl[];
extern const void *const pl04_char_head[];

const void *const pl04_char_head[] = {
	pl04_grp_tbl, pl04_unk_04, pl04_shot_tbl, pl04_ef_tbl,
};

const Sint32 *const pl04_unk_04[] = {
	pl04_own_00, pl04_own_02, pl04_own_04, pl04_own_05, pl04_own_06, pl04_own_10,
	pl04_own_11, pl04_own_12, pl04_own_14, pl04_own_15, pl04_own_16, pl04_own_17,
	pl04_own_18, pl04_own_19, pl04_own_20, pl04_own_21, pl04_own_22, pl04_own_24,
	pl04_own_25, pl04_own_28, pl04_own_22, pl04_own_31, pl04_own_15, pl04_own_33,
	pl04_own_34, pl04_own_35, pl04_own_36, pl04_own_37, pl04_own_38, pl04_own_39,
	pl04_own_40, pl04_own_41, pl04_own_42, pl04_own_57, pl04_nml_54, pl04_nml_56,
	pl04_nml_58, pl04_nml_58, pl04_own_62, pl04_own_63, 0,
};

const Sint32 *const *const pl04_grp_tbl[] = {
	pl04_nml_tbl, pl04_dm_tbl, pl04_own_tbl, pl04_atck_tbl, pl04_nml_tbl, pl04_dm_tbl,
	pl04_own_tbl, pl04_atck_tbl, pl04_nml_tbl, pl04_dm_tbl, pl04_own_tbl, pl04_atck_tbl,
};

const Sint32 *const pl04_nml_tbl[] = {
	pl04_nml_00, pl04_nml_01, pl04_nml_02, pl04_nml_03, pl04_nml_04, pl04_nml_05,
	pl04_nml_06, pl04_nml_07, pl04_nml_08, pl04_nml_09, pl04_nml_10, pl04_nml_11,
	pl04_nml_12, pl04_nml_13, pl04_nml_14, pl04_nml_15, pl04_nml_16, pl04_nml_17,
	pl04_nml_18, pl04_nml_19, pl04_nml_20, pl04_nml_21, pl04_nml_22, pl04_nml_23,
	pl04_nml_24, pl04_nml_25, pl04_nml_26, pl04_nml_27, pl04_nml_28, pl04_nml_29,
	pl04_nml_30, pl04_nml_31, pl04_nml_32, pl04_nml_33, pl04_nml_34, pl04_nml_35,
	pl04_nml_36, pl04_nml_37, pl04_nml_38, pl04_nml_39, pl04_nml_40, pl04_nml_02,
	pl04_nml_42, pl04_nml_42, pl04_nml_44, pl04_nml_45, pl04_nml_46, pl04_nml_47,
	pl04_nml_48, pl04_nml_45, pl04_nml_00, pl04_nml_51, pl04_nml_52, pl04_nml_52,
	pl04_nml_54, pl04_nml_55, pl04_nml_56, pl04_nml_56, pl04_nml_58, pl04_nml_58,
	pl04_nml_00, pl04_nml_00, pl04_nml_00, pl04_nml_00, pl04_nml_64, pl04_nml_32,
	pl04_nml_66, pl04_nml_67, 0,
};

const Sint32 *const pl04_atck_tbl[] = {
	pl04_atck_00, pl04_atck_00, pl04_atck_02, pl04_atck_02, pl04_atck_04, pl04_atck_04,
	pl04_atck_06, pl04_atck_06, pl04_atck_08, pl04_atck_09, pl04_atck_10, pl04_atck_11,
	pl04_atck_12, pl04_atck_13, pl04_atck_14, pl04_atck_15, pl04_atck_16, pl04_atck_17,
	pl04_atck_18, pl04_atck_19, pl04_atck_20, pl04_atck_21, pl04_atck_20, pl04_atck_04,
	pl04_atck_04, pl04_atck_25, pl04_atck_25, pl04_atck_08, pl04_atck_28, pl04_atck_29,
	pl04_atck_30, pl04_atck_31, pl04_atck_32, pl04_atck_33, pl04_atck_34, pl04_atck_35,
	pl04_atck_36, pl04_atck_37, 0,
};

const Sint32 *const pl04_own_tbl[] = {
	pl04_own_00, pl04_own_01, pl04_own_02, pl04_own_03, pl04_own_04, pl04_own_05,
	pl04_own_06, pl04_own_07, pl04_own_08, pl04_own_09, pl04_own_10, pl04_own_11,
	pl04_own_12, pl04_own_13, pl04_own_14, pl04_own_15, pl04_own_16, pl04_own_17,
	pl04_own_18, pl04_own_19, pl04_own_20, pl04_own_21, pl04_own_22, pl04_own_23,
	pl04_own_24, pl04_own_25, pl04_own_26, pl04_own_27, pl04_own_28, pl04_own_22,
	pl04_own_23, pl04_own_31, pl04_own_15, pl04_own_33, pl04_own_34, pl04_own_35,
	pl04_own_36, pl04_own_37, pl04_own_38, pl04_own_39, pl04_own_40, pl04_own_41,
	pl04_own_42, pl04_own_43, pl04_own_44, pl04_own_45, pl04_own_46, pl04_own_47,
	pl04_own_48, pl04_own_49, pl04_own_50, pl04_own_51, pl04_own_52, pl04_own_53,
	pl04_own_54, pl04_own_55, pl04_own_56, pl04_own_57, pl04_nml_54, pl04_nml_56,
	pl04_nml_58, pl04_nml_58, pl04_own_62, pl04_own_63, pl04_own_64, pl04_own_65,
	pl04_own_66, pl04_own_67, pl04_own_68, 0,
};

const Sint32 *const pl04_dm_tbl[] = {
	pl04_dm_00, pl04_dm_01, pl04_dm_02, pl04_dm_03, pl04_dm_04, pl04_dm_05,
	pl04_dm_06, pl04_dm_07, pl04_dm_08, pl04_dm_09, pl04_nml_21, pl04_nml_22,
	pl04_nml_23, pl04_nml_24, pl04_nml_25, pl04_nml_26, pl04_nml_27, pl04_nml_28,
	pl04_nml_29, pl04_dm_19, pl04_dm_20, pl04_dm_21, pl04_dm_22, pl04_dm_23,
	pl04_dm_24, pl04_dm_25, pl04_dm_26, pl04_dm_27, pl04_dm_19, pl04_dm_21,
	pl04_dm_30, pl04_dm_31, pl04_dm_32, pl04_dm_33, pl04_dm_34, pl04_nml_00,
	pl04_dm_36, pl04_dm_37, pl04_dm_37, pl04_dm_39, pl04_dm_39, pl04_dm_41,
	pl04_dm_42, pl04_nml_52, pl04_dm_44, pl04_dm_45, pl04_dm_46, pl04_dm_47,
	pl04_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl04_win0, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal; nml 60:
   pl_delta_set */
const Sint32 pl04_nml_00[] = {
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0, 129,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    11,     -1,   1,    0,   1,     0,   0,     0, 128,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    13,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0, 129,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    11,     -1,   1,    0,   1,     0,   0,     0, 128,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    13,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0, 129,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    15,     -1,   1,    0,   1,     0,   0,     0, 128,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    16,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    17,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    16,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl04_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0, 160,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl04_nml_02[] = {
	CG_FRAME(     5,          0,    0,    0,    21,     -1,   1,    0,   1,     0,   0,     0,  25,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    22,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    23,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    24,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    25,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    26,     -1,   1,    0,   1,     0,   0,     0,  23,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    27,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    28,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    29,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    30,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl04_nml_03[] = {
	CG_FRAME(     5,          0,    0,    0,    40,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    39,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    38,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    37,     -1,   1,    0,   1,     0,   0,     0, 119,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    36,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    35,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    34,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    33,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    32,     -1,   1,    0,   1,     0,   0,     0, 113,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7, FRAME_LOOP,    0,    0,    31,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl04_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    20,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    19,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl04_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    19,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl04_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_11[] = {
	CG_FRAME(     1,          0,    0,    1,    47,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    48,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_12[] = {
	CG_FRAME(     1,          0,    0,    2,    49,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    50,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    10,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl04_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    51,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    52,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    53,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    20,     -1,   2,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl04_nml_16[] = {
	CG_FRAME(     5,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_16_loop ),
};

/* nml 17: ty01_app02, pl_mv031, pl_mv033 */
const Sint32 pl04_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   2,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl04_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    43,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl04_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl04_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    43,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_19_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_19_loop ),
};

/* nml 20: ty01_app01, pl_mv030, pl_mv039 */
const Sint32 pl04_nml_20[] = {
	CG_FRAME(     8,          0,    0,    0,    41,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    43,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    42,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_20_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    44,     -1,   3,    0,   0,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl04_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     1,   0,     36,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl04_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,    62,     -1,   1,    0,   1,     0,   0,     1, 135,     36,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    62,     -1,   1,    0,   1,     0,   0,     1, 130,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl04_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    62,     -1,   1,    0,   1,     0,   0,     1,   0,     36,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     1,   0,     36,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     1,   0,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl04_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    66,     -1,   2,    0,   1,     0,   0,     2,   0,     36,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl04_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    67,     -1,   2,    0,   1,     0,   0,     2, 160,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl04_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    67,     -1,   2,    0,   1,     0,   0,     2,   0,     36,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    66,     -1,   2,    0,   1,     0,   0,     2,   0,     36,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    66,     -1,   2,    0,   1,     0,   0,     2,   0,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_26_loop ),
};

const Sint32 pl04_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   3,    0,   1,     0,   0,     3,   0,     36,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   174,     -1,   3,    0,   1,     0,   0,     3,   0,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl04_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   174,     -1,   3,    0,   1,     0,   0,     3,   0,     36,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,   3,    0,   1,     0,   0,     3,   0,     36,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   173,     -1,   3,    0,   1,     0,   0,     3,   0,     36,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_29_loop ),
};

const Sint32 pl04_dm_30[] = {
	CG_FRAME(     4,          0,    0,    1,   100,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   101,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   102,     -1,  12,    0,   1,     0,   0,     0, 168,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   103,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   104,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   105,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   106,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   107,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   108,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    1,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl04_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,   169,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   172,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_31 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl04_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   100,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   101,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   102,     -1,  12,    0,   1,     0,   0,     0, 168,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   103,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   104,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   105,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   106,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   107,     -1,  12,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   108,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   108,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

/* nml 31: pl_dm46 */
const Sint32 pl04_nml_31[] = {
	CG_FRAME(     6,          0,    0,    0,   103,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   102,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   100,     -1,   5,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_31 ),
};

const Sint32 pl04_unused_00[] = {	/* nothing reaches it */
	0x01000002,
	0xffff0047,
	0x00010001,
	0x70000000,
	0x00000000,
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl04_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    71,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    72,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl04_catch1 */
const Sint32 pl04_nml_34[] = {
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    74,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    11,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl04_nml_37[] = {
	CG_FRAME(     4,          0,    0,    0,    75,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    76, 0x1336,  14,    0,   1,     0,   0,     0,  28,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    77,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    78,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    79,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    80, 0x1337,  14,    0,   1,     0,   0,     0,  28,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    82,     -1,  14,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_37 ),
};

/* nml 38: pl_dash_ism1 */
const Sint32 pl04_nml_38[] = {
	CG_FRAME(     3,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    11,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl04_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,    83,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    84,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    85,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl04_catch1 */
const Sint32 pl04_nml_35[] = {
	CG_FRAME(     4,          0,    0,    0,    74,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    11,     -1,   1,    0,   1,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl04_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   115,     -1,   1,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   116,     -1,   1,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_39_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   118,     -1,   1,    0,   1,     0,   0,     0, 131,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0, 129,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl04_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   117,     -1,   1,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   116,     -1,   1,    0,   1,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_00 ),
};

/* nml 36: type00_app */
const Sint32 pl04_nml_36[] = {
	CG_FRAME(    12,          0,    0,    0,   120,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   121, 0xf000,   1,    0,   1,     0,   0,     0, 135,     60,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   122,     -1,   1,    0,   1,     0,   0,     0, 127,     60,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   123,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   124,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   125,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   126,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   127,     -1,   1,    0,  19,     0,   0,     0, 106,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   128,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   129, 0x1055,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,   1,    0,   1,     0,   0,     0,  23,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   131,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   132,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_36_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_36_loop ),
};

/* nml 64: pl04_app_int, ty01_app00 */
const Sint32 pl04_nml_64[] = {
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    89,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89, 0xf001,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
};

const Sint32 pl04_nml_64_loop[] = {
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,  22,     0,   0,     0, 145,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,  22,     0,   0,     0, 159,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    12,      0,    0,     0 ),
	CG_NEXT( pl04_nml_64_loop ),
};

const Sint32 pl04_nml_44[] = {
	CG_FRAME(     7,          0,    0,    0,   134,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   135,     -1,   1,    0,   1,     0,   0,     0,  10,     60,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   136,     -1,   1,    0,   1,     0,   0,     0, 154,     60,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   137,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   138,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139, 0x3012,   1,    0,  13,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   140,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_44_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   141,     -1,   1,    0,   1,     0,   0,     0, 160,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_44_loop ),
};

const Sint32 pl04_nml_45[] = {
	CG_FRAME(     7,          0,    0,    0,   134,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   135, 0x3014,   1,    0,   1,     0,   0,     0,  10,     60,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   136,     -1,   1,    0,   1,     0,   0,     0, 154,     60,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   137,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   138,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139,     -1,   1,    0,  14,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   140,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_45_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   141,     -1,   1,    0,   1,     0,   0,     0, 160,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_45_loop ),
};

const Sint32 pl04_nml_46[] = {
	CG_FRAME(     5,          0,    0,    0,   134,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   135, 0x3013,   1,    0,   1,     0,   0,     0,  10,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   1,    0,   1,     0,   0,     0, 154,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   143,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   136,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   144,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,  15,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   145,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   146,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   145,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   147,     -1,   1,    0,   1,     0,   0,     0, 109,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_46_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   148,     -1,   1,    0,   1,     0,   0,     0, 160,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_46_loop ),
};

const Sint32 pl04_nml_47[] = {
	CG_FRAME(     5,          0,    0,    0,   134,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   135,     -1,   1,    0,   1,     0,   0,     0,  10,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   142,     -1,   1,    0,   1,     0,   0,     0, 154,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   143,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   136,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   137,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   144,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   145,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   146,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   145,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   146,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   145,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   147,     -1,   1,    0,  16,     0,   0,     0, 109,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   148,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_47_loop ),
};

const Sint32 pl04_nml_48[] = {
	CG_FRAME(     6,          0,    1,    0,   149,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   1,     0,   0,     0, 155,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   151,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   152,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   153,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   1,     0,   0,     0, 155,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   157,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   159,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   160,     -1,   1,    0,   1,     0,   0,     0, 126,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   161,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   162,     -1,   1,    0,   1,     0,   0,     0, 159,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   163,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   162,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   163,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   162,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   163,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   162,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   163,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   1,    0,   1,     0,   0,     0, 146,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   166,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   167,     -1,   1,    0,   1,     0,   0,     0, 111,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   168,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_48_loop[] = {
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   168,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_48_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl04_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   416,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0, 128,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0, 134,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0, 160,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_42_loop ),
};

/* own 45: pl04_sp00 */
const Sint32 pl04_own_45[] = {
	CG_FRAME(     6,          0,    0,    0,   115,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   116,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   117,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_45_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   118,     -1,   1,    0,   1,     0,   0,     0, 146,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   119,     -1,   1,    0,   1,     0,   0,     0, 159,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_45_loop ),
};

/* own 66: pl04_sp01 */
const Sint32 pl04_own_66[] = {
	CG_FRAME(     4,          0,    0,    0,   195,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_66[] = {
	CG_FRAME(     4,          0,    0,    0,   134,     -1,   1,    0,  25,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,    58,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,    59,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,    59,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_66_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    1,    0,    60,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_66_loop ),
};

const Sint32 pl04_nml_67[] = {
	CG_FRAME(     4,          0,    0,    0,   259,     -1,   3,    0,  25,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

const Sint32 pl04_nml_67_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    1,    0,   259,     -1,   3,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_NEXT( pl04_nml_67_loop ),
};

const Sint32 pl04_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(    12,          0,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   416,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_unused_01 ),
};

const Sint32 pl04_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,    61,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   416,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	0x00001be0,
};

const Sint32 pl04_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_NEXT( pl04_unused_03 ),
};

const Sint32 pl04_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   388,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   389,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   390,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   393,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   394,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   395,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   417,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   418,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   419,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   420,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   404,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   405,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   406,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   407,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   408,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   409,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   410,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   411,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   412,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   412,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   412,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   402,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   403,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   400,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   401,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   401,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_00 ),
};

const Sint32 pl04_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_01_loop ),
};

const Sint32 pl04_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl04_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   390,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   389,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   388,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl04_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   387,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_03_loop ),
};

const Sint32 pl04_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_04_loop ),
};

const Sint32 pl04_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl04_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   394,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   393,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   392,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl04_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   391,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl04_dm_06_loop ),
};

const Sint32 pl04_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   396,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_07_loop ),
};

const Sint32 pl04_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   397,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   398,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   397,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_08_loop ),
};

const Sint32 pl04_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   398,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   399,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   398,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   397,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      9,    0,     0 ),
};

const Sint32 pl04_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   396,     -1,   2,    0,   1,     0,   0,     0,   0,     12,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_09_loop ),
};

const Sint32 pl04_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   393,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      6,    0,     0 ),
};

const Sint32 pl04_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   405,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     14,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   406,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     15,    0,     0 ),
};

/* dm 20: pl_dm41 */
const Sint32 pl04_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   409,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      8,    0,     0 ),
	CG_NEXT( pl04_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl04_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   410,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl04_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   411,     -1,   8,    0,   1,     0,   0,    -1,   0,     12,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl04_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   412,     -1,   8,    0,   1,     0,   0,    -1, 160,     12,     0,     12,    0,     0 ),
	CG_NEXT( pl04_dm_27 ),
};

const Sint32 pl04_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   395,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   393,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   418,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   419,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   420,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   406,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl04_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   407,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl04_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl04_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    62,     -1,   1,    0,  22,     0,   0,     0,  29,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    65,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   109,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   110,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   111,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl04_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    67,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   112,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    70,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   112,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   113,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   114,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   175,     -1,   3,    0,  20,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   176,     -1,   3,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   177,     -1,   3,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_45_loop ),
};

const Sint32 pl04_dm_46[] = {
	CG_FRAME(     8,          0,    0,    0,   400,     -1,   8,    0,   1,     0,   0,    -1,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   401,     -1,   8,    0,   1,     0,   0,    -1,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   411,     -1,   8,    0,   1,     0,   0,    -1,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_27 ),
};

const Sint32 pl04_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   402,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   407,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_23_loop ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl04_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   404,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     13,    0,     0 ),
};

const Sint32 pl04_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   405,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     14,    0,     0 ),
};

const Sint32 pl04_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   406,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     15,    0,     0 ),
};

const Sint32 pl04_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   407,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     16,    0,     0 ),
};

const Sint32 pl04_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   408,     -1,   4,    0,   1,     0,   0,     0,   0,     12,     0,     17,    0,     0 ),
	CG_NEXT( pl04_dm_42 ),
};

const Sint32 pl04_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   405,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    41,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    41,     -1,   7,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl04_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   413,     -1,   1,    0,   1,     0,   0,     0, 150,     12,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0, 154,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   416,     -1,   1,    0,   1,     0,   0,     0, 150,     12,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   415,     -1,   1,    0,   1,     0,   0,     0, 154,     12,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   414,     -1,   1,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl04_dm_25[] = {
	CG_FRAME(     6,          0,    0,    0,    54,     -1,   6,    0,   1,     0,   0,     0, 160,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    55,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    56,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    57,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    19,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl04_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   421,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   422,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   423,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   425, 0x1341,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   428,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   429,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   430,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   434,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   435,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   436,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   437,     -1,   6,    0,   1,     0,   0,     0, 160,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    19,     -1,   6,    0,   1,     0,   0,     0,   0,     12,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl04_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   387,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   421,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   422,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   423,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   425, 0x1341,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   426,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   427,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   428,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   429,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   430,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   431, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   432,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   433,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl04_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   434,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl04_dm_48_loop ),
};

const Sint32 pl04_atck_00[] = {
	CG_FRAME(     3,          0,    0,    0,   183, 0x1120,   1,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   184,     -1,  97,   38,   2,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   188,     -1,  44,    1,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   185,     -1,  44,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   186,     -1,  44,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   187,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_20[] = {
	CG_FRAME(     1,          0,    0,    0,   241,     -1,   1,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   242,     -1,   1,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243, 0x1221,  98,    0,   3,     0,   0,     0, 123,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   244,     -1,  45,    2,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246,     -1,  45,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   245,     -1,  45,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   246,     -1,  45,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_02[] = {
	CG_FRAME(     4,          0,    0,    0,   189,     -1,   1,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    6,    0,   190,     -1,  99,    0,   0,     0,   0,     0, 123,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   191,     -1,  99,    0,  24,     0,   0,     0,   7,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   192, 0x1221,  46,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,  46,    3,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   194,     -1,  99,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   195,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_04[] = {
	CG_FRAME(     1,          0,    0,    0,   196,     -1,  47,    0,   0,     0,   0,     0,   8,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   197, 0x1123,  48,    0,   2,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,  48,    4,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  47,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  47,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_25[] = {
	CG_FRAME(     5,          0,    0,    0,   196,     -1,  47,    0,   0,     0,   0,     0,   9,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1, 100,    0,   3,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   249,     -1,  50,    5,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    2,    0,   249,     -1,  50,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   248,     -1, 100,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  47,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   200,     -1,  51,    0,   0,     0,   0,     0,   9,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,  52,    0,  21,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   202, 0x1224,  52,    0,   4,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   203,     -1,  52,    6,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   204,     -1,  96,   28,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x1333,  53,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  54,    0,   1,     0,   0,     0, 168,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    56,     -1,  55,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    57,     -1,  55,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   207, 0x1120, 101,    0,   2,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   208,     -1,  56,    7,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   209,     -1,  56,    7,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   208,     -1,  56,    7,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,   -1,   207,     -1, 101,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,   -1,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_28[] = {
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  70,    0,   0,     0,   0,     0, 126,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   251,     -1,  70,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1, 102,    0,   3,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   253,     -1,  80,    8,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   253,     -1,  80,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   254,     -1,  71,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   215,     -1,  70,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_09[] = {
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  57,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   211,     -1,  57,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   212,     -1, 103,    0,   4,     0,   0,     0,   7,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   213, 0x1221,  69,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   214,     -1,  69,    9,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   215,     -1, 103,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_10[] = {
	CG_FRAME(     2,          0,    0,    0,   218,     -1,   2,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   216, 0x1123,  20,    0,   2,     0,   0,     0,   8,    132,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   217,     -1,  59,   10,   0,     0,   0,     0, 209,    132,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   216,     -1,  20,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   218,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_29[] = {
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  60,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   374,     -1,  63,    0,   0,     0,   0,     0,  25,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   375,     -1,  63,    0,   3,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   377,     -1,  62,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   376,     -1,  62,   11,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   378,     -1,  62,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   374,     -1,  61,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   373,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   218,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_11[] = {
	CG_FRAME(     2,          0,    0,    0,   373,     -1,  74,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   374,     -1,  76,    0,   0,     0,   0,     0,  23,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   379,     -1,  76,    0,   4,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   382, 0x1224,  75,    0,   0,     0,   0,     0, 210,    132,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   381,     -1,  75,   12,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   373,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   218,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_34[] = {
	CG_FRAME(     3,          0,    0,    0,   218,     -1,   2,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   216, 0x1123,  20,    0,   3,     0,   0,     0,  14,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,  59,   55,   0,     0,   0,     0, 209,    132,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   216,     -1,  20,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   218,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_35[] = {
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   2,    0,   0,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   216, 0x1123,  20,    0,   4,     0,   0,     0,  14,    132,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   217,     -1,  59,   56,   0,     0,   0,     0, 209,    132,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   216,     -1,  20,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   218,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    132,     0,      0,    0,     0 ),
};

/* atck 12: pl04_jatck_set */
const Sint32 pl04_atck_12[] = {
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220, 0x1120,  21,    0,   2,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   222,     -1,  22,   13,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,  22,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,  22,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_30[] = {
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,  34,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,  23,   14,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   258,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 13: pl04_jatck_set */
const Sint32 pl04_atck_13[] = {
	CG_FRAME(     2,          0,    0,    0,   223,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   224,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   225, 0x1221,  35,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   226,     -1,  32,   15,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   227,     -1,  32,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,    19,      0,    0,     0 ),
};

/* atck 16: pl04_jatck_set */
const Sint32 pl04_atck_16[] = {
	CG_FRAME(     3,          0,    0,    0,   219,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220, 0x1120,  36,    0,   2,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   222,     -1,  25,   16,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   221,     -1,  25,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   220,     -1,  25,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_32[] = {
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   256,     -1,  37,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   257,     -1,  26,   17,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   258,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   259,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   219,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 17: pl04_jatck_set */
const Sint32 pl04_atck_17[] = {
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   238,     -1,  64,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   239, 0x1221,  65,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   240,     -1,  65,   18,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   237,     -1,  64,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   237,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 14: pl04_jatck_set */
const Sint32 pl04_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229, 0x1123,  38,    0,   2,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   230,     -1,  24,   19,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  24,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   228,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   228,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_31[] = {
	CG_FRAME(     6,          0,    0,    0,   260,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  39,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   262,     -1,  28,   20,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,  28,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   261,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 21: pl04_jatck_set */
const Sint32 pl04_atck_21[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1123, 113,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   232,     -1, 113,  115,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_NEXT( pl04_atck_15_loop ),
};

/* atck 15: pl04_jatck_set */
const Sint32 pl04_atck_15[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1224,  72,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  72,   21,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_15_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   233,     -1,  73,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 18: pl04_jatck_set */
const Sint32 pl04_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   228,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   229, 0x1123,  40,    0,   2,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   230,     -1,  27,   22,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   230,     -1,  27,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   229,     -1,  40,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   228,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   228,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_33[] = {
	CG_FRAME(     6,          0,    0,    0,   260,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   261,     -1,  41,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,  29,   23,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,  29,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   261,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   261,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* atck 19: pl04_jatck_set */
const Sint32 pl04_atck_19[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   231,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   232, 0x1224,  72,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   232,     -1,  72,   24,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   233,     -1,  73,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   234,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   235,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   236,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* own 52: pl04_jatck_set */
const Sint32 pl04_own_52[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   237,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   266, 0x1221,  66,    0,   3,    40,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   266,     -1,  66,   25,   0,    40,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    42,     -1,  21,    0,   1,    16,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,    16,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* own 53: pl04_jatck_set */
const Sint32 pl04_own_53[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264, 0x1123,  42,    0,   2,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   265,     -1,  30,   26,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_54[] = {
	CG_FRAME(     2,          0,    0,    0,    42,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   263,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   264, 0x1123,  43,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   265,     -1,  31,   27,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_43[] = {
	CG_FRAME(     8,          0,    0,    0,    45,     -1,   2,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_55[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  21,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,  84,   29,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   4,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

/* own 56: pl04_jatck_set */
const Sint32 pl04_own_56[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  21,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385, 0x1221,  85,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,  85,   30,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_64[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  21,    0,   3,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   385,     -1,  84,   29,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,   4,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_65[] = {
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   384,     -1,  21,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   385,     -1,  85,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   385,     -1,  85,   30,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_44[] = {
	CG_FRAME(     2,          0,    0,    0,    45,     -1,   2,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,     84,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_37[] = {
	CG_FRAME(     4,          0,    0,    1,    45,     -1,   2,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    18,     -1,   1,    0,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   7,    156,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   384,     -1,  21,    0,   4,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,  85,   61,   0,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    156,     0,      0,    0,     0 ),
};

const Sint32 pl04_atck_36[] = {
	CG_FRAME(     4,          0,    0,    1,    45,     -1,   2,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    18,     -1,   1,    0,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   383,     -1,  21,    0,   0,     0,   0,     0,   7,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   384,     -1,  21,    0,   4,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,  85,   60,   0,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   386,     -1,  21,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

/* own 47: pl04_sp30 */
const Sint32 pl04_own_47[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  19,    0,  21,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3018, 104,   37,   0,     0,   0,     0, 112,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,  92,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1021,  91,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   328,     -1,  93,   39,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  93,   40,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330, 0x1021,  93,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  94,   41,  17,     0,   0,     0,  98,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  94,   42,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327, 0x1021,  94,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  94,   43,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   329,     -1,  94,   44,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   330, 0x1021,  94,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   331,     -1,  95,   45,  17,     0,   0,     0,  98,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   332,     -1,  95,   46,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   327, 0x1021,  95,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   328,     -1,  95,   47,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328,     -1,  95,   47,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   333,     -1,   1,    0,   1,     0,   0,     0, 123,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_48[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  16,    0,  24,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3019, 105,   48,   0,     0,   0,     0, 112,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1,  86,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1021,  87,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   328,     -1,  88,   50,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   329,     -1,  88,   51,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   330, 0x1021,  88,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   331,     -1,  89,   52,  17,     0,   0,     0,  98,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   332,     -1,  89,   53,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   327, 0x1021,  89,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   328,     -1,  90,   54,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328,     -1,  90,   54,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   1,    0,   1,     0,   0,     0, 123,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_67[] = {
	CG_FRAME(     4,          0,    0,    0,   324,     -1,  16,    0,  24,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   325, 0x3019, 108,   48,   0,     0,   0,     0, 112,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   326,     -1, 109,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1021, 109,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   328,     -1, 110,   50,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   329,     -1, 110,   51,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   330, 0x1021, 110,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   331,     -1, 111,   52,  17,     0,   0,     0,  98,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   332,     -1, 111,   53,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   327, 0x1021, 111,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   328,     -1, 112,   54,  17,     0,   0,     0,   1,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   328,     -1, 112,   54,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,   1,    0,   1,     0,   0,     0, 123,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   334,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_49[] = {
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  77,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336, 0x301a,  77,    0,  10,     0,   0,     0,   0,    180,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   337, 0x1050,  77,    0,   6,     0,   0,     0,   0,    180,     0,      0,    2,     0 ),
	CG_FRAME(     8,          0,    1,    3,   338,     -1,  78,   33,   0,     0,   0,     0, 122,    180,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,  78,    0,   1,     0,   0,     0,   0,    180,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    4,   339,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    4,     0 ),
	CG_FRAME(     4,          0,    0,    0,   340,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    5,     0 ),
	CG_FRAME(     4,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_50[] = {
	CG_FRAME(     7,          0,    0,    0,   335,     -1,  77,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336, 0x301a,  77,    0,  10,     0,   0,     0,   0,    180,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   337, 0x1050,  77,    0,   6,     0,   0,     0,   0,    180,     0,      0,    2,     0 ),
	CG_FRAME(    10,          0,    0,    3,   338,     -1,  78,   34,   0,     0,   0,     0, 122,    180,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,  78,    0,   1,     0,   0,     0,   0,    180,     0,      0,    3,     0 ),
	CG_FRAME(     5,          0,    0,    4,   339,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   340,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_51[] = {
	CG_FRAME(     8,          0,    0,    0,   335,     -1,  77,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   336, 0x301a,  77,    0,  10,     0,   0,     0,   0,    180,     0,      0,    1,     0 ),
	CG_FRAME(     4,          0,    0,    2,   337, 0x1050,  77,    0,   6,     0,   0,     0,   0,    180,     0,      0,    2,     0 ),
	CG_FRAME(    12,          0,    1,    3,   338,     -1,  78,   35,   0,     0,   0,     0, 122,    180,     0,      0,    3,     0 ),
	CG_FRAME(     4,          0,    0,    0,   338,     -1,  78,    0,   1,     0,   0,     0,   0,    180,     0,      0,    3,     0 ),
	CG_FRAME(     6,          0,    0,    4,   339,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    0,   340,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    5,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    6,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    1,   348,     -1,   1,    0,   0,     0,   0,     0, 123,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    10,     -1,   1,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   196,     -1,  47,    0,  21,     0,   0,     0,  10,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   248,     -1,  47,    0,   6,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    2,    0,   249,     -1,  49,   36,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    2,    0,   249,     -1,  49,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    2,    0,   248,     -1,  47,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   196,     -1,  47,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   199,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

/* own 0: pl04_nage_int */
const Sint32 pl04_own_00[] = {
	CG_FRAME(     7,          0,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     2,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     3,      0,    0,     0 ),
};

const Sint32 pl04_own_00_loop[] = {
	CG_FRAME(    10,          0,    0,    0,    95,     -1,   1,    0,   1,     0,   0,     0,   6,      2,     3,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    94,     -1,   1,    0,   1,     0,   0,     0, 159,      2,     3,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    93,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     4,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    1,    93,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     4,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    94,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     3,      0,    0,     0 ),
	CG_NEXT( pl04_own_00_loop ),
};

/* own 1: nage_kami00 */
const Sint32 pl04_own_01[] = {
	CG_FRAME(     9,          0,    0,    0,    93,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     4,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     1,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_02[] = {
	CG_FRAME(    16,          0,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     5,      0,    0,     0 ),
};

const Sint32 pl04_own_02_loop[] = {
	CG_FRAME(    12,          0,    0,    1,   372,     -1,   1,    0,   1,     0,   0,     0, 159,      2,     6,      0,    0,     0 ),
	CG_FRAME(    16, FRAME_LOOP,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0, 144,      2,     5,      0,    0,     0 ),
	CG_NEXT( pl04_own_02_loop ),
};

const Sint32 pl04_own_03[] = {
	CG_FRAME(     8,          0,    0,    1,   215,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     1,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 4: pl04_nage_int */
const Sint32 pl04_own_04[] = {
	CG_FRAME(    16,          0,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0, 125,      2,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360, 0x301c,   1,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,   1,    0,   1,     0,   0,     0,   3,      2,    25,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,   1,    0,  12,     0,   0,     0,   0,      2,    26,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    2,   363,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   363,     -1,   1,    0,   1,     0,   0,     0, 168,      2,    27,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   364,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   365,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   366,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   367,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   368,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    46,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    47,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    48,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    49,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    50,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    2,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_40[] = {
	CG_FRAME(    10,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_41[] = {
	CG_FRAME(    10,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_42[] = {
	CG_FRAME(    10,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 5: pl04_sp10 */
const Sint32 pl04_own_05[] = {
	CG_FRAME(    20,          0,    0,    0,    88,     -1,   1,    0,  11,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   1,    0,   1,     0,   0,     0, 114,    180,    11,      0,    0,     0 ),
};

const Sint32 pl04_own_05_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   270,     -1,   1,    0,  18,     0,   0,     0,   0,    180,    12,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   271, 0x1021,   1,    0,   1,     0,   0,     0,   0,    180,    13,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   272,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    14,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   273,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    15,      0,    0,     0 ),
	CG_NEXT( pl04_own_05_loop ),
};

/* own 6: pl04_sp13, nage_pdrive01 */
const Sint32 pl04_own_06[] = {
	CG_FRAME(     5,          0,    0,   15,   274,     -1,   1,    0,  12,     0,   0,     0,   0,    180,    16,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   275,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    17,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    18,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   276,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    18,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    42,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    44,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

/* own 7: pl04_sp15, nage_pdrive03 */
const Sint32 pl04_own_07[] = {
	CG_FRAME(     8,          0,    0,    0,    45,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   347,     -1,   1,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   348,     -1,   1,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   350,     -1,   1,    0,   0,     0,   0,     0,   9,    180,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   351,     -1,   1,    0,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   352,     -1,   1,    0,   7,     0,   0,     0, 208,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   353,     -1,   1,    0,  21,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354,     -1,   1,   73,   0,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   355,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   356,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_09[] = {
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  67,    0,  23,     0,   0,     0, 126,    180,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

/* own 24: pl04_sp80 */
const Sint32 pl04_own_24[] = {
	CG_FRAME(     2,          0,    0,    0,    10,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    19,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,   251,     -1,  16,    0,   1,     0,   0,     0, 126,    204,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    18,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    1,   346,     -1,   3,    0,   1,     0,   0,     0,  13,    204,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_25[] = {
	CG_FRAME(    16,          0,    0,    0,   341,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    57,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   342,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    58,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   343,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    59,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   344,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    60,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   345,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    61,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   345,     -1,  18,    0,   1,     0,   0,     0,   0,    204,    61,      0,    0,     0 ),
};

/* own 26: pl04_sp82, pl04_sp86 */
const Sint32 pl04_own_26[] = {
	CG_FRAME(     7,          0,    0,    0,    42,     -1,  21,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    44,     -1,  21,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

/* own 27: pl04_sp83 */
const Sint32 pl04_own_27[] = {
	CG_FRAME(     7,          0,    0,    0,    45,     -1,   2,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_28[] = {
	CG_FRAME(    16,          0,    0,    0,   341,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    57,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   342,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    58,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   287,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    45,      0,    0,     0 ),
};

const Sint32 pl04_own_31[] = {
	CG_FRAME(    20,          0,    0,    1,   317,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    62,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   318,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    39,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   319,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    40,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   320,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    41,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   321,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    42,      0,    0,     0 ),
};

/* own 14: pl04_sp62 */
const Sint32 pl04_own_14[] = {
	CG_FRAME(    12,          0,    0,    0,    88,     -1,  16,    0,   1,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    89,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    34,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   267,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    35,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   268,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    36,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   269,     -1,  16,    0,   1,     0,   0,     0, 119,    180,    37,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   317,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    38,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   318,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    39,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   319,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    40,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   320,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    41,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   321,     -1,  16,    0,   1,     0,   0,     0,   0,    180,    42,      0,    0,     0 ),
};

/* own 15: pl04_sp65; own 32: pl04_sp8d */
const Sint32 pl04_own_15[] = {
	CG_FRAME(    16,          0,    0,    0,   322,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    43,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   323,     -1,  16,    0,   1,     0,   0,     0,   0,    204,    44,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    4,    42,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    44,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

/* own 16: pl04_sp67 */
const Sint32 pl04_own_16[] = {
	CG_FRAME(     8,          0,    0,    0,    45,     -1,  16,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,  16,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

/* own 10: pl04_sp71 */
const Sint32 pl04_own_10[] = {
	CG_FRAME(    16,          0,    0,    0,    88,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,  16,    0,   1,     0,   0,     0, 126,      2,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   360,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   361,     -1,  16,    0,   1,     0,   0,     0,   6,      2,    25,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   362,     -1,  16,    0,   9,     0,   0,     0,   0,      2,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   363,     -1,  16,    0,   1,     0,   0,     0,   0,      2,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   294,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   295,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   358,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    23,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   359,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,  16,    0,   1,     0,   0,     0,   6,     60,    24,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    3,   297,     -1,  16,    0,   1,     0,   0,     0,   0,     60,    28,      0,    0,     0 ),
};

/* own 11: pl04_sp74 */
const Sint32 pl04_own_11[] = {
	CG_FRAME(     4,          0,    0,    0,   298,     -1,   0,    0,   1,     0,   0,     0,   0,     60,    29,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   299,     -1,   0,    0,   1,     0,   0,     0,   0,     60,    30,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   300,     -1,   0,    0,   1,     0,   0,     0,   0,     60,    31,      0,    0,     0 ),
};

/* own 12: pl04_sp75 */
const Sint32 pl04_own_12[] = {
	CG_FRAME(     8,          0,    0,    0,   301,     -1,   0,    0,   1,     0,   0,     0,   0,     60,    32,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   301,     -1,   0,    0,   1,     0,   0,     0,   0,     60,    33,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   302,     -1,   0,    0,   0,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   303,     -1,   0,    0,   0,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   304,     -1,   0,    0,   0,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   306,     -1,   0,    0,   0,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
};

/* own 13: pl04_sp77 */
const Sint32 pl04_own_13[] = {
	CG_FRAME(     4,          0,    0,    0,   305,     -1,  16,    0,   1,     0,   0,     0,   0,     60,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   305,     -1,  16,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

/* own 17: pl04_sp50 */
const Sint32 pl04_own_17[] = {
	CG_FRAME(     3,          0,    0,    0,    86,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    1,    0,    86,     -1,  16,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,    204,     0,      0,    0,     0 ),
};

/* own 18: pl04_sp52 */
const Sint32 pl04_own_18[] = {
	CG_FRAME(    16,          0,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0, 126,      2,    20,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    21,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   357,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    22,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   358,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    2,    0,   359,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    3,   361,     -1,   1,    0,   1,     0,   0,     0,   3,      2,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   363,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   294,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   358,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    23,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    24,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   3,     60,    24,      0,    0,     0 ),
};

const Sint32 pl04_own_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    24,      0,    0,     0 ),
	CG_NEXT( pl04_own_18_loop ),
};

/* own 19: pl04_sp53 */
const Sint32 pl04_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   361,     -1,   1,    0,   1,     0,   0,     0,   3,      2,    25,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   362,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    26,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   363,     -1,   1,    0,   1,     0,   0,     0,   0,      2,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   294,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   295,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    27,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   296,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   296,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    19,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    2,   358,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    55,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    55,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   3,     60,    56,      0,    0,     0 ),
};

const Sint32 pl04_own_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    56,      0,    0,     0 ),
	CG_NEXT( pl04_own_19_loop ),
};

/* own 20: pl04_sp53, pl04_sp54, pl04_sp56 */
const Sint32 pl04_own_20[] = {
	CG_FRAME(     3,          0,    0,    1,   287,     -1,   1,    0,  18,     0,   0,     0,   0,    180,    45,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   288, 0x1021,   1,    0,   1,     0,   0,     0,   0,    180,    46,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   289,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    47,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   290,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    48,      0,    0,     0 ),
	CG_NEXT( pl04_own_20 ),
};

/* own 21: pl04_sp55 */
const Sint32 pl04_own_21[] = {
	CG_FRAME(     5,          0,    0,   15,   277,     -1,   1,    0,   9,     0,   0,     0,   0,    180,    49,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   278,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    50,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   279,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    51,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   282,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    52,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   283,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    53,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   358,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    54,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   359,     -1,   1,    0,   1,     0,   0,     0,   0,     60,    55,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   3,     60,    56,      0,    0,     0 ),
};

const Sint32 pl04_own_21_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   360,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    56,      0,    0,     0 ),
	CG_NEXT( pl04_own_21_loop ),
};

/* own 22: pl04_sp55, pl04_sp57; own 29: pl04_sp88 */
const Sint32 pl04_own_22[] = {
	CG_FRAME(    12,          0,    0,   15,   277,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    49,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   278,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    50,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   279,     -1,   0,    0,   1,     0,   0,     0,   0,    180,    51,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   291,     -1,   0,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_22_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   292,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_22_loop ),
};

/* own 23: pl04_sp59; own 30: pl04_sp8a */
const Sint32 pl04_own_23[] = {
	CG_FRAME(     8,          0,    0,    0,   293,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_23_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   293,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_23_loop ),
};

/* own 33: pl04_sp60, pl04_sp70 */
const Sint32 pl04_own_33[] = {
	CG_FRAME(    12,          0,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_33_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   308,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_33_loop ),
};

/* own 68: pl04_sp57 */
const Sint32 pl04_own_68[] = {
	CG_FRAME(    12,          0,    0,   15,   277,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    49,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   278,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    50,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   279,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    51,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   279,     -1,   0,    0,   1,     0,   0,     0,   0,    180,    51,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   291,     -1,   0,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_68_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   292,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_68_loop ),
};

const Sint32 pl04_own_34[] = {
	CG_FRAME(    12,          0,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_34_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   308,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_34_loop ),
};

/* own 35: pl04_sp60, pl04_sp70 */
const Sint32 pl04_own_35[] = {
	CG_FRAME(    12,          0,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_35_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   308,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   309,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   310,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   311,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   312,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   313,     -1, 107,    0,   1,     0,   0,     0,  26,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   314,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   315,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   316,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   307,     -1, 107,    0,   1,     0,   0,     0,   0,    180,     0,      0,    0,     0 ),
	CG_NEXT( pl04_own_35_loop ),
};

/* own 36: pl04_sp62 */
const Sint32 pl04_own_36[] = {
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl04_own_37[] = {
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 38: pl04_sp62 */
const Sint32 pl04_own_38[] = {
	CG_FRAME(     8,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    1,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 39: pl04_sp52 */
const Sint32 pl04_own_39[] = {
	CG_FRAME(    10,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    89, 0x300e,  67,    0,  23,     0,   0,     0, 126,      2,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    90,     -1,  68,    0,   1,     0,   0,     0, 146,      2,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    10,     -1,   1,    0,   1,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

/* own 57: pl04_nage_int */
const Sint32 pl04_own_57[] = {
	CG_FRAME(    12,          0,    0,    0,    88,     -1,   1,    0,  22,     0,   0,     0,   0,    180,     7,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     8,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   1,     0,   0,     0,   0,    180,     9,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    10,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   1,    0,   1,     0,   0,     0, 122,    180,    11,      0,    0,     0 ),
};

const Sint32 pl04_own_57_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   270,     -1,   1,    0,   1,     0,   0,     0,   0,    180,    12,      0,    0,     0 ),
	CG_NEXT( pl04_own_57_loop ),
};

/* nml 54: pl_move20 */
const Sint32 pl04_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0, 126,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl04_nml_55[] = {
	CG_FRAME(     1,          0,    0,    0,    86,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    87,     -1,   1,    0,   1,     0,   0,     0, 126,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    88,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    89,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl04_nml_56[] = {
	CG_FRAME(     4,          0,    0,    0,    90,     -1,  68,    0,  23,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    91,     -1,  68,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    92,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

/* nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl04_nml_58[] = {
	CG_FRAME(     4,          0,    0,    0,    96,     -1,  21,    0,   1,     0,   0,     0,   0,    108,    11,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    97,     -1,  21,    0,   1,     0,   0,     0,   0,    108,    12,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    98,     -1,  29,    0,  23,     0,   0,     0,   0,    108,    11,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    99,     -1,  29,    0,   1,     0,   0,     0,   0,    108,    12,      0,    0,     0 ),
};

const Sint32 pl04_own_62[] = {
	CG_FRAME(     2,          0,    0,    0,   215,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     1,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   371,     -1,   1,    0,   1,     0,   0,     0,   0,    108,     5,      0,    0,     0 ),
};

const Sint32 pl04_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   371,     -1,   2,    0,   1,     0,   0,     0,   0,    108,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   215,     -1,   2,    0,  23,     0,   0,     0,   0,    108,     1,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    20,     -1,   2,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    66,     -1,   2,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    66,     -1,   2,    0,   1,     0,   0,     0,   0,    108,     0,      0,    0,     0 ),
};

const Sint32 *const pl04_shot_tbl[] = {
	pl04_shot_00, pl04_shot_01, 0,
};

const Sint32 pl04_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl04_shot_01[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 *const pl04_ef_tbl[] = {
	pl04_ef_00, pl04_ef_01, pl04_ef_02, pl04_ef_03, pl04_ef_04, pl04_ef_05,
	pl04_ef_06, 0,
};

const Sint32 pl04_ef_00[] = {
	CG_EF_FRAME(     1,  FRAME_END,    0,    0, 23888, 0x0000 ),
};

const Sint32 pl04_ef_01[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     0,     -1 ),
};

const Sint32 pl04_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     1,     -1 ),
};

const Sint32 pl04_ef_03[] = {
	CG_FRAME(     2,          0,    0,    0,     2,     -1,   2,    0,   0,     0,   3,     0, 255,    255,     2,      0,    0,     0 ),
	CG_FRAME(     4,          0,   -1,   -1,     2, 0x0000,   5,    0, 255,   255,   2,  -128,   0,      0,     6,      0,  255,   255 ),
	0x00005d24,
};

const Sint32 pl04_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     7,     -1 ),
};

const Sint32 pl04_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,     8,     -1 ),
};

const Sint32 pl04_ef_06[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,     9,     -1,   2,    0,   1,     0, 255,    -1, 255,    255,     0,      0,    0,     0 ),
};
