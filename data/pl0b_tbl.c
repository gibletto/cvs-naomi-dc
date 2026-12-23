/* Sakura (fighter 11): the animations, PL0B_TBL.BIN on the Dreamcast. PL_DATA_WORK's bin_tbl points
   here, at the head (PL_CHAR_HEAD).

   pl0b_char_head            the head: the groups; a list of animations that the program is not seen
                             to read (unk_04), mostly its throws'; the shots' animations and the
                             effects' (ef_char_set)
   pl0b_grp_tbl              the groups, each a table of animations: nml the shared moves
                             (pl_main.c), dm the hit reactions (hit.c), own the fighter's own moves
                             (pl0b.c), atck the normal attacks (pl_atck_nml). pl_char_set( w, group,
                             no ) counts them 0 nml, 1 dm, 2 atck, 3 own. The eight after them are
                             the four again, and are not read.
   pl0b_GROUP_NN             an animation, named by the first group and number that has it: its
                             frames in order. A frame with FRAME_LOOP is followed by the frame the
                             animation goes on from (CG_NEXT; GROUP_NN_loop where that is no
                             animation's first frame); one with FRAME_END is its last
   pl0b_shot_NN, pl0b_ef_NN  the shots' and effects' animations; an effect's may have the short
                             frames of EF_FRAME
   pl0b_unused_NN            frames that nothing reaches

   A frame (FRAME_DATA), by the columns below:
     timer     the steps of the fight it is shown for
     flag      FRAME_END, FRAME_LOOP
     prm, type  a number and a code for the program (cg_prm, cg_type)
     no        the picture, -1 for none
     se        a sound, -1 for none: 0x1NNN a shared one, 0x3NNN the fighter's own, 0xf0NN a voice
     hit       its body boxes, the row of frame_box_tbl (pl0b_hit.c)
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

extern const Sint32 pl0b_nml_00[], pl0b_nml_01[], pl0b_nml_02[], pl0b_nml_03[], pl0b_nml_04[], pl0b_nml_05[],
	pl0b_nml_06[], pl0b_nml_06_loop[], pl0b_nml_07[], pl0b_nml_08[], pl0b_nml_09[], pl0b_nml_09_loop[],
	pl0b_nml_10[], pl0b_nml_11[], pl0b_nml_12[], pl0b_nml_12_loop[], pl0b_nml_13[], pl0b_nml_14[],
	pl0b_nml_15[], pl0b_nml_15_loop[], pl0b_nml_16[], pl0b_nml_16_loop[], pl0b_nml_17[], pl0b_nml_17_loop[],
	pl0b_nml_18[], pl0b_nml_51[], pl0b_nml_19[], pl0b_nml_19_loop[], pl0b_nml_20[], pl0b_nml_20_loop[],
	pl0b_nml_32[], pl0b_nml_34[], pl0b_nml_37[], pl0b_nml_38[], pl0b_nml_33[], pl0b_nml_35[], pl0b_nml_21[],
	pl0b_nml_22[], pl0b_nml_23[], pl0b_nml_23_loop[], pl0b_nml_24[], pl0b_nml_25[], pl0b_nml_26[],
	pl0b_nml_26_loop[], pl0b_nml_27[], pl0b_nml_28[], pl0b_nml_29[], pl0b_nml_29_loop[], pl0b_nml_30[],
	pl0b_nml_30_loop[], pl0b_nml_31[], pl0b_nml_36[], pl0b_nml_64[], pl0b_nml_64_loop[], pl0b_nml_65[],
	pl0b_nml_65_loop[], pl0b_nml_66[], pl0b_nml_67[], pl0b_nml_68[], pl0b_nml_69[], pl0b_nml_70[],
	pl0b_nml_71[], pl0b_nml_44[], pl0b_nml_44_loop[], pl0b_nml_72[], pl0b_nml_72_loop[], pl0b_nml_73[],
	pl0b_nml_73_loop[], pl0b_nml_45[], pl0b_nml_45_loop[], pl0b_nml_46[], pl0b_nml_46_loop[], pl0b_nml_47[],
	pl0b_nml_47_loop[], pl0b_nml_48[], pl0b_nml_48_loop[], pl0b_nml_49[], pl0b_nml_49_loop[], pl0b_nml_42[],
	pl0b_nml_42_loop[], pl0b_unused_00[], pl0b_nml_39[], pl0b_nml_39_loop[], pl0b_nml_40[], pl0b_dm_00[],
	pl0b_dm_01[], pl0b_dm_01_loop[], pl0b_dm_02[], pl0b_dm_02_loop[], pl0b_dm_03[], pl0b_dm_03_loop[],
	pl0b_dm_04[], pl0b_dm_04_loop[], pl0b_dm_05[], pl0b_dm_05_loop[], pl0b_dm_06[], pl0b_dm_06_loop[],
	pl0b_dm_07[], pl0b_dm_07_loop[], pl0b_dm_08[], pl0b_dm_08_loop[], pl0b_dm_09[], pl0b_dm_09_loop[],
	pl0b_dm_34[], pl0b_dm_19[], pl0b_dm_19_loop[], pl0b_dm_20[], pl0b_dm_21[], pl0b_dm_22[], pl0b_dm_27[],
	pl0b_dm_32[], pl0b_dm_32_loop[], pl0b_dm_33[], pl0b_dm_33_loop[], pl0b_nml_52[], pl0b_dm_44[],
	pl0b_dm_45[], pl0b_dm_45_loop[], pl0b_dm_23[], pl0b_dm_23_loop[], pl0b_dm_36[], pl0b_dm_37[], pl0b_dm_39[],
	pl0b_dm_41[], pl0b_dm_42[], pl0b_dm_46[], pl0b_dm_24[], pl0b_dm_24_loop[], pl0b_dm_26[], pl0b_dm_25[],
	pl0b_dm_25_loop[], pl0b_dm_47[], pl0b_dm_47_loop[], pl0b_dm_48[], pl0b_dm_48_loop[], pl0b_atck_00[],
	pl0b_atck_00_loop[], pl0b_atck_29[], pl0b_atck_29_loop[], pl0b_atck_30[], pl0b_atck_30_loop[],
	pl0b_atck_02[], pl0b_atck_02_loop[], pl0b_atck_03[], pl0b_atck_03_loop[], pl0b_atck_04[],
	pl0b_atck_04_loop[], pl0b_atck_20[], pl0b_atck_20_loop[], pl0b_atck_06[], pl0b_atck_06_loop[],
	pl0b_atck_07[], pl0b_atck_07_loop[], pl0b_atck_08[], pl0b_atck_08_loop[], pl0b_atck_26[],
	pl0b_atck_26_loop[], pl0b_atck_09[], pl0b_atck_09_loop[], pl0b_atck_10[], pl0b_atck_10_loop[],
	pl0b_atck_43[], pl0b_atck_43_loop[], pl0b_atck_11[], pl0b_atck_11_loop[], pl0b_atck_12[], pl0b_atck_24[],
	pl0b_atck_13[], pl0b_atck_14[], pl0b_atck_15[], pl0b_atck_22[], pl0b_unused_01[], pl0b_nml_54[],
	pl0b_nml_55[], pl0b_nml_56[], pl0b_own_46[], pl0b_own_02[], pl0b_own_02_loop[], pl0b_own_03[],
	pl0b_own_03_loop[], pl0b_own_04[], pl0b_own_04_loop[], pl0b_own_05[], pl0b_own_05_loop[], pl0b_own_06[],
	pl0b_own_06_loop[], pl0b_own_07[], pl0b_own_07_loop[], pl0b_own_08[], pl0b_own_08_loop[], pl0b_atck_21[],
	pl0b_atck_21_loop[], pl0b_unused_02[], pl0b_unused_03[], pl0b_own_10[], pl0b_own_10_loop[],
	pl0b_unused_04[], pl0b_own_11[], pl0b_own_11_loop[], pl0b_own_13[], pl0b_own_13_loop[], pl0b_own_74[],
	pl0b_own_74_loop[], pl0b_own_75[], pl0b_own_75_loop[], pl0b_own_14[], pl0b_own_15[], pl0b_own_16[],
	pl0b_own_17[], pl0b_own_18[], pl0b_own_18_loop[], pl0b_own_19[], pl0b_own_19_loop[], pl0b_own_20[],
	pl0b_own_20_loop[], pl0b_own_53[], pl0b_own_53_loop[], pl0b_own_55[], pl0b_own_55_loop[], pl0b_own_56[],
	pl0b_own_56_loop[], pl0b_own_76[], pl0b_own_76_loop[], pl0b_own_77[], pl0b_own_78[], pl0b_own_57[],
	pl0b_own_57_loop[], pl0b_own_58[], pl0b_own_58_loop[], pl0b_own_79[], pl0b_own_79_loop[], pl0b_own_80[],
	pl0b_own_80_loop[], pl0b_own_60[], pl0b_own_60_loop[], pl0b_own_63[], pl0b_own_63_loop[], pl0b_own_61[],
	pl0b_own_61_loop[], pl0b_own_64[], pl0b_own_64_loop[], pl0b_own_66[], pl0b_own_66_loop[], pl0b_own_67[],
	pl0b_own_67_loop[], pl0b_own_25[], pl0b_own_25_loop[], pl0b_own_26[], pl0b_own_26_loop[], pl0b_own_27[],
	pl0b_own_27_loop[], pl0b_own_21[], pl0b_own_21_loop[], pl0b_unused_05[], pl0b_own_22[], pl0b_own_22_loop[],
	pl0b_own_72[], pl0b_own_72_loop[], pl0b_own_73[], pl0b_own_73_loop[], pl0b_own_81[], pl0b_own_81_loop[],
	pl0b_own_24[], pl0b_own_24_loop[], pl0b_own_28[], pl0b_own_28_loop[], pl0b_own_29[], pl0b_own_29_loop[],
	pl0b_own_30[], pl0b_own_30_loop[], pl0b_own_31[], pl0b_own_31_loop[], pl0b_own_32[], pl0b_own_32_loop[],
	pl0b_own_33[], pl0b_own_33_loop[], pl0b_own_34[], pl0b_own_34_loop[], pl0b_own_35[], pl0b_own_35_loop[],
	pl0b_own_69[], pl0b_unused_06[], pl0b_own_70[], pl0b_unused_07[], pl0b_own_71[], pl0b_unused_08[],
	pl0b_own_09[], pl0b_own_09_loop[], pl0b_own_36[], pl0b_own_43[], pl0b_own_37[], pl0b_own_44[],
	pl0b_own_38[], pl0b_own_45[], pl0b_own_40[], pl0b_own_40_loop[], pl0b_own_41[], pl0b_own_41_loop[],
	pl0b_own_42[], pl0b_own_42_loop[], pl0b_own_39[], pl0b_own_39_loop[], pl0b_own_47[], pl0b_own_48[],
	pl0b_own_49[], pl0b_own_49_loop[], pl0b_own_51[], pl0b_shot_00[], pl0b_shot_00_loop[], pl0b_shot_01[],
	pl0b_shot_01_loop[], pl0b_shot_02[], pl0b_shot_02_loop[], pl0b_shot_15[], pl0b_shot_15_loop[],
	pl0b_shot_16[], pl0b_shot_16_loop[], pl0b_shot_06[], pl0b_shot_06_loop[], pl0b_shot_07[],
	pl0b_shot_07_loop[], pl0b_shot_08[], pl0b_shot_08_loop[], pl0b_shot_03[], pl0b_shot_03_loop[],
	pl0b_shot_04[], pl0b_shot_04_loop[], pl0b_shot_05[], pl0b_shot_05_loop[], pl0b_shot_18[],
	pl0b_shot_18_loop[], pl0b_ef_00[], pl0b_ef_02[], pl0b_ef_03[], pl0b_ef_04[], pl0b_ef_05[], pl0b_ef_06[],
	pl0b_ef_07[], pl0b_ef_08[], pl0b_ef_09[], pl0b_ef_10[], pl0b_ef_11[], pl0b_ef_12[], pl0b_ef_13[],
	pl0b_ef_14[], pl0b_ef_15[], pl0b_ef_16[], pl0b_ef_17[], pl0b_ef_18[];
extern const Sint32 *const pl0b_unk_04[], *const pl0b_nml_tbl[], *const pl0b_atck_tbl[], *const pl0b_own_tbl[],
	*const pl0b_dm_tbl[], *const pl0b_ef_tbl[], *const pl0b_shot_tbl[];
extern const Sint32 *const *const pl0b_grp_tbl[];
extern const void *const pl0b_char_head[];

const void *const pl0b_char_head[] = {
	pl0b_grp_tbl, pl0b_unk_04, pl0b_shot_tbl, pl0b_ef_tbl,
};

const Sint32 *const pl0b_unk_04[] = {
	pl0b_nml_54, pl0b_nml_56, pl0b_own_02, pl0b_own_03, pl0b_own_04, pl0b_own_05,
	pl0b_own_06, pl0b_own_07, pl0b_own_08, pl0b_own_46, 0,
};

const Sint32 *const *const pl0b_grp_tbl[] = {
	pl0b_nml_tbl, pl0b_dm_tbl, pl0b_own_tbl, pl0b_atck_tbl, pl0b_nml_tbl, pl0b_dm_tbl,
	pl0b_own_tbl, pl0b_atck_tbl, pl0b_nml_tbl, pl0b_dm_tbl, pl0b_own_tbl, pl0b_atck_tbl,
};

const Sint32 *const pl0b_nml_tbl[] = {
	pl0b_nml_00, pl0b_nml_01, pl0b_nml_02, pl0b_nml_03, pl0b_nml_04, pl0b_nml_05,
	pl0b_nml_06, pl0b_nml_07, pl0b_nml_08, pl0b_nml_09, pl0b_nml_10, pl0b_nml_11,
	pl0b_nml_12, pl0b_nml_13, pl0b_nml_14, pl0b_nml_15, pl0b_nml_16, pl0b_nml_17,
	pl0b_nml_18, pl0b_nml_19, pl0b_nml_20, pl0b_nml_21, pl0b_nml_22, pl0b_nml_23,
	pl0b_nml_24, pl0b_nml_25, pl0b_nml_26, pl0b_nml_27, pl0b_nml_28, pl0b_nml_29,
	pl0b_nml_30, pl0b_nml_31, pl0b_nml_32, pl0b_nml_33, pl0b_nml_34, pl0b_nml_35,
	pl0b_nml_36, pl0b_nml_37, pl0b_nml_38, pl0b_nml_39, pl0b_nml_40, pl0b_nml_02,
	pl0b_nml_42, pl0b_nml_42, pl0b_nml_44, pl0b_nml_45, pl0b_nml_46, pl0b_nml_47,
	pl0b_nml_48, pl0b_nml_49, pl0b_nml_00, pl0b_nml_51, pl0b_nml_52, pl0b_nml_52,
	pl0b_nml_54, pl0b_nml_55, pl0b_nml_56, pl0b_nml_56, pl0b_nml_55, pl0b_nml_55,
	pl0b_nml_00, pl0b_nml_00, pl0b_nml_00, pl0b_nml_00, pl0b_nml_64, pl0b_nml_65,
	pl0b_nml_66, pl0b_nml_67, pl0b_nml_68, pl0b_nml_69, pl0b_nml_70, pl0b_nml_71,
	pl0b_nml_72, pl0b_nml_73, 0,
};

const Sint32 *const pl0b_atck_tbl[] = {
	pl0b_atck_00, pl0b_atck_00, pl0b_atck_02, pl0b_atck_03, pl0b_atck_04, pl0b_atck_04,
	pl0b_atck_06, pl0b_atck_07, pl0b_atck_08, pl0b_atck_09, pl0b_atck_10, pl0b_atck_11,
	pl0b_atck_12, pl0b_atck_13, pl0b_atck_14, pl0b_atck_15, pl0b_atck_12, pl0b_atck_13,
	pl0b_atck_14, pl0b_atck_15, pl0b_atck_20, pl0b_atck_21, pl0b_atck_22, pl0b_atck_22,
	pl0b_atck_24, pl0b_atck_24, pl0b_atck_26, pl0b_atck_00, pl0b_atck_00, pl0b_atck_29,
	pl0b_atck_30, pl0b_atck_02, pl0b_atck_03, pl0b_atck_04, pl0b_atck_04, pl0b_atck_20,
	pl0b_atck_20, pl0b_atck_06, pl0b_atck_07, pl0b_atck_08, pl0b_atck_26, pl0b_atck_09,
	pl0b_atck_10, pl0b_atck_43, pl0b_atck_11, pl0b_atck_12, pl0b_atck_24, pl0b_atck_13,
	pl0b_atck_14, pl0b_atck_15, pl0b_atck_22, pl0b_atck_12, pl0b_atck_24, pl0b_atck_13,
	pl0b_atck_14, pl0b_atck_15, pl0b_atck_22, pl0b_atck_21, 0,
};

const Sint32 *const pl0b_own_tbl[] = {
	pl0b_nml_54, pl0b_nml_56, pl0b_own_02, pl0b_own_03, pl0b_own_04, pl0b_own_05,
	pl0b_own_06, pl0b_own_07, pl0b_own_08, pl0b_own_09, pl0b_own_10, pl0b_own_11,
	pl0b_own_11, pl0b_own_13, pl0b_own_14, pl0b_own_15, pl0b_own_16, pl0b_own_17,
	pl0b_own_18, pl0b_own_19, pl0b_own_20, pl0b_own_21, pl0b_own_22, pl0b_own_22,
	pl0b_own_24, pl0b_own_25, pl0b_own_26, pl0b_own_27, pl0b_own_28, pl0b_own_29,
	pl0b_own_30, pl0b_own_31, pl0b_own_32, pl0b_own_33, pl0b_own_34, pl0b_own_35,
	pl0b_own_36, pl0b_own_37, pl0b_own_38, pl0b_own_39, pl0b_own_40, pl0b_own_41,
	pl0b_own_42, pl0b_own_43, pl0b_own_44, pl0b_own_45, pl0b_own_46, pl0b_own_47,
	pl0b_own_48, pl0b_own_49, pl0b_own_49, pl0b_own_51, pl0b_own_51, pl0b_own_53,
	pl0b_own_53, pl0b_own_55, pl0b_own_56, pl0b_own_57, pl0b_own_58, pl0b_own_58,
	pl0b_own_60, pl0b_own_61, pl0b_own_61, pl0b_own_63, pl0b_own_64, pl0b_own_64,
	pl0b_own_66, pl0b_own_67, pl0b_own_67, pl0b_own_69, pl0b_own_70, pl0b_own_71,
	pl0b_own_72, pl0b_own_73, pl0b_own_74, pl0b_own_75, pl0b_own_76, pl0b_own_77,
	pl0b_own_78, pl0b_own_79, pl0b_own_80, pl0b_own_81, 0,
};

const Sint32 *const pl0b_dm_tbl[] = {
	pl0b_dm_00, pl0b_dm_01, pl0b_dm_02, pl0b_dm_03, pl0b_dm_04, pl0b_dm_05,
	pl0b_dm_06, pl0b_dm_07, pl0b_dm_08, pl0b_dm_09, pl0b_nml_21, pl0b_nml_22,
	pl0b_nml_23, pl0b_nml_24, pl0b_nml_25, pl0b_nml_26, pl0b_nml_27, pl0b_nml_28,
	pl0b_nml_29, pl0b_dm_19, pl0b_dm_20, pl0b_dm_21, pl0b_dm_22, pl0b_dm_23,
	pl0b_dm_24, pl0b_dm_25, pl0b_dm_26, pl0b_dm_27, pl0b_dm_19, pl0b_dm_21,
	pl0b_nml_30, pl0b_nml_31, pl0b_dm_32, pl0b_dm_33, pl0b_dm_34, pl0b_nml_00,
	pl0b_dm_36, pl0b_dm_37, pl0b_dm_37, pl0b_dm_39, pl0b_dm_39, pl0b_dm_41,
	pl0b_dm_42, pl0b_nml_52, pl0b_dm_44, pl0b_dm_45, pl0b_dm_46, pl0b_dm_47,
	pl0b_dm_48, 0,
};

	/*        timer        flag   prm  type     no      se  hit  atck  act  jphos  own  guard   fm  unk_0f  catch  ef_pos  back  front */

/* nml 0: pl0b_win0, pl0b_appear1, pl0b_appear10, pl0b_appear14, pl_init, pl_mv000, plxx_lost0,
   pl_win_set, pl_time_over, pl_to_normal; nml 60: pl_delta_set */
const Sint32 pl0b_nml_00[] = {
	CG_FRAME(     8,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   138,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   133,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   134,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   135,     -1,   1,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   136,     -1,   1,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 1: pl_mv000, pl_to_sit */
const Sint32 pl0b_nml_01[] = {
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   145,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8,          0,    0,    0,   143,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_FRAME(     8,          0,    0,    0,   142,     -1,   2,    0,   3,     0,   0,     0, 160,     98,     0,      0,    0,     1 ),
	CG_FRAME(     8,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     2 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     3 ),
	CG_NEXT( pl0b_nml_01 ),
};

/* nml 2: em_mv20, pl_walk_set; nml 41: pl_swalk_set */
const Sint32 pl0b_nml_02[] = {
	CG_FRAME(     3,          0,    0,    0,   146,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   147,     -1,   1,    0,   3,     0,   0,     0,  38,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   148,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   149,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   150,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   151,     -1,   1,    0,   3,     0,   0,     0,  15,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_02 ),
};

/* nml 3: em_mv20, pl_walk_set */
const Sint32 pl0b_nml_03[] = {
	CG_FRAME(     3,          0,    0,    0,   152,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   153,     -1,   1,    0,   3,     0,   0,     0,  71,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   154,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   155,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   156,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   157,     -1,   1,    0,   3,     0,   0,     0, 110,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_03 ),
};

/* nml 4: pl_mv012, pl_stand_set */
const Sint32 pl0b_nml_04[] = {
	CG_FRAME(     2,          0,    0,    2,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_05[] = {
	CG_FRAME(     2,          0,    0,    1,   140,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_06[] = {
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_06_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_06_loop ),
};

/* nml 7: pl_mv010, pl_sit_set */
const Sint32 pl0b_nml_07[] = {
	CG_FRAME(     2,          0,    0,    2,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_08[] = {
	CG_FRAME(     2,          0,    0,    1,   140,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_09[] = {
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_09_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_09_loop ),
};

/* nml 10: pl_turn_set */
const Sint32 pl0b_nml_10[] = {
	CG_FRAME(     2,          0,    0,    0,   186,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_11[] = {
	CG_FRAME(     2,          0,    0,    1,   187,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_12[] = {
	CG_FRAME(     2,          0,    0,    2,   188,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_12_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   132,     -1,   1,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_12_loop ),
};

/* nml 13: pl_turn_set */
const Sint32 pl0b_nml_13[] = {
	CG_FRAME(     2,          0,    0,    0,   189,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_14[] = {
	CG_FRAME(     2,          0,    0,    1,   190,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_15[] = {
	CG_FRAME(     2,          0,    0,    2,   191,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    2,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_15_loop ),
};

/* nml 16: pl_mv037, pl_mv03a, pl_jump_set, pl_low_jump_set */
const Sint32 pl0b_nml_16[] = {
	CG_FRAME(     2,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_16_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_16_loop ),
};

/* nml 17: pl0b_sp81, pl0b_sp82, pl0b_spc2, pl_mv031, pl_mv033 */
const Sint32 pl0b_nml_17[] = {
	CG_FRAME(     2,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_17_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_17_loop ),
};

/* nml 18: pl_mv030, pl_mv039 */
const Sint32 pl0b_nml_18[] = {
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   158,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   159,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   160,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   161,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   162,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   163,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   164,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

/* nml 51: pl0b_spb1, pl_to_ochi */
const Sint32 pl0b_nml_51[] = {
	CG_FRAME(     4,          0,    0,    0,   165,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   166,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_51 ),
};

/* nml 19: pl_mv030, pl_mv035, pl_mv039 */
const Sint32 pl0b_nml_19[] = {
	CG_FRAME(     4,          0,    0,    0,   168,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   168,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   169,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   170,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   171,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   172,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   173,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   174,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_19_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   175,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   176,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

/* nml 20: pl_mv030, pl_mv039 */
const Sint32 pl0b_nml_20[] = {
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   177,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   178,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   179,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_20_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   184,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   185,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_20_loop ),
};

/* nml 32: read19, pl_fdash_set */
const Sint32 pl0b_nml_32[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   208,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   209,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   210,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 34: pl0b_catch2 */
const Sint32 pl0b_nml_34[] = {
	CG_FRAME(     4,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 37: read1b, read1c, catch_roll_set, pl_nage_wait */
const Sint32 pl0b_nml_37[] = {
	CG_FRAME(     7,          0,    0,    0,   211,     -1,  14,    0,   3,     0,   0,     0,  19,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   212, 0x1336,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   213,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   214,     -1,  14,    0,   3,     0,   0,     0,  18,    112,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   215, 0x1337,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   216,     -1,  14,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_37 ),
};

/* nml 38: pl0b_roll1, pl_dash_ism1 */
const Sint32 pl0b_nml_38[] = {
	CG_FRAME(     4,          0,    0,    0,   217,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   218,     -1,   1,    0,   3,     0,   0,     0, 106,    112,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   219, 0x1336,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   219, 0x300d,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   220,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   221,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   222,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 33: read1a, pl_bdash_set */
const Sint32 pl0b_nml_33[] = {
	CG_FRAME(     3,          0,    0,    1,   223,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   224,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    2,   225,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
};

/* nml 35: pl0b_catch2 */
const Sint32 pl0b_nml_35[] = {
	CG_FRAME(     5,          0,    0,    0,   226,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,    112,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 21: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0b_nml_21[] = {
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     1,   0,     74,     0,      0,    0,     0 ),
};

/* nml 22: pl_mv061, pl_mv062 */
const Sint32 pl0b_nml_22[] = {
	CG_FRAME(    22,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     1, 146,     74,     0,      0,    0,     0 ),
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     1, 154,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_22 ),
};

/* nml 23: pl_mv060; dm 12: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0b_nml_23[] = {
	CG_FRAME(     8,          0,    0,    0,   198,     -1,   1,    0,   3,     0,   0,     1,   0,     74,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     1,   0,     74,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   197,     -1,   1,    0,   3,     0,   0,     1,   0,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_23_loop ),
};

/* nml 24: em_guard_set, pl_mv064, pl_guard_set */
const Sint32 pl0b_nml_24[] = {
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     2,   0,     74,     0,      0,    0,     0 ),
};

/* nml 25: pl_mv060, pl_mv063 */
const Sint32 pl0b_nml_25[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     2,   0,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_25 ),
};

/* nml 26: pl_mv062; dm 15: grd_enable_ck, dm_grd_init, dm_grd_piyo, pl_dm11 */
const Sint32 pl0b_nml_26[] = {
	CG_FRAME(     8,          0,    0,    0,   203,     -1,   2,    0,   3,     0,   0,     2,   0,     74,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     2,   0,     74,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   202,     -1,   2,    0,   3,     0,   0,     2,   0,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_26_loop ),
};

const Sint32 pl0b_nml_27[] = {
	CG_FRAME(     8,          0,    0,    0,   367,     -1,   3,    0,   3,     0,   0,     3,   0,     74,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_28[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   368,     -1,   3,    0,   3,     0,   0,     3,   0,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_28 ),
};

/* dm 18: dm_grd_init, dm_grd_piyo */
const Sint32 pl0b_nml_29[] = {
	CG_FRAME(    12,          0,    0,    0,   368,     -1,   3,    0,   3,     0,   0,     3,   0,     74,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   367,     -1,   3,    0,   3,     0,   0,     3,   0,     74,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   158,     -1,   3,    0,   3,     0,   0,     3,   0,     74,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_29_loop ),
};

/* nml 30: pl_escape_set */
const Sint32 pl0b_nml_30[] = {
	CG_FRAME(     2,          0,    0,    1,   207,     -1,   1,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   250,     -1,  12,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   251,     -1,  12,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   252,     -1,  12,    0,   3,     0,   0,     0, 168,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   253,     -1,  12,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   254,     -1,  12,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   255,     -1,  12,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   139,     -1,   1,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_30_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_30_loop ),
};

/* nml 31: pl_dm46; dm 31: pl_dm51 */
const Sint32 pl0b_nml_31[] = {
	CG_FRAME(     3,          0,    0,    0,   253,     -1,   5,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   252,     -1,   5,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   251,     -1,   5,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   250,     -1,   5,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_31 ),
};

/* nml 36: pl0b_appear0 */
const Sint32 pl0b_nml_36[] = {
	CG_FRAME(     8,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292, 0xf000,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0, 146,    242,     0,      0,    0,     0 ),
	CG_FRAME(    36,          0,    0,    0,   294,     -1,   1,    0,   0,     0,   0,     0, 155,    242,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    1,   294,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_64[] = {
	CG_FRAME(     1,          0,    0,    1,   283,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   283,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_64_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   284,     -1,  16,    0,   3,     0,   0,     0,   9,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   285,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_64_loop ),
};

const Sint32 pl0b_nml_65[] = {
	CG_FRAME(    12,          0,    0,    0,   286,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   287,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   288,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   187,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   188,     -1,  16,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_65_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    252,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_65_loop ),
};

const Sint32 pl0b_nml_66[] = {
	CG_FRAME(     8,          0,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   362,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   363,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   365,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   364,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   365,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_66 ),
};

const Sint32 pl0b_nml_67[] = {
	CG_FRAME(     8,          0,    0,    0,   366,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,  FRAME_END,    0,    0,   132,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

/* nml 68: pl0b_appear11 */
const Sint32 pl0b_nml_68[] = {
	CG_FRAME(     8,          0,    0,    0,   372,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   373,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   372,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   373,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   372,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   373,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   374,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   375,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_68 ),
};

/* nml 69: pl0b_appear13 */
const Sint32 pl0b_nml_69[] = {
	CG_FRAME(     8,          0,    0,    0,   376,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   377,     -1,  16,    0,   3,     0,   0,     0, 153,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   378,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   379,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_70[] = {
	CG_FRAME(     8,          0,    0,    0,   380,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   381,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   382,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   383, 0xf002,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   384,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   385,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   386,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(    34,          0,    0,    0,   387,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_71[] = {
	CG_FRAME(     8,          0,    0,    0,   388, 0xf003,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   389,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   390,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   391,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(    24,          0,    0,    0,   392,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   393,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   394,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   137,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

/* nml 44: win_0000, win_1000 (44 + win_pause_no), win_2000 (44 + win_pause_no) */
const Sint32 pl0b_nml_44[] = {
	CG_FRAME(     8,          0,    0,    0,   295,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   296,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   297, 0x1340,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_44_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   298,     -1,  16,    0,   3,     0,   0,     0, 148,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  16,    0,   3,     0,   0,     0, 156,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   300,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_44_loop ),
};

/* nml 72: win_0000 */
const Sint32 pl0b_nml_72[] = {
	CG_FRAME(     6,          0,    0,    0,   298,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   300,     -1,  16,    0,   3,     0,   0,     0, 156,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_72_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   300,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_72_loop ),
};

/* nml 73: win_0000 */
const Sint32 pl0b_nml_73[] = {
	CG_FRAME(     6,          0,    0,    0,   301,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   299,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   300,     -1,  16,    0,   3,     0,   0,     0, 156,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_73_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   300,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_73_loop ),
};

const Sint32 pl0b_nml_45[] = {
	CG_FRAME(     6,          0,    0,    0,   324,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   325,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_45_loop[] = {
	CG_FRAME(     6,          0,    0,    0,   326,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   327,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   328,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   329,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   330,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   331,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   332,     -1,  16,    0,   3,     0,   0,     0, 145,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   333,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   334,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   335,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   336,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   337,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   338,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   339,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   340,     -1,  16,    0,   3,     0,   0,     0, 154,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   341,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_45_loop ),
};

const Sint32 pl0b_nml_46[] = {
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  16,    0,   3,     0,   0,     0,  12,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   407, 0x3008,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407, 0x1023,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   411,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   412, 0x3009,  16,    0,   3,     0,   0,     0,  46,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412, 0x1024,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   302,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   303,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   304,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   305,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   306,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   307,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   308,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   309,     -1,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   310,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   311, 0x1021,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   311, 0x3021,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   313,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   312,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_46_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   313,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_46_loop ),
};

const Sint32 pl0b_nml_47[] = {
	CG_FRAME(     3,          0,    0,    0,   406,     -1,  16,    0,   3,     0,   0,     0,  12,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   407, 0x1021,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407, 0x3008,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   408,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   409,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   411,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   412, 0x1021,  16,    0,   3,     0,   0,     0,  46,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412, 0x3009,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   413,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   414,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   415,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   416,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   417,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   132,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   289,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   290,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   291,     -1,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   292, 0x1021,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   292, 0x3021,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   294,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   294,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_47_loop ),
};

const Sint32 pl0b_nml_48[] = {
	CG_FRAME(     8,          0,    0,    0,   342,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   343,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   344,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   345,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   346,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   347,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   348,     -1,  16,    0,   3,     0,   0,     0, 154,     98,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   349,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   350,     -1,  16,    0,   3,     0,   0,     0, 146,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   351,     -1,  16,    0,   3,     0,   0,     0, 154,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   352,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   353,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   354, 0x3012,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_48_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   355,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_48_loop ),
};

const Sint32 pl0b_nml_49[] = {
	CG_FRAME(     8,          0,    0,    0,   356,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   357,     -1,  16,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_49_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   358,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   359,     -1,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   360,     -1,  16,    0,   3,     0,   0,     0, 147,     98,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   361,     -1,  16,    0,   3,     0,   0,     0, 155,     98,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_49_loop ),
};

/* nml 42: plxx_lost2, pl_here_ck; nml 43: plxx_lost2 */
const Sint32 pl0b_nml_42[] = {
	CG_FRAME(     8,          0,    0,    0,   270,     -1,  16,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   271,     -1,  16,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   272, 0x1333,  16,    0,   3,     0,   0,     0, 168,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   273,     -1,  16,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   274,     -1,  16,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   275,     -1,  16,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_42_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   276,     -1,  16,    0,   3,     0,   0,     0, 160,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_42_loop ),
};

const Sint32 pl0b_unused_00[] = {	/* nothing reaches it */
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   132,     -1,   0,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_00 ),
};

/* nml 39: sp_gauge_up_set */
const Sint32 pl0b_nml_39[] = {
	CG_FRAME(     4,          0,    0,    0,   239,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   240,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   241,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   242,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   243,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
};

const Sint32 pl0b_nml_39_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0, 146,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0, 155,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   244,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   245,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   247,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   246,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_39_loop ),
};

/* nml 40: em_move32, pl_mv0B1 */
const Sint32 pl0b_nml_40[] = {
	CG_FRAME(     4,          0,    0,    0,   248,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_FRAME(     6, FRAME_LOOP,    0,    0,   249,     -1,   1,    0,   3,     0,   0,     0,   0,     88,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_00 ),
};

const Sint32 pl0b_dm_00[] = {
	CG_FRAME(     8,          0,    0,    0,   633,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   634,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    2,   635,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    3,   636,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    4,   637,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    5,   638,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    6,   639,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    7,   640,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    8,   641,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    9,   667,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   10,   668,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   11,   669,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   12,   670,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   13,   652,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   14,   653,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   15,   654,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   16,   655,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   17,   656,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   18,   657,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   19,   658,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   20,   659,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   21,   660,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   22,   661,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   23,   662,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   24,   648,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   25,   649,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   26,   650,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   27,   646,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,   28,   647,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,   29,    -1,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_00 ),
};

const Sint32 pl0b_dm_01[] = {
	CG_FRAME(     2,          0,    0,    0,   633,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   634,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_01_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_01_loop ),
};

const Sint32 pl0b_dm_02[] = {
	CG_FRAME(     2,          0,    0,    0,   634,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   635,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   634,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_02_loop ),
};

/* dm 3: dm_ranbu */
const Sint32 pl0b_dm_03[] = {
	CG_FRAME(     2,          0,    0,    0,   635,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   636,     -1,  19,    0,   3,     0,   0,     0,   0,     40,     0,      3,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   635,     -1,  18,    0,   3,     0,   0,     0,   0,     40,     0,      2,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   634,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      1,    0,     0 ),
};

const Sint32 pl0b_dm_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   633,     -1,  17,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_03_loop ),
};

const Sint32 pl0b_dm_04[] = {
	CG_FRAME(     2,          0,    0,    0,   637,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   637,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_04_loop ),
};

const Sint32 pl0b_dm_05[] = {
	CG_FRAME(     2,          0,    0,    0,   638,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   639,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   638,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   637,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_05_loop ),
};

/* dm 6: dm_air_6_set, dm_ranbu */
const Sint32 pl0b_dm_06[] = {
	CG_FRAME(     2,          0,    0,    0,   639,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   640,     -1,  22,    0,   3,     0,   0,     0,   0,     40,     0,      7,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   639,     -1,  21,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   638,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      5,    0,     0 ),
};

const Sint32 pl0b_dm_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   637,     -1,  20,    0,   3,     0,   0,     0,   0,     40,     0,      4,    0,     0 ),
	CG_NEXT( pl0b_dm_06_loop ),
};

const Sint32 pl0b_dm_07[] = {
	CG_FRAME(     2,          0,    0,    0,   642,     -1,  23,    0,   3,     0,   0,     0,   0,     50,     0,      8,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   642,     -1,  23,    0,   3,     0,   0,     0,   0,     50,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_07_loop ),
};

const Sint32 pl0b_dm_08[] = {
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,      9,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   644,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,     10,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   643,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   642,     -1,  23,    0,   3,     0,   0,     0,   0,     50,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_08_loop ),
};

const Sint32 pl0b_dm_09[] = {
	CG_FRAME(     2,          0,    0,    0,   644,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,     10,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   645,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,     11,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   644,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,     10,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   643,     -1,  24,    0,   3,     0,   0,     0,   0,     50,     0,      9,    0,     0 ),
};

const Sint32 pl0b_dm_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   642,     -1,  23,    0,   3,     0,   0,     0,   0,     50,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_09_loop ),
};

const Sint32 pl0b_dm_34[] = {
	CG_FRAME(     8,          0,    0,    0,   639,     -1,  21,    0,   3,     0,   0,     0,   0,     50,     0,      6,    0,     0 ),
};

const Sint32 pl0b_dm_19[] = {
	CG_FRAME(    16,          0,    0,    0,   653,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     14,    0,     0 ),
};

const Sint32 pl0b_dm_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   654,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     15,    0,     0 ),
	CG_NEXT( pl0b_dm_19_loop ),
};

/* dm 20: pl_dm41 */
const Sint32 pl0b_dm_20[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   657,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      8,    0,     0 ),
	CG_NEXT( pl0b_dm_20 ),
};

/* dm 21: pl_dm42 */
const Sint32 pl0b_dm_21[] = {
	CG_FRAME(    -1,  FRAME_END,    0,    0,   658,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,     12,    0,     0 ),
};

/* dm 22: pl_dm43 */
const Sint32 pl0b_dm_22[] = {
	CG_FRAME(     2,          0,    0,    0,   659,     -1,   8,    0,   3,     0,   0,    -1,   0,     50,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   660,     -1,   8,    0,   3,     0,   0,    -1,   0,     50,     0,     12,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   661,     -1,   8,    0,   3,     0,   0,    -1,   0,     50,     0,     12,    0,     0 ),
};

/* dm 27: catch_out2, pl_dm71, pl_sleep_set */
const Sint32 pl0b_dm_27[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   662,     -1,   8,    0,   3,     0,   0,    -1, 160,     50,     0,     12,    0,     0 ),
	CG_NEXT( pl0b_dm_27 ),
};

const Sint32 pl0b_dm_32[] = {
	CG_FRAME(     8,          0,    0,    0,   641,     -1,   4,    0,   0,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   641,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_32_loop ),
};

const Sint32 pl0b_dm_33[] = {
	CG_FRAME(     8,          0,    0,    0,   639,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,      6,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   667,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     18,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   668,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     19,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   669,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     20,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   670,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     21,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   654,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     15,    0,     0 ),
};

const Sint32 pl0b_dm_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   655,     -1,   4,    0,   3,     0,   0,     0,   0,     40,     0,     16,    0,     0 ),
	CG_NEXT( pl0b_dm_33_loop ),
};

/* nml 52: pl_ukemi_set; nml 53: pl_ukemi_set; dm 43: pl_dm10 */
const Sint32 pl0b_nml_52[] = {
	CG_FRAME(     2,          0,    0,    0,   198,     -1,   1,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   256,     -1,   1,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   257,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   258,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   137,     -1,   1,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

/* dm 44: pl_dm10 */
const Sint32 pl0b_dm_44[] = {
	CG_FRAME(     2,          0,    0,    0,   203,     -1,   2,    0,   0,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   260,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    18,          0,    0,    0,   259,     -1,   2,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   260,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   261,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    -1,  FRAME_END,    0,    0,   144,     -1,   2,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_45[] = {
	CG_FRAME(     2,          0,    0,    0,   369,     -1,   3,    0,   5,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_45_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   370,     -1,   3,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   371,     -1,   3,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_45_loop ),
};

const Sint32 pl0b_dm_23[] = {
	CG_FRAME(     4,          0,    0,    0,   649,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   648,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   650,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_23_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   651,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_23_loop ),
};

/* dm 36: dm_vec0, dm_vec1, dm_vec2, dm_vec3, dm_vec4 */
const Sint32 pl0b_dm_36[] = {
	CG_FRAME(     8,          0,    0,    0,   652,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     13,    0,     0 ),
};

const Sint32 pl0b_dm_37[] = {
	CG_FRAME(     8,          0,    0,    0,   653,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     14,    0,     0 ),
};

const Sint32 pl0b_dm_39[] = {
	CG_FRAME(     8,          0,    0,    0,   654,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     15,    0,     0 ),
};

const Sint32 pl0b_dm_41[] = {
	CG_FRAME(     8,          0,    0,    0,   655,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     16,    0,     0 ),
};

const Sint32 pl0b_dm_42[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   656,     -1,   4,    0,   3,     0,   0,     0,   0,     50,     0,     17,    0,     0 ),
	CG_NEXT( pl0b_dm_42 ),
};

const Sint32 pl0b_dm_46[] = {
	CG_FRAME(    12,          0,    0,    0,   646,     -1,   8,    0,   3,     0,   0,    -1,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(    12, FRAME_LOOP,    0,    0,   647,     -1,   8,    0,   3,     0,   0,    -1,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_27 ),
};

const Sint32 pl0b_dm_24[] = {
	CG_FRAME(     8,          0,    0,    0,   653,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   180,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   181,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   182,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   183,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_24_loop[] = {
	CG_FRAME(     5,          0,    0,    0,   184,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    0,   185,     -1,   7,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_24_loop ),
};

/* dm 26: pl_dm45 */
const Sint32 pl0b_dm_26[] = {
	CG_FRAME(     8,          0,    0,    0,   663,     -1,   1,    0,   3,     0,   0,     0, 147,     50,     0,      0,    0,     0 ),
	CG_FRAME(    12,          0,    0,    0,   664,     -1,   1,    0,   3,     0,   0,     0, 155,     50,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   665,     -1,   1,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(    10, FRAME_LOOP,    0,    0,   666,     -1,   1,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_26 ),
};

/* dm 25: pl_dm44, pl_dm52, pl_dm71 */
const Sint32 pl0b_dm_25[] = {
	CG_FRAME(     5,          0,    0,    0,   192,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   193,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   194,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   140,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_25_loop ),
};

/* dm 47: dm_kuzure */
const Sint32 pl0b_dm_47[] = {
	CG_FRAME(     2,          0,    0,    0,   633,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   671,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   672,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673, 0x1340,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   674,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   675,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   676,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   677,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   678,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   679,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   661,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   662,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   192,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   193,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   194,     -1,   6,    0,   3,     0,   0,     0, 160,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   140,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_47_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   6,    0,   3,     0,   0,     0,   0,     50,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_47_loop ),
};

/* dm 48: pl_dm01 */
const Sint32 pl0b_dm_48[] = {
	CG_FRAME(     2,          0,    0,    0,   633,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   671,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   672,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   673, 0x1340,   6,    0,   3,     0,   0,     0, 168,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   674,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   675,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   676,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   677,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   678,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   679,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660, 0x1333,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   659,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   660,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   661,     -1,   6,    0,   3,     0,   0,     0,   0,     40,     0,      0,    0,     0 ),
};

const Sint32 pl0b_dm_48_loop[] = {
	CG_FRAME(    22, FRAME_LOOP,    0,    0,   662,     -1,   6,    0,   3,     0,   0,     0, 160,     40,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_dm_48_loop ),
};

const Sint32 pl0b_atck_00[] = {
	CG_FRAME(     2,          0,    0,    0,   395, 0x1120,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   396,     -1,  27,    7,   4,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   397,     -1,  27,    7,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_00_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   398,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_00_loop ),
};

const Sint32 pl0b_atck_29[] = {
	CG_FRAME(     3,          0,    0,    0,   489,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   490, 0x1120,  78,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   491,     -1,  79,   11,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   492,     -1,  79,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   490,     -1,  78,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   493,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_29_loop ),
};

const Sint32 pl0b_atck_30[] = {
	CG_FRAME(     3,          0,    0,    0,   395,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524, 0x1120,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   525,     -1,  28,    8,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   526,     -1,  28,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_30_loop ),
};

const Sint32 pl0b_atck_02[] = {
	CG_FRAME(     1,          0,    0,    1,   399,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   400, 0x1221,  29,    0,   0,     0,   0,     0, 111,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   401,     -1,  30,    9,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   402,     -1,  31,   10,   0,     0,   0,     0,   9,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   403,     -1,  32,  133,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   404,     -1,  32,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   405,     -1,  31,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   527,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_02_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_02_loop ),
};

const Sint32 pl0b_atck_03[] = {
	CG_FRAME(     4,          0,    0,    0,   423,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   524, 0x1221,  80,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   424,     -1,  81,   14,   4,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   425,     -1,  81,   14,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   426,     -1,  81,   14,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   526,     -1,  82,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   527,     -1,  80,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_03_loop ),
};

const Sint32 pl0b_atck_04[] = {
	CG_FRAME(     1,          0,    0,    0,   406,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   407, 0x1123,   1,    0,   0,     0,   0,     0,   9,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   408,     -1,  33,   12,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   409,     -1,  33,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_04_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_04_loop ),
};

const Sint32 pl0b_atck_20[] = {
	CG_FRAME(     2,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   495, 0x1224,  83,    0,   0,     0,   0,     0,  44,    146,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   496,     -1,  84,  107,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   497,     -1,  84,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   498,     -1,  83,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_20_loop ),
};

const Sint32 pl0b_atck_06[] = {
	CG_FRAME(     2,          0,    0,    0,   411,     -1,  34,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   412, 0x1224,  35,    0,   0,     0,   0,     0, 111,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  36,   40,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   413,     -1,  36,   13,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   414,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   415,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   416,     -1,  35,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  34,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_06_loop ),
};

const Sint32 pl0b_atck_07[] = {
	CG_FRAME(     4,          0,    0,    0,   433,     -1,  37,    0,   0,     0,   0,     0,   9,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   434, 0x1224,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   435,     -1,  39,   15,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   436,     -1,  39,   15,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   437,     -1,  39,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  40,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  37,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_07_loop ),
};

const Sint32 pl0b_atck_08[] = {
	CG_FRAME(     3,          0,    0,    0,   439, 0x1120,   2,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   440,     -1,  41,   16,   4,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   441,     -1,  41,   16,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   442,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_08_loop ),
};

const Sint32 pl0b_atck_26[] = {
	CG_FRAME(     1,          0,    0,    0,   501,     -1,   2,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   502,     -1,  42,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   503, 0x1221,  43,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   504,     -1,  44,   18,   0,     0,   0,     0, 126,    170,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   505,     -1,  45,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   506,     -1,  46,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   507,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_26_loop ),
};

const Sint32 pl0b_atck_09[] = {
	CG_FRAME(     3,          0,    0,    0,   443, 0x1221,   2,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   444,     -1,  85,   19,   0,     0,   0,     0, 107,    170,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   445,     -1,  47,   20,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   446,     -1,  47,   20,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   447,     -1,  47,   20,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   448,     -1,  47,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   444,     -1,  85,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   507,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_09_loop ),
};

const Sint32 pl0b_atck_10[] = {
	CG_FRAME(     3,          0,    0,    0,   449, 0x1123,  48,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,   -1,   450,     -1,  49,   21,   0,     0,   0,     0, 123,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   449,     -1,  49,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   191,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,   -1,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_10_loop ),
};

const Sint32 pl0b_atck_43[] = {
	CG_FRAME(     4,          0,    0,    0,   508, 0x1123,  51,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509,     -1,  52,   22,   0,     0,   0,     0,   1,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   510,     -1,  52,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   511,     -1,  52,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   508,     -1,  51,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_43_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_43_loop ),
};

const Sint32 pl0b_atck_11[] = {
	CG_FRAME(     3,          0,    0,    0,   451,     -1,  53,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452, 0x1224,  54,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  55,   23,   0,     0,   0,     0, 208,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   454,     -1,  55,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   455,     -1,  54,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   457,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_11_loop ),
};

/* atck 12: pl0b_jatck_set; atck 16: pl0b_jatck_set */
const Sint32 pl0b_atck_12[] = {
	CG_FRAME(     3,          0,    0,    0,   458, 0x1120,  86,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   459,     -1,  56,   24,   4,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  56,   24,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  56,   24,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  56,   24,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   461,     -1,  56,   24,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,  56,   24,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   458,     -1,  56,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* atck 24: pl0b_jatck_set; atck 25: pl0b_jatck_set */
const Sint32 pl0b_atck_24[] = {
	CG_FRAME(     3,          0,    0,    0,   514, 0x1221,  86,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   515,     -1,  57,   25,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   516,     -1,  57,   25,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   517,     -1,  57,   25,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   518,     -1,  57,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   514,     -1,  86,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  86,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* atck 13: pl0b_jatck_set; atck 17: pl0b_jatck_set */
const Sint32 pl0b_atck_13[] = {
	CG_FRAME(     3,          0,    0,    0,   462,     -1,  86,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463, 0x1221,  86,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  58,   27,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   466,     -1,  58,   27,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   465,     -1,  58,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   467,     -1,  58,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* atck 14: pl0b_jatck_set; atck 18: pl0b_jatck_set */
const Sint32 pl0b_atck_14[] = {
	CG_FRAME(     4,          0,    0,    0,   469, 0x1123,  86,    0,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   470,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   471,     -1,  59,   28,   0,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   470,     -1,  59,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   469,     -1,  59,    0,   3,     0,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* atck 15: pl0b_jatck_set; atck 19: pl0b_jatck_set */
const Sint32 pl0b_atck_15[] = {
	CG_FRAME(     5,          0,    0,    0,   519,     -1,  86,    0,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   520, 0x1224,  60,   30,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   521,     -1,  60,   30,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   522,     -1,  60,   30,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   523,     -1,  60,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   519,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   163,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* atck 22: pl0b_jatck_set; atck 23: pl0b_jatck_set */
const Sint32 pl0b_atck_22[] = {
	CG_FRAME(     2,          0,    0,    0,   478,     -1,  86,    0,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   473,     -1,  61,    0,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   474, 0x1224,  61,    0,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   475,     -1,  62,   32,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   476,     -1,  62,   32,   0,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   477,     -1,  62,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   478,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   163,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,    10,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_unused_01[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   165,     -1,  86,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   166,     -1,  86,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

/* nml 54: pl_move20 */
const Sint32 pl0b_nml_54[] = {
	CG_FRAME(     1,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     1,  FRAME_END,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
};

/* nml 55: pl_move20; nml 58: pl_nage_on; nml 59: pl_nage_on */
const Sint32 pl0b_nml_55[] = {
	CG_FRAME(     2,          0,    0,    0,   227,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   228,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
};

/* nml 56: pl_move21; nml 57: pl_move21 */
const Sint32 pl0b_nml_56[] = {
	CG_FRAME(     3,          0,    0,    0,   229,     -1,  77,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   230,     -1,  77,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   231,     -1,  77,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   232,     -1,  77,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    0,   232,     -1,  77,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_46[] = {
	CG_FRAME(     2,          0,    0,    0,   233,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   234,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     2,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   235,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   236,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   237,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   238,     -1,  87,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_51 ),
};

/* own 2: pl0b_nage00 */
const Sint32 pl0b_own_02[] = {
	CG_FRAME(    15,          0,    1,    0,   603,     -1,   0,    0,   3,     0,   0,     0,  21,    218,     2,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   604,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   605,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   606,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     3,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   607,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     3,      0,    0,     0 ),
};

const Sint32 pl0b_own_02_loop[] = {
	CG_FRAME(     8,          0,    1,    0,   608,     -1,   0,    0,   3,     0,   0,     0, 145,    218,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    1,   609, 0x300c,   0,    0,   3,     0,   0,     0, 151,    218,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   608,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   609,     -1,   0,    0,   3,     0,   0,     0, 145,    218,     4,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   610,     -1,   0,    0,   3,     0,   0,     0, 151,    218,     3,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    1,    0,   607,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     3,      0,    0,     0 ),
	CG_NEXT( pl0b_own_02_loop ),
};

/* own 3: pl0b_nage01 */
const Sint32 pl0b_own_03[] = {
	CG_FRAME(     8,          0,    1,    0,   611,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   612,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     5,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   613,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     5,      0,    0,     0 ),
};

const Sint32 pl0b_own_03_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    1,    0,   613,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     5,      0,    0,     0 ),
	CG_NEXT( pl0b_own_03_loop ),
};

/* own 4: pl0b_nage02 */
const Sint32 pl0b_own_04[] = {
	CG_FRAME(     8,          0,    0,    0,   614,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     6,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   615, 0x3011,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_04_loop[] = {
	CG_FRAME(     2,          0,    0,    0,   615,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,   614,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_04_loop ),
};

/* own 5: pl0b_nage04 */
const Sint32 pl0b_own_05[] = {
	CG_FRAME(     8,          0,    0,    0,   616,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   617,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   618,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_05_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   618,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_05_loop ),
};

/* own 6: pl0b_nage10 */
const Sint32 pl0b_own_06[] = {
	CG_FRAME(     3,          0,    1,    0,   619,     -1,   0,    0,   3,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   620,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    1,    0,   621,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    1,    0,   622,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    1,    0,   623,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     1,      0,    0,     0 ),
	CG_FRAME(     2,          0,    1,    1,   623, 0x300d,   0,    0,   3,     0,   0,     0,   0,    218,     1,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    1,   623,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     1,      0,    0,     0 ),
};

const Sint32 pl0b_own_06_loop[] = {
	CG_FRAME(     8,          0,    0,    0,   624,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   623,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_06_loop ),
};

/* own 7: pl0b_nage12 */
const Sint32 pl0b_own_07[] = {
	CG_FRAME(     4,          0,    0,    0,   625,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   626,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   627,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   628,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   628,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_07_loop ),
};

/* own 8: pl0b_nage13 */
const Sint32 pl0b_own_08[] = {
	CG_FRAME(     4,          0,    0,    0,   629,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   630,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   631,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   632,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   187,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   188,     -1,   0,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_08_loop ),
};

const Sint32 pl0b_atck_21[] = {
	CG_FRAME(     4,          0,    0,    0,   479,     -1,   1,    0,   0,     0,   0,     0,   9,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   480,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   481,     -1,  63,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    1,   482, 0x1224,  63,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   483,     -1,  64,   42,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   484,     -1,  65,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   485,     -1,  66,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   486,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   487,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   488,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   188,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_atck_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_21_loop ),
};

const Sint32 pl0b_unused_02[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   3,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    1,    0,   460,     -1,   3,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   460,     -1,   3,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   461,     -1,   3,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	0x000041e0,
};

const Sint32 pl0b_unused_03[] = {	/* nothing reaches it */
	CG_FRAME(     4,          0,    0,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    1,    0,   289,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   290,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   291,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   292,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   293,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   294,     -1,   1,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	0x00004284,
};

/* own 10: pl0b_sp10 (10 + atck_level) */
const Sint32 pl0b_own_10[] = {
	CG_FRAME(     1,          0,    0,   -1,   529, 0x133a,   1,    0,   2,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   530, 0x301a,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   531,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   532,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   44,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   534, 0x1021,  90,   45,   2,     0,   0,     0,   1,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  91,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_10_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_10_loop ),
};

const Sint32 pl0b_unused_04[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,   -1,   529, 0x133a,   1,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   529, 0x301a,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   531,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  94,   46,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   533,     -1,  89,   47,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   534, 0x1021,  90,   48,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   534,     -1,  90,   49,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  91,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	0x00004480,
};

const Sint32 pl0b_own_11[] = {
	CG_FRAME(     2,          0,    0,   -1,   529, 0x133a,   1,    0,   2,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   529, 0x301a,   1,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   531,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  94,   50,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  94,   51,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   52,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   53,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   534, 0x1021,  90,   54,   2,     0,   0,     0,   1,    218,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   534,     -1,  90,   55,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,  91,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_11_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_11_loop ),
};

/* own 13: pl0b_sp12 */
const Sint32 pl0b_own_13[] = {
	CG_FRAME(     8,          0,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_13_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_13_loop ),
};

/* own 74: pl0b_sp90 (74 + atck_level) */
const Sint32 pl0b_own_74[] = {
	CG_FRAME(     1,          0,    0,   -1,   574, 0x133c,   1,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   575, 0x300b,  95,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   576,     -1,  95,    0,   2,     0,   0,     0,  21,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,   -1,   577, 0x1021,  95,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   578,     -1,  96,  123,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   579,     -1,  97,  124,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   583,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   584,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_74_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_74_loop ),
};

const Sint32 pl0b_own_75[] = {
	CG_FRAME(     2,          0,    0,   -1,   574, 0x133c,   1,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   588, 0x300b,  95,    0,   2,     0,   0,     0,  21,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   589,     -1,  95,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   590,     -1,  95,    0,   2,     0,   0,     0,  21,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   591,     -1,  95,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   592,     -1, 100,  125,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   593,     -1, 100,  125,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   575,     -1, 100,  126,   2,     0,   0,     0,  21,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   577,     -1,  96,  127,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   578,     -1,  96,  128,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   579, 0x1021,  97,  129,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   580,     -1,  97,  130,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   581,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   582,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   583,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   584,     -1,  97,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   585,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_75_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   586,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_75_loop ),
};

/* own 14: pl0b_sp00, pl0b_spa0 */
const Sint32 pl0b_own_14[] = {
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_15[] = {
	CG_FRAME(     5,          0,    0,    1,   542,     -1,  93,    0,   1,     0,   0,     0, 147,    218,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   543,     -1,  93,    0,   1,     0,   0,     0, 156,    218,     0,      0,    2,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_15 ),
};

const Sint32 pl0b_own_16[] = {
	CG_FRAME(     5,          0,    0,    1,   542,     -1,  93,    0,   1,     0,   0,     0, 147,    218,     0,      0,    4,     0 ),
	CG_FRAME(     5,          0,    0,    1,   543,     -1,  93,    0,   1,     0,   0,     0, 156,    218,     0,      0,    5,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    6,     0 ),
	CG_NEXT( pl0b_own_16 ),
};

const Sint32 pl0b_own_17[] = {
	CG_FRAME(     5,          0,    0,    0,   542,     -1,  93,    0,   1,     0,   0,     0, 147,    218,     0,      0,    7,     0 ),
	CG_FRAME(     5,          0,    0,    0,   543,     -1,  93,    0,   1,     0,   0,     0, 156,    218,     0,      0,    8,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    2,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    9,     0 ),
	CG_NEXT( pl0b_own_17 ),
};

/* own 18: pl0b_sp01 (18 + atck_level) */
const Sint32 pl0b_own_18[] = {
	CG_FRAME(     3,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    218,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   546, 0x3018,  67,    0,   1,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_18_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_18_loop ),
};

const Sint32 pl0b_own_19[] = {
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    218,     0,      0,   11,     0 ),
	CG_FRAME(     1,          0,    0,    0,   546, 0x3018,  67,    0,   1,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_19_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_19_loop ),
};

const Sint32 pl0b_own_20[] = {
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    218,     0,      0,   12,     0 ),
	CG_FRAME(     1,          0,    0,    0,   546, 0x3018,  67,    0,   1,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_20_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_20_loop ),
};

const Sint32 pl0b_own_53[] = {
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   542,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   543,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    2,     0 ),
	CG_FRAME(     5,          0,    0,    1,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    2,     0 ),
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 119,    218,     0,      0,   12,     0 ),
	CG_FRAME(     3,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_53_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_53_loop ),
};

/* own 55: pl0b_spc0 (55 + atck_level) */
const Sint32 pl0b_own_55[] = {
	CG_FRAME(     4,          0,    0,    0,   478,     -1,  86,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473, 0x3009,  61,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474, 0x1024,  61,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_55_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   475,     -1,  62,  117,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   476,     -1,  62,  117,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_55_loop ),
};

const Sint32 pl0b_own_56[] = {
	CG_FRAME(     4,          0,    0,    0,   478,     -1,  86,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   473, 0x3009,  61,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   474, 0x1024,  61,    0,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_56_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   475,     -1,  62,  118,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    1,   476,     -1,  62,  118,   0,    16,   0,     0,   0,    194,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_56_loop ),
};

/* own 76: pl0b_sp81 */
const Sint32 pl0b_own_76[] = {
	CG_FRAME(     6,          0,    0,    0,   180,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   181,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   182,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   183,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_76_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   184,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   185,     -1,   3,    0,   0,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_76_loop ),
};

/* own 77: pl0b_spc1 */
const Sint32 pl0b_own_77[] = {
	CG_FRAME(     1,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   191,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   141,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

/* own 78: pl0b_spc1 */
const Sint32 pl0b_own_78[] = {
	CG_FRAME(     2,          0,    0,    0,   141,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,   191,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
	CG_FRAME(     2,  FRAME_END,    0,    2,   191,     -1,   2,    0,   3,     0,   0,     0,   0,     98,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_57[] = {
	CG_FRAME(     2,          0,    0,   -1,   529, 0x301a,   1,    0,   2,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   530,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   531,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   532,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   44,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   534, 0x1021,  90,   45,   2,     0,   0,     0,   1,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  91,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_57_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_57_loop ),
};

const Sint32 pl0b_own_58[] = {
	CG_FRAME(     2,          0,    0,   -1,   529, 0x301a,   1,    0,   2,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   530,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   531,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  88,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  94,   50,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,   -1,   532,     -1,  94,   51,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   52,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   533,     -1,  89,   53,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   534, 0x1021,  90,   54,   2,     0,   0,     0,   1,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,  90,   55,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,  91,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   539,     -1,  92,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_58_loop[] = {
	CG_FRAME(     8, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_58_loop ),
};

const Sint32 pl0b_own_79[] = {
	CG_FRAME(     1,          0,    0,    0,   541,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_79_loop[] = {
	CG_FRAME(     1,          0,    0,    1,   542,     -1,  93,    0,   1,     0,   0,     0, 147,    218,     0,      0,    1,     0 ),
	CG_FRAME(     1,          0,    0,    1,   543,     -1,  93,    0,   1,     0,   0,     0, 156,    218,     0,      0,    2,     0 ),
	CG_FRAME(     1, FRAME_LOOP,    0,    1,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_79_loop ),
};

const Sint32 pl0b_own_80[] = {
	CG_FRAME(     4,          0,    0,    0,   541,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_80_loop[] = {
	CG_FRAME(     5,          0,    0,    1,   542,     -1,  93,    0,   1,     0,   0,     0, 147,    218,     0,      0,    1,     0 ),
	CG_FRAME(     5,          0,    0,    1,   543,     -1,  93,    0,   1,     0,   0,     0, 156,    218,     0,      0,    2,     0 ),
	CG_FRAME(     5, FRAME_LOOP,    0,    1,   544,     -1,  93,    0,   1,     0,   0,     0,   0,    218,     0,      0,    3,     0 ),
	CG_NEXT( pl0b_own_80_loop ),
};

/* own 60: pl0b_spa1 (60 + atck_level) */
const Sint32 pl0b_own_60[] = {
	CG_FRAME(     1,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    218,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   546, 0x300a,  67,    0,  11,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_60_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_60_loop ),
};

/* own 63: pl0b_spa3 (63 + atck_level) */
const Sint32 pl0b_own_63[] = {
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_63_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_63_loop ),
};

const Sint32 pl0b_own_61[] = {
	CG_FRAME(     6,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    218,     0,      0,   10,     0 ),
	CG_FRAME(     1,          0,    0,    0,   546, 0x300a,  67,    0,  11,     0,   0,     0,  13,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_61_loop[] = {
	CG_FRAME(     3,          0,    0,    1,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   548,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_61_loop ),
};

const Sint32 pl0b_own_64[] = {
	CG_FRAME(     5,          0,    0,    0,   549,     -1,  67,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_64_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_64_loop ),
};

/* own 66: pl0b_spb0 (66 + atck_level) */
const Sint32 pl0b_own_66[] = {
	CG_FRAME(     4,          0,    0,    0,   508, 0x1224,  51,    0,   0,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   509, 0x300c,  52,  122,   0,     0,   0,     0,   1,    170,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   510,     -1,  52,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   511,     -1,  52,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   508,     -1,  51,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   512,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   513,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_66_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    1,   141,     -1,   2,    0,   3,     0,   0,     0,   0,    170,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_66_loop ),
};

const Sint32 pl0b_own_67[] = {
	CG_FRAME(     2,          0,    0,    0,   500, 0x300c,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   494,     -1,   1,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   495,     -1,  83,    0,   0,     0,   0,     0,  40,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   496, 0x1224,  84,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   496,     -1,  84,  119,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   497,     -1,  84,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   498,     -1,  83,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   499,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   500,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_67_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_67_loop ),
};

const Sint32 pl0b_own_25[] = {
	CG_FRAME(     4,          0,    0,    0,   195,     -1,  16,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    1,   196,     -1,  16,    0,   0,     0,   0,     0, 107,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_25_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    2,   196,     -1,  16,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_25_loop ),
};

const Sint32 pl0b_own_26[] = {
	CG_FRAME(     4,          0,    0,    0,   602,     -1,   1,    0,   2,     0,   0,     0,  17,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   532,     -1,   1,    0,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533,     -1,   1,   65,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   534,     -1,   1,   66,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   534,     -1,   1,   67,   2,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_26_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   539,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_26_loop ),
};

const Sint32 pl0b_own_27[] = {
	CG_FRAME(     4,          0,    0,    0,   140,     -1,   2,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   451,     -1,  53,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   452,     -1,  54,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   453,     -1,  55,   68,   0,     0,   0,     0, 208,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   454,     -1,  55,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   455,     -1,  54,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   456,     -1,   2,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   457,     -1,   2,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   140,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_27_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_27_loop ),
};

/* own 21: pl0b_sp20 (21 + atck_level) */
const Sint32 pl0b_own_21[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x3019,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   553,     -1,   1,    0,   0,     0,   0,     0,   9,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   56,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_21_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  69,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_21_loop ),
};

const Sint32 pl0b_unused_05[] = {	/* nothing reaches it */
	CG_FRAME(     2,          0,    0,    0,   139, 0x3019,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  69,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   57,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  69,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   59,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  69,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	0x0000596c,
};

const Sint32 pl0b_own_22[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x3019,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   553,     -1,   1,    0,   0,     0,   0,     0,   9,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   60,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   62,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,   64,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_22_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  69,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_22_loop ),
};

/* own 72: pl0b_sp20 (72 + atck_level) */
const Sint32 pl0b_own_72[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x3019,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  113,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_72_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  69,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_72_loop ),
};

const Sint32 pl0b_own_73[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x3019,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   550,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   551,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   552,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   553,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  114,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  115,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  116,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_73_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   556,     -1,  69,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_73_loop ),
};

/* own 81: pl0b_sp22 */
const Sint32 pl0b_own_81[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     7,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_81_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_81_loop ),
};

/* own 24: pl0b_sp22, pl0b_sp41 */
const Sint32 pl0b_own_24[] = {
	CG_FRAME(     8,          0,    0,    0,   410,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   195,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_24_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_24_loop ),
};

/* own 28: pl0b_sp50 */
const Sint32 pl0b_own_28[] = {
	CG_FRAME(     4,          0,    0,    0,   541, 0x301e,  16,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_28_loop[] = {
	CG_FRAME(     4,          0,    0,    1,   542,     -1,  16,    0,   1,     0,   0,     0, 147,    242,     0,      0,   13,     0 ),
	CG_FRAME(     4,          0,    0,    0,   543,     -1,  16,    0,   1,     0,   0,     0, 156,    242,     0,      0,   14,     0 ),
	CG_FRAME(     4, FRAME_LOOP,    0,    0,   544,     -1,  16,    0,   1,     0,   0,     0,   0,    242,     0,      0,   15,     0 ),
	CG_NEXT( pl0b_own_28_loop ),
};

/* own 29: pl0b_sp52 */
const Sint32 pl0b_own_29[] = {
	CG_FRAME(     4,          0,    0,    0,   545,     -1,  72,    0,   1,     0,   0,     0, 115,    242,     0,      0,   16,     0 ),
	CG_FRAME(     4,          0,    0,    1,   546, 0x301f,  71,    0,   1,     0,   0,     0,  13,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547, 0x3029,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   546,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   547,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   548,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   549,     -1,  71,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   527,     -1,   1,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_29_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   528,     -1,   1,    0,   1,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_29_loop ),
};

/* own 30: pl0b_sp60 (30 + atck_level) */
const Sint32 pl0b_own_30[] = {
	CG_FRAME(     3,          0,    0,    0,   529,     -1,  16,    0,   2,     0,   0,     0,  13,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   529, 0x3020,  16,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   530, 0x133c,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x133c,   1,   69,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x1024,   1,   69,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,   70,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   602,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   532, 0x3021,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   533, 0x1024,   1,   71,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    1,   533, 0x133c,   1,   71,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    16,          0,    0,    0,   534,     -1,   1,   72,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   539,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    1,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_30_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_30_loop ),
};

const Sint32 pl0b_own_31[] = {
	CG_FRAME(     3,          0,    0,    0,   529,     -1,  16,    0,   2,     0,   0,     0,  13,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   529, 0x3020,  16,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   530, 0x133c,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   531,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   532,     -1,   1,   73,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x1024,   1,   74,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   533, 0x133c,   1,   74,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,   75,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   602,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   532, 0x3021,   1,   76,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   533, 0x1024,   1,   77,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    20,          0,    0,    0,   534,     -1,   1,   78,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   539,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_31_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_31_loop ),
};

const Sint32 pl0b_own_32[] = {
	CG_FRAME(     3,          0,    0,    0,   529,     -1,  16,    0,   2,     0,   0,     0,  13,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   529, 0x3020,  16,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   530, 0x133c,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   531,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532, 0x133c,   1,  131,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   533, 0x1024,   1,   79,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,   80,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    2,   602,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   532, 0x133c,   1,  132,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   533, 0x1024,   1,   81,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   534,     -1,   1,   82,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   539,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   540,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,   -1,   602,     -1,   1,    0,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    1,   532, 0x3021,   1,   83,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    1,   533, 0x1024,   1,   84,   2,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    26,          0,    0,    0,   534,     -1,   1,   85,   2,     0,   0,     0,   1,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   535,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   536,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   537,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   538,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   539,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_32_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   540,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_32_loop ),
};

/* own 33: pl0b_sp70 (33 + atck_level) */
const Sint32 pl0b_own_33[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   86,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   87,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   88,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   89,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433, 0x301d,  37,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435, 0x1021,  39,   90,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   436,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,  39,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   438,     -1,  38,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   410,     -1,  37,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_33_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_33_loop ),
};

const Sint32 pl0b_own_34[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   91,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   92,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   93,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   94,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   95,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433, 0x301d,  37,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435, 0x1021,  39,   96,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   436,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   437,     -1,  39,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  38,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  37,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_34_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_34_loop ),
};

const Sint32 pl0b_own_35[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   97,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   98,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   99,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  100,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  101,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  102,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   433, 0x301d,  37,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   434,     -1,  38,    0,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   435, 0x1021,  39,  103,   0,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   436,     -1,  39,    0,   3,     0,   0,     0,   0,      2,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   437,     -1,  38,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   438,     -1,  38,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   410,     -1,  37,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   528,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_35_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_35_loop ),
};

/* own 69: pl0b_sp70 (69 + atck_level) */
const Sint32 pl0b_own_69[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   86,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597, 0x300f,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   87,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   88,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   89,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,   9,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   412, 0x1024,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,   16,    0,   412, 0x301d,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  36,  112,   0,     0,   0,     0,  48,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  36,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,  35,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  34,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_06_loop ),
};

const Sint32 pl0b_unused_06[] = {	/* nothing reaches it */
	0x00006ffc,
};

const Sint32 pl0b_own_70[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   91,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597, 0x300f,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   92,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   93,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   94,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   95,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,   9,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   412, 0x301d,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   412, 0x1024,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  36,  120,   0,     0,   0,     0,  48,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  36,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,  35,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  34,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_06_loop ),
};

const Sint32 pl0b_unused_07[] = {	/* nothing reaches it */
	0x000072c0,
};

const Sint32 pl0b_own_71[] = {
	CG_FRAME(     4,          0,    0,    0,   550, 0x301c,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(    50,          0,    0,    1,   551,     -1,  25,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   552,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   553,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   594,     -1,   2,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   97,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597, 0x300f,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   98,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,   99,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  100,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  101,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   598,     -1,  74,    0,   0,     0,   0,     0,  21,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   595,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   596, 0x1021,  73,  102,   0,     0,   0,     0, 212,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   597,     -1,  75,    0,   0,     0,   0,     0,   0,    242,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,   594,     -1,   1,    0,   0,     0,   0,     0,   9,    242,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   412, 0x301d,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,   16,    0,   412, 0x1024,  35,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   413,     -1,  36,  121,   0,     0,   0,     0,  48,    146,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   413,     -1,  36,    0,   0,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   413,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   414,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     5,          0,    0,    0,   415,     -1,  36,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   416,     -1,  35,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   417,     -1,  34,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    146,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_atck_06_loop ),
};

const Sint32 pl0b_unused_08[] = {	/* nothing reaches it */
	0x000075d4,
};

/* own 9: pl0b_sp30 */
const Sint32 pl0b_own_09[] = {
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   263, 0x3010,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   264,     -1,   1,   43,   0,     0,   0,     0, 146,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   265,     -1,   1,    0,   0,     0,   0,     0, 154,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   266,     -1,   1,   43,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   267,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,   43,   0,     0,   0,     0, 146,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   1,    0,   0,     0,   0,     0, 154,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   268,     -1,   1,   43,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(    10,          0,    0,    0,   268,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   269,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_09_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   262,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_09_loop ),
};

const Sint32 pl0b_own_36[] = {
	CG_FRAME(     3,          0,    0,    0,   139, 0x301c,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_43[] = {
	CG_FRAME(     1,          0,    0,    1,   462,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,  104,   4,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  58,  104,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

const Sint32 pl0b_own_37[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x301c,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_44[] = {
	CG_FRAME(     1,          0,    0,    1,   462,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,  105,   4,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  58,  105,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

const Sint32 pl0b_own_38[] = {
	CG_FRAME(     2,          0,    0,    0,   139, 0x301c,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   514,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_45[] = {
	CG_FRAME(     1,          0,    0,    1,   462,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   463,     -1,  86,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   464,     -1,  58,  106,   4,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,   465,     -1,  58,  106,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   466,     -1,  58,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   465,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   467,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   164,     -1,  86,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_nml_19_loop ),
};

const Sint32 pl0b_own_40[] = {
	CG_FRAME(     6,          0,    0,    1,   283,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     1,          0,    0,    0,   284,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_40_loop[] = {
	CG_FRAME(     4,          0,    0,    0,   284,     -1,   1,    0,   0,     0,   0,     0,   9,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   285,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_40_loop ),
};

const Sint32 pl0b_own_41[] = {
	CG_FRAME(    14,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_41_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_41_loop ),
};

const Sint32 pl0b_own_42[] = {
	CG_FRAME(     6,          0,    0,    0,   286,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,   287,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     8,          0,    0,    0,   288,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_42_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   132,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_42_loop ),
};

const Sint32 pl0b_own_39[] = {
	CG_FRAME(     8,          0,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     6,          0,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_39_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,   139,     -1,   1,    0,   3,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_39_loop ),
};

/* own 47: pl0b_sp40 */
const Sint32 pl0b_own_47[] = {
	CG_FRAME(     2,          0,    0,    0,   553, 0x300a,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  110,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   558,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   555, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   556,     -1,  69,  111,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   557,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   554,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 pl0b_own_48[] = {
	CG_FRAME(     4,  FRAME_END,    0,    0,   167,     -1,   1,    0,   3,     0,   0,     0,   0,    122,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_49[] = {
	CG_FRAME(     2,          0,    0,    0,   559,     -1,   1,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   560,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
};

const Sint32 pl0b_own_49_loop[] = {
	CG_FRAME(     3,          0,    0,    0,   561, 0x1021,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,  69,  110,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   563,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   564,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_own_49_loop ),
};

const Sint32 pl0b_own_51[] = {
	CG_FRAME(     3,          0,    0,    0,   561,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3,          0,    0,    0,   562,     -1,  70,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_FRAME(     3, FRAME_LOOP,    0,    0,   565,     -1,  68,    0,   0,     0,   0,     0,   0,    218,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_unused_01 ),
};

const Sint32 *const pl0b_ef_tbl[] = {
	pl0b_ef_00, pl0b_ef_00, pl0b_ef_02, pl0b_ef_03, pl0b_ef_04, pl0b_ef_05,
	pl0b_ef_06, pl0b_ef_07, pl0b_ef_08, pl0b_ef_09, pl0b_ef_10, pl0b_ef_11,
	pl0b_ef_12, pl0b_ef_13, pl0b_ef_14, pl0b_ef_15, pl0b_ef_16, pl0b_ef_17,
	pl0b_ef_18, 0,
};

const Sint32 *const pl0b_shot_tbl[] = {
	pl0b_shot_00, pl0b_shot_01, pl0b_shot_02, pl0b_shot_03, pl0b_shot_04, pl0b_shot_05,
	pl0b_shot_06, pl0b_shot_07, pl0b_shot_08, pl0b_shot_06, pl0b_shot_07, pl0b_shot_08,
	pl0b_shot_00, pl0b_shot_01, pl0b_shot_02, pl0b_shot_15, pl0b_shot_16, pl0b_shot_16,
	pl0b_shot_18, pl0b_shot_18, pl0b_shot_18, 0,
};

const Sint32 pl0b_shot_00[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_00_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_00_loop ),
};

const Sint32 pl0b_shot_01[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_01_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_01_loop ),
};

const Sint32 pl0b_shot_02[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_02_loop[] = {
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   3,    6,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_02_loop ),
};

const Sint32 pl0b_shot_15[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_15_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_15_loop ),
};

const Sint32 pl0b_shot_16[] = {
	CG_FRAME(    16,          0,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_16_loop[] = {
	CG_FRAME(     2, FRAME_LOOP,    0,    0,    -1,     -1,   1,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_16_loop ),
};

const Sint32 pl0b_shot_06[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_06_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_06_loop ),
};

const Sint32 pl0b_shot_07[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_07_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_07_loop ),
};

const Sint32 pl0b_shot_08[] = {
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     4,          0,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_08_loop[] = {
	CG_FRAME(    -1, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_08_loop ),
};

const Sint32 pl0b_shot_03[] = {
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_03_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_03_loop ),
};

const Sint32 pl0b_shot_04[] = {
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_04_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_04_loop ),
};

const Sint32 pl0b_shot_05[] = {
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    1,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    3,    -1,     -1,   4,    2,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    2,    -1,     -1,   3,    3,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    1,    -1,     -1,   2,    4,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_FRAME(     2,          0,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_05_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   1,    5,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_05_loop ),
};

const Sint32 pl0b_shot_18[] = {
	CG_FRAME(    16,          0,    0,    3,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
};

const Sint32 pl0b_shot_18_loop[] = {
	CG_FRAME(     4, FRAME_LOOP,    0,    0,    -1,     -1,   0,    0,   0,     0,   0,     0,   0,      0,     0,      0,    0,     0 ),
	CG_NEXT( pl0b_shot_18_loop ),
};

const Sint32 pl0b_ef_00[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    66,     -1 ),
};

const Sint32 pl0b_ef_02[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    67,     -1 ),
};

const Sint32 pl0b_ef_03[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    68,     -1 ),
};

const Sint32 pl0b_ef_04[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    69,     -1 ),
};

const Sint32 pl0b_ef_05[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    70,     -1 ),
};

const Sint32 pl0b_ef_06[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    71,     -1 ),
};

const Sint32 pl0b_ef_07[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    72,     -1 ),
};

const Sint32 pl0b_ef_08[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    73,     -1 ),
};

const Sint32 pl0b_ef_09[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    74,     -1 ),
};

const Sint32 pl0b_ef_10[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    75,     -1 ),
};

const Sint32 pl0b_ef_11[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    76,     -1 ),
};

const Sint32 pl0b_ef_12[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,    77,     -1 ),
};

const Sint32 pl0b_ef_13[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   120,     -1 ),
};

const Sint32 pl0b_ef_14[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   121,     -1 ),
};

const Sint32 pl0b_ef_15[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   122,     -1 ),
};

const Sint32 pl0b_ef_16[] = {
	CG_EF_FRAME(    -1,  FRAME_END,    0,    0,   123,     -1 ),
};

const Sint32 pl0b_ef_17[] = {
	CG_EF_FRAME(     3,          0,    0,    0,   319,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   320,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   321,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   314,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   315,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   316,     -1 ),
	CG_EF_FRAME(     3,          0,    0,    0,   317,     -1 ),
	CG_EF_FRAME(     3, FRAME_LOOP,    0,    0,   318,     -1 ),
	CG_NEXT( pl0b_ef_17 ),
};

const Sint32 pl0b_ef_18[] = {
	CG_EF_FRAME(     8,          0,    0,    0,   322,     -1 ),
	CG_EF_FRAME(     8,  FRAME_END,    0,    0,   323,     -1 ),
};
