/* Balrog (the boxer) (fighter 32): the animations, PL20_TBL.BIN on the Dreamcast. PL_DATA_WORK's
   bin_tbl points here, at the head (PL_CHAR_HEAD).

   pl20_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl20_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl20.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. Those after them are not
                             read.
   pl20_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl20_shot_NN, pl20_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl20_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl20_hit.c)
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

extern const Sint32 pl20_nml_00[], pl20_nml_01[], pl20_nml_02[], pl20_nml_03[], pl20_nml_04[], pl20_nml_05[],
	pl20_nml_06[], pl20_nml_06_loop[], pl20_nml_07[], pl20_nml_08[], pl20_nml_09[], pl20_nml_09_loop[],
	pl20_nml_10[], pl20_nml_11[], pl20_nml_12[], pl20_nml_12_loop[], pl20_nml_13[], pl20_nml_14[],
	pl20_nml_15[], pl20_nml_15_loop[], pl20_nml_16[], pl20_nml_16_loop[], pl20_nml_17[], pl20_nml_17_loop[],
	pl20_nml_18[], pl20_nml_51[], pl20_nml_19[], pl20_nml_19_loop[], pl20_nml_20[], pl20_nml_20_loop[],
	pl20_nml_21[], pl20_nml_22[], pl20_nml_23[], pl20_nml_23_loop[], pl20_nml_24[], pl20_nml_25[],
	pl20_nml_26[], pl20_nml_26_loop[], pl20_nml_27[], pl20_nml_28[], pl20_nml_29[], pl20_nml_29_loop[],
	pl20_dm_30[], pl20_dm_31[], pl20_nml_30[], pl20_nml_30_loop[], pl20_nml_31[], pl20_nml_31_loop[],
	pl20_nml_32[], pl20_nml_34[], pl20_nml_37[], pl20_nml_33[], pl20_nml_35[], pl20_nml_39[], pl20_nml_40[],
	pl20_nml_36[], pl20_nml_36_loop[], pl20_nml_44[], pl20_nml_44_loop[], pl20_nml_45[], pl20_nml_45_loop[],
	pl20_nml_42[], pl20_unused_00[], pl20_unused_01[], pl20_unused_02[], pl20_unused_03[], pl20_nml_41[],
	pl20_dm_00[], pl20_dm_01[], pl20_dm_01_loop[], pl20_dm_02[], pl20_dm_02_loop[], pl20_dm_03[],
	pl20_dm_03_loop[], pl20_dm_04[], pl20_dm_04_loop[], pl20_dm_05[], pl20_dm_05_loop[], pl20_dm_06[],
	pl20_dm_06_loop[], pl20_dm_07[], pl20_dm_07_loop[], pl20_dm_08[], pl20_dm_08_loop[], pl20_dm_09[],
	pl20_dm_09_loop[], pl20_dm_34[], pl20_dm_19[], pl20_dm_19_loop[], pl20_dm_20[], pl20_dm_21[], pl20_dm_22[],
	pl20_dm_27[], pl20_dm_32[], pl20_dm_33[], pl20_dm_33_loop[], pl20_nml_52[], pl20_dm_44[], pl20_dm_45[],
	pl20_dm_45_loop[], pl20_dm_23[], pl20_dm_23_loop[], pl20_dm_46[], pl20_dm_36[], pl20_dm_37[], pl20_dm_39[],
	pl20_dm_41[], pl20_dm_42[], pl20_dm_24[], pl20_dm_24_loop[], pl20_dm_26[], pl20_dm_25[], pl20_dm_25_loop[],
	pl20_dm_47[], pl20_dm_47_loop[], pl20_dm_48[], pl20_dm_48_loop[], pl20_atck_00[], pl20_atck_04[],
	pl20_atck_23[], pl20_atck_30[], pl20_atck_35[], pl20_atck_36[], pl20_atck_02[], pl20_atck_03[],
	pl20_atck_06[], pl20_atck_07[], pl20_atck_08[], pl20_atck_10[], pl20_atck_20[], pl20_atck_25[],
	pl20_unused_04[], pl20_atck_24[], pl20_atck_21[], pl20_atck_09[], pl20_atck_11[], pl20_atck_12[],
	pl20_atck_14[], pl20_atck_16[], pl20_atck_18[], pl20_atck_46[], pl20_atck_49[], pl20_atck_22[],
	pl20_atck_55[], pl20_atck_13[], pl20_atck_15[], pl20_atck_17[], pl20_atck_26[], pl20_atck_19[],
	pl20_own_74[], pl20_unused_05[], pl20_own_75[], pl20_own_11[], pl20_own_12[], pl20_own_17[], pl20_own_18[],
	pl20_own_19[], pl20_own_14[], pl20_own_15[], pl20_own_16[], pl20_own_72[], pl20_own_73[], pl20_own_20[],
	pl20_own_21[], pl20_own_22[], pl20_own_23[], pl20_own_24[], pl20_own_25[], pl20_own_26[], pl20_own_27[],
	pl20_own_28[], pl20_own_29[], pl20_own_30[], pl20_own_31[], pl20_own_32[], pl20_own_33[], pl20_own_49[],
	pl20_own_61[], pl20_own_62[], pl20_own_63[], pl20_own_64[], pl20_own_65[], pl20_own_66[], pl20_own_67[],
	pl20_own_68[], pl20_own_69[], pl20_own_70[], pl20_own_71[], pl20_own_34[], pl20_own_35[], pl20_own_36[],
	pl20_own_37[], pl20_own_40[], pl20_own_41[], pl20_own_42[], pl20_own_43[], pl20_own_44[], pl20_own_45[],
	pl20_own_46[], pl20_own_47[], pl20_own_48[], pl20_nml_54[], pl20_nml_55[], pl20_nml_56[], pl20_own_08[],
	pl20_own_01[], pl20_own_05[], pl20_own_60[], pl20_own_02[], pl20_own_03[], pl20_own_06[], pl20_own_04[],
	pl20_own_50[], pl20_own_52[], pl20_own_51[], pl20_own_53[], pl20_own_54[], pl20_own_55[], pl20_unused_06[],
	pl20_unused_07[], pl20_shot_00[], pl20_shot_01[], pl20_shot_02[], pl20_ef_00[], pl20_ef_01[], pl20_ef_02[],
	pl20_ef_03[], pl20_ef_04[];
extern const Sint32 *const pl20_unk_04[], *const pl20_nml_tbl[], *const pl20_own_tbl[],
	*const pl20_grp06_tbl[], *const pl20_atck_tbl[], *const pl20_dm_tbl[], *const pl20_shot_tbl[],
	*const pl20_ef_tbl[];
extern const Sint32 *const *const pl20_grp_tbl[];
extern const void *const pl20_char_head[];

const void *const pl20_char_head[] = {
	pl20_grp_tbl, pl20_unk_04, pl20_shot_tbl, pl20_ef_tbl,
};

const Sint32 *const pl20_unk_04[] = {
	pl20_nml_54, pl20_own_01, pl20_own_02, pl20_own_05, pl20_own_60, 0,
};

const Sint32 *const *const pl20_grp_tbl[] = {
	pl20_nml_tbl, pl20_dm_tbl, pl20_own_tbl, pl20_atck_tbl, pl20_nml_tbl, pl20_dm_tbl,
	pl20_grp06_tbl, pl20_atck_tbl, pl20_nml_tbl, pl20_dm_tbl, pl20_own_tbl, pl20_atck_tbl,
};

const Sint32 *const pl20_nml_tbl[] = {
	pl20_nml_00, pl20_nml_01, pl20_nml_02, pl20_nml_03, pl20_nml_04, pl20_nml_05,
	pl20_nml_06, pl20_nml_07, pl20_nml_08, pl20_nml_09, pl20_nml_10, pl20_nml_11,
	pl20_nml_12, pl20_nml_13, pl20_nml_14, pl20_nml_15, pl20_nml_16, pl20_nml_17,
	pl20_nml_18, pl20_nml_19, pl20_nml_20, pl20_nml_21, pl20_nml_22, pl20_nml_23,
	pl20_nml_24, pl20_nml_25, pl20_nml_26, pl20_nml_27, pl20_nml_28, pl20_nml_29,
	pl20_nml_30, pl20_nml_31, pl20_nml_32, pl20_nml_33, pl20_nml_34, pl20_nml_35,
	pl20_nml_36, pl20_nml_37, pl20_nml_34, pl20_nml_39, pl20_nml_40, pl20_nml_41,
	pl20_nml_42, pl20_nml_42, pl20_nml_44, pl20_nml_45, pl20_nml_45, pl20_nml_45,
	pl20_nml_45, pl20_nml_45, pl20_nml_41, pl20_nml_51, pl20_nml_52, pl20_nml_52,
	pl20_nml_54, pl20_nml_55, pl20_nml_56, pl20_nml_56, pl20_nml_41, pl20_nml_41,
	pl20_nml_41, pl20_nml_41, pl20_nml_41, pl20_nml_41, 0,
};

const Sint32 *const pl20_own_tbl[] = {
	pl20_nml_54, pl20_own_01, pl20_own_02, pl20_own_03, pl20_own_04, pl20_own_05,
	pl20_own_06, pl20_nml_41, pl20_own_08, pl20_nml_41, pl20_nml_41, pl20_own_11,
	pl20_own_12, pl20_own_12, pl20_own_14, pl20_own_15, pl20_own_16, pl20_own_17,
	pl20_own_18, pl20_own_19, pl20_own_20, pl20_own_21, pl20_own_22, pl20_own_23,
	pl20_own_24, pl20_own_25, pl20_own_26, pl20_own_27, pl20_own_28, pl20_own_29,
	pl20_own_30, pl20_own_31, pl20_own_32, pl20_own_33, pl20_own_34, pl20_own_35,
	pl20_own_36, pl20_own_37, pl20_own_37, pl20_own_37, pl20_own_40, pl20_own_41,
	pl20_own_42, pl20_own_43, pl20_own_44, pl20_own_45, pl20_own_46, pl20_own_47,
	pl20_own_48, pl20_own_49, pl20_own_50, pl20_own_51, pl20_own_52, pl20_own_53,
	pl20_own_54, pl20_own_55, pl20_nml_54, pl20_nml_55, pl20_nml_56, pl20_nml_56,
	pl20_own_60, pl20_own_61, pl20_own_62, pl20_own_63, pl20_own_64, pl20_own_65,
	pl20_own_66, pl20_own_67, pl20_own_68, pl20_own_69, pl20_own_70, pl20_own_71,
	pl20_own_72, pl20_own_73, pl20_own_74, pl20_own_75, 0,
};

const Sint32 *const pl20_grp06_tbl[] = {
	pl20_nml_54, pl20_own_01, pl20_own_02, pl20_own_03, pl20_own_04, pl20_own_05,
	pl20_own_06, pl20_nml_41, pl20_own_08, pl20_nml_41, pl20_nml_41, pl20_own_74,
	pl20_own_75, pl20_own_75, pl20_own_14, pl20_own_16, pl20_own_16, pl20_own_74,
	pl20_own_75, pl20_own_75, pl20_own_14, pl20_own_16, pl20_own_16, pl20_own_23,
	pl20_own_24, pl20_own_25, pl20_own_26, pl20_own_27, pl20_own_28, pl20_own_29,
	pl20_own_30, pl20_own_31, pl20_own_32, pl20_own_33, pl20_own_34, pl20_own_36,
	pl20_own_36, pl20_own_37, pl20_own_37, pl20_own_37, pl20_own_40, pl20_own_41,
	pl20_own_42, pl20_own_43, pl20_own_44, pl20_own_45, pl20_own_46, pl20_own_47,
	pl20_own_48, pl20_own_49, pl20_own_50, pl20_own_51, pl20_own_52, pl20_own_53,
	pl20_own_54, pl20_own_55, 0,
};

const Sint32 *const pl20_atck_tbl[] = {
	pl20_atck_00, pl20_atck_00, pl20_atck_02, pl20_atck_03, pl20_atck_04, pl20_atck_04,
	pl20_atck_06, pl20_atck_07, pl20_atck_08, pl20_atck_09, pl20_atck_10, pl20_atck_11,
	pl20_atck_12, pl20_atck_13, pl20_atck_14, pl20_atck_15, pl20_atck_16, pl20_atck_17,
	pl20_atck_18, pl20_atck_19, pl20_atck_20, pl20_atck_21, pl20_atck_22, pl20_atck_23,
	pl20_atck_24, pl20_atck_25, pl20_atck_26, pl20_atck_00, pl20_atck_00, pl20_atck_23,
	pl20_atck_30, pl20_atck_02, pl20_atck_03, pl20_atck_04, pl20_atck_04, pl20_atck_35,
	pl20_atck_36, pl20_atck_06, pl20_atck_07, pl20_atck_08, pl20_atck_20, pl20_atck_09,
	pl20_atck_10, pl20_atck_21, pl20_atck_11, pl20_atck_12, pl20_atck_46, pl20_atck_13,
	pl20_atck_14, pl20_atck_49, pl20_atck_15, pl20_atck_16, pl20_atck_22, pl20_atck_17,
	pl20_atck_18, pl20_atck_55, pl20_atck_19, 0,
};

const Sint32 *const pl20_dm_tbl[] = {
	pl20_dm_00, pl20_dm_01, pl20_dm_02, pl20_dm_03, pl20_dm_04, pl20_dm_05,
	pl20_dm_06, pl20_dm_07, pl20_dm_08, pl20_dm_09, pl20_nml_21, pl20_nml_22,
	pl20_nml_23, pl20_nml_24, pl20_nml_25, pl20_nml_26, pl20_nml_27, pl20_nml_28,
	pl20_nml_29, pl20_dm_19, pl20_dm_20, pl20_dm_21, pl20_dm_22, pl20_dm_23,
	pl20_dm_24, pl20_dm_25, pl20_dm_26, pl20_dm_27, pl20_dm_19, pl20_dm_21,
	pl20_dm_30, pl20_dm_31, pl20_dm_32, pl20_dm_33, pl20_dm_34, pl20_nml_00,
	pl20_dm_36, pl20_dm_37, pl20_dm_37, pl20_dm_39, pl20_dm_39, pl20_dm_41,
	pl20_dm_42, pl20_nml_52, pl20_dm_44, pl20_dm_45, pl20_dm_46, pl20_dm_47,
	pl20_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl20_win0, pl20_appear1, pl_init, pl_mv000, plxx_lost0, pl_win_set, pl_time_over, pl_to_normal */
const Sint32 pl20_nml_00[] = {
	CG_FRAME(     5,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,     9,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    11,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    10,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,     9,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl20_nml_01[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0, 160,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set */
const Sint32 pl20_nml_02[] = {
	CG_FRAME(     6,          0,    0,    0,    12,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    13,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    15,     -1,   1,    0,   2,     0,   0,     0,  13,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    16,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl20_nml_03[] = {
	CG_FRAME(     6,          0,    0,    0,    16,     -1,   1,    0,   2,     0,   0,     0, 103,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    15,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    14,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    13,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    12,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl20_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,    25,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,    24,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl20_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,    24,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl20_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,    26,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,    27,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,    28,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl20_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,    29,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,    30,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,    31,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,    25,     -1,   2,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl20_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_16_loop ),
};

/* nml 17: pl_mv031, pl_mv033 */
const Sint32 pl20_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    23,     -1,   1,    0,   2,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl20_nml_18[] = {
	CG_FRAME(     6,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
};

/* nml 51: pl_to_ochi */
const Sint32 pl20_nml_51[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl20_nml_19[] = {
	CG_FRAME(     6,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl20_nml_20[] = {
	CG_FRAME(     6,          0,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    22,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    21,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    20,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   3,    0,   0,     0,   0,     0,   0,     94,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_20_loop ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl20_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,    35,     -1,   1,    0,   2,     0,   0,     1,   0,     46,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl20_nml_22[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    36,     -1,   1,    0,   2,     0,   0,     1,   0,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl20_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,    36,     -1,   1,    0,   2,     0,   0,     1,   0,     46,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    35,     -1,   1,    0,   2,     0,   0,     1,   0,     46,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    35,     -1,   1,    0,   2,     0,   0,     1,   0,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl20_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,    37,     -1,   2,    0,   2,     0,   0,     2,   0,     46,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl20_nml_25[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    38,     -1,   2,    0,   2,     0,   0,     2, 160,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl20_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,    38,     -1,   2,    0,   2,     0,   0,     2,   0,     46,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    37,     -1,   2,    0,   2,     0,   0,     2,   0,     46,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    37,     -1,   2,    0,   2,     0,   0,     2,   0,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_26_loop ),
};

const Sint32 pl20_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   118,     -1,   3,    0,   2,     0,   0,     3,   0,     46,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   119,     -1,   3,    0,   2,     0,   0,     3,   0,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl20_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   119,     -1,   3,    0,   2,     0,   0,     3,   0,     46,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   118,     -1,   3,    0,   2,     0,   0,     3,   0,     46,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   3,    0,   2,     0,   0,     3,   0,     46,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_29_loop ),
};

const Sint32 pl20_dm_30[] = {
	CG_FRAME(     3,          0,    0,    0,    64,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    65,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    66,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    67,     -1,   5,    0,   2,     0,   0,     0,  21,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_30 ),
};

/* dm 31: pl_dm51 */
const Sint32 pl20_dm_31[] = {
	CG_FRAME(     3,          0,    0,    0,    67,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    66,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    65,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    64,     -1,   5,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_31 ),
};

/* nml 30: pl_escape_set */
const Sint32 pl20_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,    64,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    65,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    66,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    67,     -1,  12,    0,   3,     0,   0,     0,  22,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    68,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    69,     -1,  12,    0,   3,     0,   0,     0, 160,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    70,     -1,  12,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    71,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_30_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    1,    71,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_30_loop ),
};

/* nml 31: pl_dm46 */
const Sint32 pl20_nml_31[] = {
	CG_FRAME(     3,          0,    0,    1,    64,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    65,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    66,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    67,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    68,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    69,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    70,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_31_loop[] = {
	CG_FRAME(     3, FRAME_LOOP,    0,    1,    71,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_31_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl20_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,    45,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    40,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl20_catch1; nml 38: pl20_spd1, pl_dash_ism1 */
const Sint32 pl20_nml_34[] = {
	CG_FRAME(     3,          0,    0,    0,    41,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    42,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    43,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,    44,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl20_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,    45,     -1,  11,    0,   3,     0,   0,     0,  27,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    46, 0x1336,  11,    0,   3,     0,   0,     0, 156,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    47,     -1,  11,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    48,     -1,  11,    0,   3,     0,   0,     0,  27,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    49, 0x1337,  11,    0,   3,     0,   0,     0, 154,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,    50,     -1,  11,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_37 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl20_nml_33[] = {
	CG_FRAME(     6,          0,    0,    0,    51,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    52,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl20_catch1 */
const Sint32 pl20_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,    53,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    54,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    55,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl20_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    82, 0x302a,   1,    0,   3,     0,   0,     0, 154,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_39 ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl20_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_00 ),
};

/* nml 36: pl20_appear0 */
const Sint32 pl20_nml_36[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,   1,    0,   2,     0,   0,     0,  21,     70,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x1021,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,   -1,   -1,   205,     -1,   1,    0,   2,     0,   0,     0, 155,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   206,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   207,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    80,     -1,   1,    0,   2,     0,   0,     0, 145,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81, 0xf001,   1,    0,   2,     0,   0,     0, 153,     70,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    80,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136, 0x1021,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136, 0x1021,   1,    0,   2,     0,   0,     0, 145,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   139, 0x1021,   1,    0,   4,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   1,    0,   2,     0,   0,     0,  18,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   140,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   142,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124, 0x1021,   1,    0,   2,     0,   0,     0, 156,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   142,     -1,   1,    0,   4,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   136,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_36_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_36_loop ),
};

const Sint32 pl20_nml_44[] = {
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   1,    0,  15,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    85,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86, 0x3028,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    86, 0x3012,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    87,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,    88,     -1,   1,    0,   2,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(    32,          0,    0,    0,    90,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_44_loop[] = {
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   1,    0,   2,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    90,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    89,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,    90,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_44_loop ),
};

const Sint32 pl20_nml_45[] = {
	CG_FRAME(     4,          0,    0,    0,    84,     -1,   1,    0,  15,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    85,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    99, 0x3013,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   100,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
};

const Sint32 pl20_nml_45_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   1,    0,   2,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   101,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   101,     -1,   1,    0,   2,     0,   0,     0,   0,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_45_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl20_nml_42[] = {
	CG_FRAME(     6,          0,    0,    0,   271,     -1,   1,    0,   2,     0,   0,     0, 146,     70,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   271,     -1,   1,    0,   2,     0,   0,     0, 154,     70,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_42 ),
};

const Sint32 pl20_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	0x0000133c,
};

const Sint32 pl20_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl20_unused_01 ),
};

const Sint32 pl20_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     3,          0,    0,    0,     8,     -1,   1,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,     8,     -1,   1,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	0x00001484,
};

const Sint32 pl20_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	0x000014ec,
};

/* nml 41: pl_swalk_set; nml 58: pl_nage_on; nml 59: pl_nage_on; nml 60: pl_delta_set */
const Sint32 pl20_nml_41[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl20_nml_41 ),
};

const Sint32 pl20_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   243,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   250,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   275,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   278,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   277,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   276,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   260,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   261,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   262,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   263,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   264,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   265,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   266,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   267,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   268,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   268,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   268,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   258,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   259,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   255,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,   256,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_00 ),
};

const Sint32 pl20_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   242,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      1,    0,     0 ),
};

const Sint32 pl20_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_01_loop ),
};

const Sint32 pl20_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   244,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      1,    0,     0 ),
};

const Sint32 pl20_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl20_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   2,     0,   0,     0, 107,     22,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   245,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   244,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   243,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      1,    0,     0 ),
};

const Sint32 pl20_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   242,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_03_loop ),
};

const Sint32 pl20_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      5,    0,     0 ),
};

const Sint32 pl20_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      4,    0,     0 ),
	CG_NEXT( pl20_dm_04_loop ),
};

const Sint32 pl20_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   248,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   247,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      5,    0,     0 ),
};

const Sint32 pl20_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      4,    0,     0 ),
	CG_NEXT( pl20_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl20_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   248,     -1,   1,    0,   2,     0,   0,     0, 103,     22,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   249,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   248,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      5,    0,     0 ),
};

const Sint32 pl20_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   246,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      4,    0,     0 ),
	CG_NEXT( pl20_dm_06_loop ),
};

const Sint32 pl20_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   251,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      9,    0,     0 ),
};

const Sint32 pl20_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   251,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      8,    0,     0 ),
	CG_NEXT( pl20_dm_07_loop ),
};

const Sint32 pl20_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   253,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      9,    0,     0 ),
};

const Sint32 pl20_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   251,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      8,    0,     0 ),
	CG_NEXT( pl20_dm_08_loop ),
};

const Sint32 pl20_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   253,     -1,   2,    0,   2,     0,   0,     0,  32,     22,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   254,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   253,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   252,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      9,    0,     0 ),
};

const Sint32 pl20_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   251,     -1,   2,    0,   2,     0,   0,     0,   0,     22,     0,      8,    0,     0 ),
	CG_NEXT( pl20_dm_09_loop ),
};

const Sint32 pl20_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   248,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      6,    0,     0 ),
};

const Sint32 pl20_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   261,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     14,    0,     0 ),
};

const Sint32 pl20_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   262,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     15,    0,     0 ),
	CG_NEXT( pl20_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl20_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   265,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      8,    0,     0 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl20_dm_21[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   266,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,     12,    0,     0 ),
	CG_NEXT( pl20_dm_21 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl20_dm_22[] = {
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   8,    0,   2,     0,   0,    -1,   0,     22,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl20_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   268,     -1,   8,    0,   2,     0,   0,    -1, 160,     22,     0,     12,    0,     0 ),
	CG_NEXT( pl20_dm_27 ),
};

const Sint32 pl20_dm_32[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   250,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   248,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   275,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   278,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   277,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   276,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   262,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl20_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   263,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl20_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl20_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,    36,     -1,   1,    0,  22,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    72,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    73,     -1,   1,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    72,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    74,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl20_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,    38,     -1,   2,    0,   4,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    76,     -1,   2,    0,  22,     0,   0,     0, 161,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,    77,     -1,   2,    0,  22,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,    76,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,    78,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,    79,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   120,     -1,   3,    0,   4,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   121,     -1,   3,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   122,     -1,   3,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_45_loop ),
};

const Sint32 pl20_dm_23[] = {
	CG_FRAME(     8,          0,    0,    0,   257,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   258,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   259,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_23_loop ),
};

const Sint32 pl20_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   255,     -1,   8,    0,   2,     0,   0,    -1, 160,     22,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   256,     -1,   8,    0,   2,     0,   0,    -1,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_27 ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl20_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   260,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     13,    0,     0 ),
};

const Sint32 pl20_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   261,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     14,    0,     0 ),
};

const Sint32 pl20_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   262,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     15,    0,     0 ),
};

const Sint32 pl20_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   263,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     16,    0,     0 ),
};

const Sint32 pl20_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   264,     -1,   4,    0,   2,     0,   0,     0,   0,     22,     0,     17,    0,     0 ),
	CG_NEXT( pl20_dm_42 ),
};

const Sint32 pl20_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   261,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   262,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   269,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   270,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    20,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    19,     -1,   7,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl20_dm_26[] = {
	CG_FRAME(    16,          0,    0,    0,   271,     -1,   1,    0,   2,     0,   0,     0, 154,     22,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   272,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   273,     -1,   1,    0,   2,     0,   0,     0, 146,     22,     0,      0,    0,     0 ),
	CG_FRAME(    14, FRAME_LOOP,    0,    0,   274,     -1,   1,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl20_dm_25[] = {
	CG_FRAME(     7,          0,    0,    0,    32,     -1,   6,    0,   2,     0,   0,     0, 160,     22,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    23,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    23,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl20_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   280,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   283,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   266,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   267,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    32,     -1,   6,    0,   2,     0,   0,     0, 160,     22,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    33,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    34,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,    23,     -1,   6,    0,   2,     0,   0,     0,   0,     22,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_47_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,    23,     -1,   6,    0,   2,     0,   0,     0, 160,     22,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl20_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   279,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   280,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   281,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   282,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   283,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   265, 0x1333,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   266,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl20_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   268,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl20_dm_48_loop ),
};

const Sint32 pl20_atck_00[] = {
	CG_FRAME(     1,          0,    0,    0,   136, 0x1020,   1,    0,   5,     0,   0,     0, 160,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   136, 0x3008,   1,    0,   5,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   137,     -1,  16,    1,  14,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   136,     -1,  16,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_04[] = {
	CG_FRAME(     2,          0,    0,    0,   143, 0x1123,   1,    0,   5,     0,   0,     0, 160,    118,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   144,     -1,  55,   13,  14,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   143,     -1,  55,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_23[] = {
	CG_FRAME(     3,          0,    0,    0,   123,     -1,   1,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   124, 0x1221,  17,    0,   6,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   125,     -1,  18,    2,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   126,     -1,  19,    3,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,  19,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   125,     -1,  18,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,  17,    0,   4,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   186,     -1,  17,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187,     -1,  17,    0,   6,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   188, 0x1221,  72,    0,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   188,     -1,  72,    4,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,  51,    5,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   189,     -1,  51,    6,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   189,     -1,  51,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   188,     -1,  72,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   190,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,  17,    0,   4,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_35[] = {
	CG_FRAME(     3,          0,    0,    0,   131,     -1,   1,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   132, 0x1224,   1,    0,   6,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   133,     -1,  56,   14,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   134,     -1,  56,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   135,     -1,  57,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_36[] = {
	CG_FRAME(     4,          0,    0,    0,   186,     -1,  54,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187, 0x1224,  54,    0,   6,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   192,     -1,  59,   15,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   193,     -1,  59,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   190,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   191,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_02[] = {
	CG_FRAME(     3,          0,    0,    0,   128,     -1,  17,    0,   0,     0,   0,     0, 162,    118,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   129,     -1,  17,    0,   3,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   130, 0x1221,  53,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,  53,    7,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   130,     -1,  53,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   141,     -1,  54,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_03[] = {
	CG_FRAME(     6,          0,    0,    0,   138,     -1,  17,    0,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   139, 0x1221,  17,    0,   0,     0,   0,     0, 162,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   140,     -1,  20,    9,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   140,     -1,  20,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   141,     -1,  54,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   142,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_06[] = {
	CG_FRAME(     5,          0,    0,    0,   131,     -1,   1,    0,  12,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   132, 0x1224,   1,    0,   7,     0,   0,     0, 155,    118,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   133,     -1,  56,   16,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   134,     -1,  56,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   135,     -1,  57,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_07[] = {
	CG_FRAME(     6,          0,    0,    0,   145,     -1,  60,    0,   0,     0,   0,     0, 162,    118,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   146, 0x1224,  73,    0,  12,     0,   0,     0, 158,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   147,     -1,  74,   17,   0,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   148,     -1,  73,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,  73,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   150,     -1,  73,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   151,     -1,  17,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,     8,     -1,   1,    0,   2,     0,   0,     0,   0,    118,     0,      0,    0,     0 ),
};

/* atck 8: pl20_sit_p00 */
const Sint32 pl20_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   152, 0x1120,   2,    0,   5,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   153,     -1,  21,   18,  14,     0,   0,     0, 160,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   152,     -1,  21,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 10: pl20_sit_k00 */
const Sint32 pl20_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   159, 0x1123,   2,    0,   5,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   160,     -1,  62,   22,  14,     0,   0,     0, 160,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,   -1,   159,     -1,  62,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 20: pl20_sit_p00 */
const Sint32 pl20_atck_20[] = {
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   2,    0,   6,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195, 0x1221,  58,    0,  13,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  22,   19,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  22,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,  58,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 25: pl20_sit_p00 */
const Sint32 pl20_atck_25[] = {
	CG_FRAME(     3,          0,    0,    0,   194,     -1,   2,    0,   6,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   195, 0x1221,  58,    0,  13,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  22,   19,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  22,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,  58,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

const Sint32 pl20_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   194,     -1,   2,    0,   6,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195, 0x1221,  58,    0,  13,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   196,     -1,  22,   19,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   197,     -1,  22,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,  58,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 24: pl20_sit_k00 */
const Sint32 pl20_atck_24[] = {
	CG_FRAME(     2,          0,    0,    0,   194,     -1,   2,    0,   6,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   195, 0x1123,  58,    0,  13,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   196,     -1,  76,  103,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   197,     -1,  76,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   198,     -1,  58,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 21: pl20_sit_k00 */
const Sint32 pl20_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   199,     -1,  58,    0,   6,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   200, 0x1224,  58,    0,  13,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,  61,   23,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   201,     -1,  71,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   202,     -1,  71,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   198,     -1,  58,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 9: pl20_sit_p00 */
const Sint32 pl20_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   154,     -1,   2,    0,  12,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   155, 0x1221,  23,    0,   7,     0,   0,     0, 158,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156,     -1,  24,   20,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126,     -1,  46,   21,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   126,     -1,  46,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   157,     -1,  24,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   2,    0,   2,     0,   0,     0, 160,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 11: pl20_sit_k00 */
const Sint32 pl20_atck_11[] = {
	CG_FRAME(     5,          0,    0,    0,   161,     -1,  40,    0,  12,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162, 0x1224,  41,    0,   7,     0,   0,     0, 162,    142,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  42,   24,   0,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   163,     -1,  42,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   164,     -1,  41,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   165,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    142,     0,      0,    0,     0 ),
};

/* atck 12: pl20_jatck_set */
const Sint32 pl20_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   177, 0x1120,  47,    0,   5,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   178,     -1,  25,   25,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   179,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 14: pl20_jatck_set */
const Sint32 pl20_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   177, 0x1123,  47,    0,   5,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   178,     -1,  65,   28,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   179,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 16: pl20_jatck_set */
const Sint32 pl20_atck_16[] = {
	CG_FRAME(     3,          0,    0,    0,   166, 0x1120,  47,    0,   5,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   167,     -1,  52,   31,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   168,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   170,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 18: pl20_jatck_set */
const Sint32 pl20_atck_18[] = {
	CG_FRAME(     4,          0,    0,    0,   177, 0x1123,  47,    0,   5,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(    22,          0,    0,    0,   178,     -1,  68,   34,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   179,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   180,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_46[] = {
	CG_FRAME(     3,          0,    0,    0,   171,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   172, 0x1221,  47,    0,   6,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   173,     -1,  26,   26,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   173,     -1,  26,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   174,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   175,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_49[] = {
	CG_FRAME(     5,          0,    0,    0,   176,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   177, 0x1224,  47,    0,   6,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   178,     -1,  66,   29,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,  66,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   179,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 22: pl20_jatck_set */
const Sint32 pl20_atck_22[] = {
	CG_FRAME(     6,          0,    1,    0,   166, 0x1221,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   167,     -1,  63,   32,   6,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   168,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   169,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   170,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

const Sint32 pl20_atck_55[] = {
	CG_FRAME(     6,          0,    0,    0,   176,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   177, 0x1224,  47,    0,   6,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,  69,   35,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   178,     -1,  69,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   179,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 13: pl20_jatck_set */
const Sint32 pl20_atck_13[] = {
	CG_FRAME(     7,          0,    1,    0,   171,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   172, 0x1221,  47,    0,   7,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    1,    0,   173,     -1,  27,   27,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    0,   173,     -1,  27,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   174,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   175,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 15: pl20_jatck_set */
const Sint32 pl20_atck_15[] = {
	CG_FRAME(     6,          0,    0,    0,   181,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   182, 0x1224,  47,    0,   7,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   183,     -1,  67,   30,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,  67,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   184,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 17: pl20_jatck_set */
const Sint32 pl20_atck_17[] = {
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182, 0x1221,  47,    0,   7,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   183,     -1,  64,   33,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,  64,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,  64,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   184,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 26: pl20_jatck_set */
const Sint32 pl20_atck_26[] = {
	CG_FRAME(     2,          0,    0,    0,   181,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   182, 0x1221,  47,    0,   7,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   183,     -1,  64,   33,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   183,     -1,  64,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,  64,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   184,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   185,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* atck 19: pl20_jatck_set */
const Sint32 pl20_atck_19[] = {
	CG_FRAME(     4,          0,    0,    0,   181,     -1,  47,    0,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182, 0x1224,  47,    0,   7,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   183,     -1,  70,   36,   0,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   184,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   185,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    20,     -1,  47,    0,   2,    16,   0,     0,   0,    166,     0,      0,    0,     0 ),
};

/* own 74: pl20_sp00 (74 + atck_level) */
const Sint32 pl20_own_74[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x3018,  31,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x1021,  32,   43,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  32,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204,     -1,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x3018,  31,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x1021,  32,   43,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  32,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_75[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   204,     -1,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x3018,  31,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   205, 0x1021,  32,   47,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  32,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 11: pl20_sp00 (11 + atck_level) */
const Sint32 pl20_own_11[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x3018,  32,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x1021,  32,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,  32,   39,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205,     -1,  32,   39,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  32,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_12[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204,     -1,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x3018,  32,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205, 0x1021,  32,    0,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   205,     -1,  32,  102,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   205,     -1,  32,  102,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  32,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_17[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   161,     -1,  40,    0,   0,     0,   0,     0, 160,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   162, 0x3019,  41,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162, 0x1021,  41,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  42,   54,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163,     -1,  42,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,  41,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_18[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   161,     -1,  40,    0,   0,     0,   0,     0, 160,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162, 0x3019,  41,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162, 0x1021,  41,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  42,   55,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163,     -1,  42,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,  41,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_19[] = {
	CG_FRAME(     1,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   161,     -1,  40,    0,   0,     0,   0,     0, 160,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   162, 0x3019,  41,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   162, 0x1021,  41,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  42,   56,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   163,     -1,  42,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,  41,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   165,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210, 0x3019,  34,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   211,     -1,  34,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212, 0x1021,  35,   51,   0,     0,   0,     0,  27,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,  35,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,  34,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_15[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210, 0x3019,  34,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   211,     -1,  34,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212, 0x1021,  35,   52,   0,     0,   0,     0,  27,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,  35,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,  34,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_16[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210, 0x3019,  34,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   211,     -1,  34,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212, 0x1021,  35,   53,   0,     0,   0,     0,  27,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212,     -1,  35,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,  34,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 72: pl20_sp00 (72 + atck_level) */
const Sint32 pl20_own_72[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210, 0x3019,  34,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   211,     -1,  34,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212, 0x1021,  35,   51,   0,     0,   0,     0,  27,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,  35,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,  34,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_73[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   210, 0x3019,  34,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   211,     -1,  34,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212, 0x1021,  35,   53,   0,     0,   0,     0,  27,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   212,     -1,  35,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   213,     -1,  34,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,   214,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   155,     -1,  23,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156, 0x3018,  24,    0,   8,     0,   0,     0, 157,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x1021,  19,   57,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,  19,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   157,     -1,  23,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_21[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   155,     -1,  23,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156, 0x3018,  24,    0,   8,     0,   0,     0, 157,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x1021,  19,   58,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,  19,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   157,     -1,  23,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_22[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   209,     -1,  33,    0,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   155,     -1,  23,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   156, 0x3018,  24,    0,   8,     0,   0,     0, 157,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   126, 0x1021,  19,   59,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   126,     -1,  19,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   157,     -1,  23,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   158,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    25,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 23: pl20_sp50 (23 + atck_level) */
const Sint32 pl20_own_23[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301a,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  49,   60,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_24[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301b,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   205,     -1,  49,   61,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_25[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301c,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,  49,   62,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_26[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301d,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   205,     -1,  49,   63,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_27[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301e,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   205,     -1,  49,   64,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_28[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301f,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   205,     -1,  49,   65,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_29[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3020,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   205,     -1,  49,   66,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_30[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3021,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   205,     -1,  49,   67,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_31[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3022,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   205,     -1,  49,   68,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_32[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3023,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   205,     -1,  49,   69,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_33[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3023,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   205,     -1,  49,   70,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 49: pl20_sp70 */
const Sint32 pl20_own_49[] = {
	CG_FRAME(     4,          0,    0,    0,   215,     -1,  37,    0,   0,     0,   0,     0, 160,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   216, 0x3015,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   217,     -1,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   219, 0x1021,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   220,     -1,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   215,     -1,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   216,     -1,  37,    0,   0,     0,   0,     0, 160,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   217,     -1,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    29,          0,    0,   -1,   218,     -1,  37,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   219,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   203,     -1,  30,    0,  11,     0,   0,     0,  32,    190,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    1,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   83,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   84,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   85,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   86,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   87,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   88,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   89,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     2,          0,    1,    0,   205,     -1,  48,   90,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    1,    0,   205,     -1,  48,   91,   0,     0,   0,     0,   0,    190,     0,      0,    2,     0 ),
	CG_FRAME(     1,          0,    1,    1,   205,     -1,  48,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,   -1,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 61: pl20_sp50 (61 + atck_level) */
const Sint32 pl20_own_61[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301a,  31,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  49,   60,   0,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_62[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301b,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   205,     -1,  49,   61,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_63[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301c,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   205,     -1,  49,   62,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_64[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301d,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(     9,          0,    0,    0,   205,     -1,  49,   63,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_65[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301e,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   205,     -1,  49,   64,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_66[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x301f,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   205,     -1,  49,   65,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_67[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3020,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   205,     -1,  49,   66,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_68[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3021,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    13,          0,    0,    0,   205,     -1,  49,   67,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_69[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3022,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    14,          0,    0,    0,   205,     -1,  49,   68,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_70[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3023,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   205,     -1,  49,   69,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_71[] = {
	CG_FRAME(     4,          0,    0,    1,   215,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   216,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   217, 0x300c,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   218,     -1,  75,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   219, 0x1021,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x3023,  31,    0,   8,     0,   0,     0,  32,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   205,     -1,  49,   70,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  49,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 34: pl20_sp40 (34 + atck_level) */
const Sint32 pl20_own_34[] = {
	CG_FRAME(     5,          0,    0,    1,   154,     -1,  38,    0,  16,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   221,     -1,  38,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   222,     -1,  43,   71,   1,     0,   0,     0,  19,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    18,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_35[] = {
	CG_FRAME(     5,          0,    0,    1,   154,     -1,  38,    0,  16,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   221,     -1,  38,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   222,     -1,  43,   72,   1,     0,   0,     0,  19,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    18,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_36[] = {
	CG_FRAME(     5,          0,    0,    1,   154,     -1,  38,    0,  16,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   221,     -1,  38,    0,   1,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   222,     -1,  43,   73,   1,     0,   0,     0,  19,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,  47,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    17,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,    18,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 37: pl20_sp80 */
const Sint32 pl20_own_37[] = {
	CG_FRAME(     4,          0,    0,    0,   208,     -1,  37,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   -1,   208, 0x3026,  37,    0,  15,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(    42,          0,    0,   -1,   208,     -1,  37,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   208,     -1,  37,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

/* own 40: pl20_sp82 (40 + atck_level) */
const Sint32 pl20_own_40[] = {
	CG_FRAME(     2,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,  44,   74,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_41[] = {
	CG_FRAME(     2,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,  44,   75,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_42[] = {
	CG_FRAME(     2,          0,    0,    1,   203,     -1,  30,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   205,     -1,  44,   76,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

/* own 43: pl20_sp82 (43 + atck_level) */
const Sint32 pl20_own_43[] = {
	CG_FRAME(     3,          0,    0,    1,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  34,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1021,  34,    0,   8,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,  45,   77,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   212,     -1,  45,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_44[] = {
	CG_FRAME(     3,          0,    0,    1,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  34,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1021,  34,    0,   8,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,  45,   78,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   212,     -1,  45,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_45[] = {
	CG_FRAME(     3,          0,    0,    1,   208,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   210,     -1,  34,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   211, 0x1021,  34,    0,   8,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   212,     -1,  45,   79,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   212,     -1,  45,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_46[] = {
	CG_FRAME(     2,          0,    0,    1,   215,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   217,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  44,   80,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_47[] = {
	CG_FRAME(     2,          0,    0,    1,   215,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   217,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   218,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  44,   81,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_48[] = {
	CG_FRAME(     2,          0,    0,    1,   215,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   216,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   217,     -1,  36,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,   218,     -1,  36,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   220,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   203,     -1,  30,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   204, 0x1021,  31,    0,   8,     0,   0,     0,  32,    214,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   205,     -1,  44,   82,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   205,     -1,  44,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   206,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   207,     -1,  31,    0,   2,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

/* nml 54: pl_move20 */
const Sint32 pl20_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,    56,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,    57,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,    57,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* nml 55: pl_move20 */
const Sint32 pl20_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,    56,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    57,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    57,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl20_nml_56[] = {
	CG_FRAME(     6,          0,    0,    0,    58,     -1,  28,    0,  10,     0,   0,     0, 154,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,    59,     -1,  28,    0,  10,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,    59,     -1,  28,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,    60,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    61,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    61,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    62,     -1,  29,    0,  10,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    16,  FRAME_END,    0,    0,    63,     -1,  29,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 1: pl20_nage0 */
const Sint32 pl20_own_01[] = {
	CG_FRAME(     4,          0,    0,    0,   231,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     1,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   232,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   233, 0x300d,   0,    0,   2,     0,   0,     0,   0,    190,     3,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   234,     -1,   0,    0,  12,     0,   0,     0,   0,    190,     4,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   235,     -1,   0,    0,  12,     0,   0,     0,   0,    190,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   235,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     5,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   235,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     5,      0,    0,     0 ),
};

/* own 5: pl20_nage10 */
const Sint32 pl20_own_05[] = {
	CG_FRAME(     8,          0,    0,    0,   236,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     8,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   237,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     9,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   238, 0x300d,   0,    0,  12,     0,   0,     0,   0,    190,    10,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   239, 0x1021,   1,    0,   2,     0,   0,     0,   0,    190,    11,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   240,     -1,   1,    0,   2,     0,   0,     0,   0,    190,    12,      0,    0,     0 ),
	CG_FRAME(    15,          0,    0,    0,   240,     -1,   1,    0,   2,     0,   0,     0,   0,    190,    12,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   241,     -1,   1,    0,   2,     0,   0,     0,   0,    190,    12,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,   241,     -1,   1,    0,   2,     0,   0,     0,   0,    190,    12,      0,    0,     0 ),
};

/* own 60: pl20_catch0_2 */
const Sint32 pl20_own_60[] = {
	CG_FRAME(     8,          0,    0,    0,   223,     -1,   0,    0,   2,     0,   0,     0,   0,    190,    14,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   224, 0x300c,   0,    0,   2,     0,   0,     0,   0,    190,    15,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   225,     -1,   0,    0,   2,     0,   0,     0,   0,    190,    13,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   226,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_NEXT( pl20_own_60 ),
};

const Sint32 pl20_own_02[] = {
	CG_FRAME(    15,          0,    0,    0,   227,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     5,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   228,     -1,   0,    0,  12,     0,   0,     0,   0,    190,     5,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   229,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     6,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   230,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     7,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    20,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,  FRAME_END,    0,    0,    19,     -1,   0,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_03[] = {
	CG_FRAME(     6,          0,    0,    1,   111,     -1,   1,    0,   9,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   112,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     8,  FRAME_END,    0,    1,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_06[] = {
	CG_FRAME(     5,          0,    0,    1,   154,     -1,  38,    0,  12,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   221,     -1,  38,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,   222,     -1,  43,   38,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   185,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    21,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    20,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    19,     -1,   3,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    17,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,  FRAME_END,    0,    0,    18,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_own_04[] = {
	CG_FRAME(     8,          0,    0,    1,   111,     -1,   1,    0,   9,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   112,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    1,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   161,     -1,  40,    0,  11,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   162,     -1,  41,    0,   8,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1,  42,   37,   0,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   163,     -1,  42,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   164,     -1,  41,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,  FRAME_END,    0,    0,   165,     -1,   2,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 50: pl20_sp60 */
const Sint32 pl20_own_50[] = {
	CG_FRAME(     3,          0,    0,    0,    80,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

/* own 52: pl20_sp62 */
const Sint32 pl20_own_52[] = {
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0, 154,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    82, 0x302a,   1,    0,   2,     0,   0,     0, 146,    190,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_NEXT( pl20_own_52 ),
};

/* own 51: pl20_sp61 */
const Sint32 pl20_own_51[] = {
	CG_FRAME(     8,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    1,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_NEXT( pl20_own_51 ),
};

const Sint32 pl20_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_NEXT( pl20_own_53 ),
};

const Sint32 pl20_own_54[] = {
	CG_FRAME(     3,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_NEXT( pl20_own_54 ),
};

/* own 55: pl20_sp63 */
const Sint32 pl20_own_55[] = {
	CG_FRAME(     5,          0,    0,    0,    81,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,    82, 0x302a,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(    11,          0,    0,    0,    83,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
	CG_FRAME(     3,  FRAME_END,    0,    0,    80,     -1,   1,    0,   2,     0,   0,     0,   0,    190,     0,      0,    0,     0 ),
};

const Sint32 pl20_unused_06[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   111,     -1,   1,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   111,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   112,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    1,    0,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    1,    0,   113,     -1,   1,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 pl20_unused_07[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   114,     -1,   3,    0,  11,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   114,     -1,   3,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   115,     -1,   3,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(    48,          0,    1,    0,   116,     -1,   3,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    1,    0,   116,     -1,   3,    0,   0,     0,   0,     0,   0,    214,     0,      0,    0,     0 ),
};

const Sint32 *const pl20_shot_tbl[] = {
	pl20_shot_00, pl20_shot_01, pl20_shot_02, 0,
};

const Sint32 pl20_shot_00[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl20_shot_01[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   1,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl20_shot_02[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,    -1,     -1,   2,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 *const pl20_ef_tbl[] = {
	pl20_ef_00, pl20_ef_01, pl20_ef_02, pl20_ef_03, pl20_ef_04, pl20_ef_04,
	pl20_ef_03, 0,
};

const Sint32 pl20_ef_00[] = {
	CG_EF_FRAME(    12,          0,    0,    0,    91,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,    92,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    93,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    94,     -1 ),
};

const Sint32 pl20_ef_01[] = {
	CG_EF_FRAME(    12,          0,    0,    0,    95,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,    96,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    1,    97,     -1 ),
	CG_EF_FRAME(     1,  FRAME_END,    0,    0,    98,     -1 ),
};

const Sint32 pl20_ef_02[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   109,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   110,     -1 ),
	CG_NEXT( pl20_ef_02 ),
};

const Sint32 pl20_ef_03[] = {
	CG_EF_FRAME(     1,          0,    0,    0,   102,     -1 ),
	CG_EF_FRAME(     1,          0,    0,    0,   103,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   104,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   105,     -1 ),
	CG_EF_FRAME(     4,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     5,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     6,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(     7,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(     8,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(     9,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(    10,          0,    0,    0,   106,     -1 ),
	CG_EF_FRAME(    11,          0,    0,    0,   108,     -1 ),
	CG_EF_FRAME(    12,          0,    0,    0,   107,     -1 ),
	CG_EF_FRAME(    13,  FRAME_END,    0,    0,   108,     -1 ),
};

const Sint32 pl20_ef_04[] = {
	CG_EF_FRAME(     2,          0,    0,    2,     0,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    4,     4,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    2,     1,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    4,     5,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    2,     2,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    4,     6,     -1 ),
	CG_EF_FRAME(     2,          0,    0,    2,     3,     -1 ),
	CG_EF_FRAME(     2, FRAME_LOOP,    0,    0,     7,     -1 ),
	CG_NEXT( pl20_ef_04 ),
};
