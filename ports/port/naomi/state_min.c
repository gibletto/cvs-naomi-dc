/* state_min.c  The variables rollback saves (naomi_state.c), for the arcade version and the
   Dreamcast's. Made by port/tools/mtrace.py names from traces of matches: don't edit by hand */

#include "naomi_state.h"

const char state_min_text[] =
    "sym 1fd218ae 0 4\n"    /* atr_scene.c's scene_frame_cnt */
    "sym 8ee46d2f 0 4\n"    /* atr_scene.c's scene_tmr_now */
    "sym cc6bcdfb 0 4\n"    /* atr_scene.c's scene_tmr_start */
    "sym 1417e4d3 0 4\n"    /* atr_scene.c's scene_usec */
    "sym 7fe22ad1 0 12\n"    /* atr_scene.c's title_ang */
    "sym e7a2106e 0 64\n"    /* atr_scene.c's title_mtx */
    "sym 3520bb63 0 1\n"    /* attract.c's coin_blink */
    "sym 7e7ec098 0 3\n"    /* attract.c's coin_timer */
    "sym 28a9edfe 0 288\n"    /* bg.c's bg_layer */
    "sym a50aec36 0 12\n"    /* bg.c's bg_work */
    "sym a67a78a3 0 4\n"    /* cpu_level.c's lv_hold */
    "sym b03f20f2 0 2\n"    /* cpu_level.c's lv_point */
    "sym 99d7461f 0 2\n"    /* cpu_level.c's nando_timer */
    "sym 80bb0ab6 0 1024\n"    /* disp.c's scene_tile_tbl */
    "sym 7143a40a 0 8\n"    /* emsub1.c's cpu_ret_adrs */
    "sym ea676b98 0 3\n"    /* emsub1.c's em_dmm */
    "sym 6c9a57d8 0 1\n"    /* emsub1.c's em_unused_w */
    "sym 551a91ce 0 4\n"    /* font.c's font_w */
    "sym 6cd907d8 0 4\n"    /* font.c's net_chat_p */
    "sym 6bb4bc8e 0 576\n"    /* grv_ef.c's afterimg_buf */
    "sym ce58eb81 0 16\n"    /* grv_ef.c's pl_bak_ptr */
    "sym e1101bf7 0 1\n"    /* hit.c's atemi_ok_flag */
    "sym 890824c6 0 2\n"    /* hit.c's auto_guard */
    "sym 4e523cc6 0 2\n"    /* hit.c's dm_buff */
    "sym f4f20036 0 2\n"    /* hit.c's dm_buff2 */
    "sym d7bbc6ef 0 1\n"    /* hit.c's dm_calc_flag */
    "sym e7b06548 0 2\n"    /* hit.c's guard_adj */
    "sym 0843c853 0 8\n"    /* hit.c's hit_keeper */
    "sym 173a290d 0 2\n"    /* hit.c's vital_buff0 */
    "sym dcc3a134 0 4\n"    /* hit.c's vital_total */
    "sym 7432d76b 0 1\n"    /* home_menu.c's cursor */
    "sym 669c37a1 0 2\n"    /* home_menu.c's lever */
    "sym 6f4fbefe 0 1\n"    /* home_menu.c's modemax */
    "sym a88e9f6a 0 4\n"    /* home_menu.c's modetbl */
    "sym 1f709cf2 0 2\n"    /* net_work.c's net_exit_flag */
    "sym a92d22aa 0 2\n"    /* o_sub1.c's Krnd0 */
    "sym bda312ad 0 2\n"    /* o_sub1.c's Krnd1 */
    "sym ec8b883e 0 4\n"    /* obj_uv.c's uv_cnt */
    "sym c65411bd 0 4\n"    /* obj_uv.c's uv_num */
    "sym f682c754 0 8\n"    /* pl_act.c's keep_pw */
    "sym cdbc3da9 0 2\n"    /* pl_main.c's catch_em_x */
    "sym 0b0e0c46 0 2\n"    /* pl_main.c's catch_rl */
    "sym f9ae83ba 0 2\n"    /* pl_main.c's catch_x */
    "sym fbe82767 0 2\n"    /* pl_main.c's gp_guard_timer */
    "sym a282c7df 0 2\n"    /* pl_main.c's gp_hp_max */
    "sym 4e313e25 0 4\n"    /* pl_main.c's gp_hp_max_timer */
    "sym 416d023d 0 2\n"    /* pl_main.c's gp_hp_min */
    "sym e781480b 0 4\n"    /* pl_main.c's gp_hp_min_timer */
    "sym bcfccf0d 0 4\n"    /* pl_main.c's gp_jmark_timer */
    "sym 52cde429 0 2\n"    /* pl_main.c's gp_penalty */
    "sym 579ca987 0 4\n"    /* pl_main.c's gp_penalty_timer */
    "sym 1278d60a 0 2\n"    /* pl_main.c's pl_action_flag */
    "sym 1e92eddb 0 2\n"    /* pl_main.c's reversal_unused */
    "sym ea1b31c6 0 2\n"    /* pl_main.c's vital_rec_flag */
    "sym 304d867b 0 4\n"    /* pl_main.c's vital_rec_timer */
    "sym 39bdd70e 0 16\n"    /* s_play.c's appear_pair */
    "sym 2d185877 0 2\n"    /* s_play.c's hurry_flag */
    "sym bc61e6f8 0 2\n"    /* s_play.c's win_limit_timer */
    "sym 81b4cc1a 0 2\n"    /* s_play.c's win_wait_timer */
    "sym cf72b894 0 64\n"    /* sa_ef.c's sa_flash_vtx */
    "sym 8029ad36 0 2\n"    /* scr.c's eye_last_no */
    "sym 765d0b0b 0 4\n"    /* scr.c's eye_move_cnt */
    "sym 2ed023c4 0 1\n"    /* scr.c's eye_move_flag */
    "sym aa0455b1 0 1\n"    /* scr.c's eye_move_no */
    "sym d218ce86 0 36\n"    /* scr.c's eye_now */
    "sym 9ba3198a 0 4\n"    /* scr.c's scr_demo_in_cnt */
    "sym 05fe2235 0 4\n"    /* scr.c's scr_demo_out_cnt */
    "sym aefad744 0 4\n"    /* scr.c's scr_demo_wait_cnt */
    "sym 366e0cc0 0 4\n"    /* scr.c's scr_wait_cnt */
    "sym a7278208 0 2\n"    /* scr.c's target_last_no */
    "sym 50cc16cd 0 4\n"    /* scr.c's target_move_cnt */
    "sym 7d9fbd5a 0 1\n"    /* scr.c's target_move_flag */
    "sym 9a529f17 0 1\n"    /* scr.c's target_move_no */
    "sym 1bc85c58 0 36\n"    /* scr.c's target_now */
    "sym 82b213ae 0 12\n"    /* scr_select.c's sel_head */
    "sym ceeb12b2 0 40\n"    /* scr_select.c's sel_n0 */
    "sym 6d3f1799 0 1\n"    /* sel_join.c's here_cam_no */
    "sym 3213ee71 0 1\n"    /* sel_join.c's here_cam_timer */
    "sym 11c412b7 0 2\n"    /* sel_join.c's here_cnt */
    "sym 472dc418 0 4\n"    /* sel_main.c's ce_sw_now */
    "sym 3fb3c371 0 4\n"    /* sel_main.c's ce_sw_old */
    "sym ada13b7f 0 4\n"    /* sel_main.c's ce_sw_rep */
    "sym 77a9aead 0 4\n"    /* sel_main.c's ce_sw_timer */
    "sym 541b0ba3 0 4\n"    /* sel_main.c's ce_sw_trg */
    "sym 8199ee36 0 4\n"    /* sel_main.c's esel_blink */
    "sym 246c7a7e 0 1\n"    /* sel_main.c's esel_end_flag */
    "sym 6b9c09eb 0 4\n"    /* sel_main.c's esel_ex_way */
    "sym 7e0e4b17 0 8\n"    /* sel_main.c's esel_point_cur */
    "sym b3f7d8f8 0 8\n"    /* sel_main.c's esel_point_left */
    "sym 1bc0e4fd 0 1\n"    /* sel_main.c's esel_speed_end */
    "sym 495c6b02 0 1\n"    /* sel_main.c's esel_stg_end */
    "sym 71bf1598 0 1\n"    /* sel_main.c's esel_stg_no */
    "sym 179da11f 0 6\n"    /* sel_obj.c's sel_card_pts */
    "sym e50e8f4a 0 2\n"    /* sel_obj.c's sel_card_step */
    "sym f7926dca 0 32\n"    /* sel_order.c's sel_order_no */
    "sym 321b5d73 0 32\n"    /* sel_order.c's sel_team_no */
    "sym 313357a2 0 2\n"    /* select.c's back_alpha */
    "sym e2f48016 0 2\n"    /* select.c's back_kind */
    "sym 03a1f538 0 2\n"    /* select.c's rt_cur_tbl */
    "sym 709cdd5e 0 4\n"    /* select.c's sel_end_bit */
    "sym 98131fd1 0 16\n"    /* select.c's sel_list_cnt */
    "sym 5a79d7c9 0 1\n"    /* select.c's sel_panel_on */
    "sym e8ae749a 0 1\n"    /* select.c's sel_side_on */
    "sym f21b5af6 0 4\n"    /* select.c's sel_timer */
    "sym 7828f925 0 4\n"    /* select.c's sel_unused */
    "sym 3d28ed09 0 70\n"    /* select.c's sel_use_tbl */
    "sym 01283e76 0 2\n"    /* select.c's sel_wait */
    "sym a2fc90f2 0 160\n"    /* sound.c's pack_w */
    "sym eda737d6 0 4\n"    /* sound.c's s3l_max */
    "sym 34010a90 0 7\n"    /* sound.c's s3l_now */
    "sym d3ec2409 0 16\n"    /* sound.c's s3l_spd */
    "sym 999b376d 0 16\n"    /* sound.c's s3l_vol */
    "sym 4af3ae4e 0 1\n"    /* sound.c's snd_lock */
    "sym d35a2f36 0 3\n"    /* sound.c's song_idx */
    "sym e2c6afad 0 4\n"    /* sound.c's song_p */
    "sym e4faf3ce 0 1\n"    /* sound.c's song_port */
    "sym 3d723c91 0 4\n"    /* sound.c's song_start */
    "sym 5079eb50 0 4\n"    /* sound.c's song_time */
    "sym b59d89b0 0 4\n"    /* sound.c's stereo_flag */
    "sym 643a50c2 0 4\n"    /* sprite.c's spr_attr */
    "sym 932f4ffc 0 4\n"    /* sprite.c's spr_frame_cnt */
    "sym 061b00c8 0 4\n"    /* sprite.c's spr_list_type */
    "sym 9a3e5e00 0 4\n"    /* sprite.c's spr_pulse */
    "sym ea5e71e5 0 3072\n"    /* sprite.c's tile_buff */
    "sym c58d53f1 0 4\n"    /* sprite.c's tile_cnt */
    "sym 3d9d3708 0 4\n"    /* sprite.c's tile_disp_top */
    "sym 637439c4 0 4\n"    /* sprite.c's tile_load_top */
    "sym 310a860a 0 4\n"    /* sprite.c's tile_p */
    "sym e476bd61 0 64\n"    /* st00_fade.c's st00_fade_vtx */
    "sym 3eab4fd1 0 128\n"    /* st01_00.c's st01_00_vtx */
    "sym c6107559 0 128\n"    /* st03_00.c's st03_00_vtx */
    "sym 118cbf90 0 4\n"    /* st03_04.c's st03_04_dir */
    "sym 470dc7f9 0 112\n"    /* st05_03.c's st05_03_vtx0 */
    "sym 31fa0736 0 112\n"    /* st05_03.c's st05_03_vtx1 */
    "sym 814a7d67 0 112\n"    /* st05_03.c's st05_03_vtx2 */
    "sym 5b83b7fc 0 112\n"    /* st05_03.c's st05_03_vtx3 */
    "sym 2ad4f7ad 0 112\n"    /* st05_03.c's st05_03_vtx4 */
    "sym 165f07aa 0 112\n"    /* st05_03.c's st05_03_vtx5 */
    "sym c5b014fb 0 112\n"    /* st05_03.c's st05_03_vtx6 */
    "sym 9fe94f90 0 112\n"    /* st05_03.c's st05_03_vtx7 */
    "sym 3e436251 0 112\n"    /* st05_03.c's st05_03_vtx8 */
    "sym a891074e 0 112\n"    /* st05_03.c's st05_03_vtx9 */
    "sym ede9c199 0 168\n"    /* st08_00.c's st08_00_vtx */
    "sym 8f10d018 0 64\n"    /* st10_demo.c's st10_fade_vtx */
    "sym 9fc89a61 0 128\n"    /* st11_01.c's st11_01_vtx */
    "sym 6a4e5f65 0 128\n"    /* st14_00.c's st14_00_vtx */
    "nosum sym fb15fa09 0 4\n"    /* sys_trans.c's str_cnt */
    "sym 324f96ac 0 4\n"    /* sys_trans.c's trans_cnt */
    "sym cf725f05 0 64\n"    /* sys_trans.c's trans_tbl */
    "sym 377a338e 0 4\n"    /* system.c's gd_drv_req */
    "sym 5957b7ce 0 4\n"    /* vm_point.c's replay_over */
    "sym 0d9e74a1 0 736\n"    /* vms.c's vms_slot */
    "sym e9a41b80 0 2\n"    /* win_mes.c's mes_kind */
    "sym c2cd08ce 0 12\n"    /* win_mes.c's scene_eye */
    "sym e16009c8 0 4\n"    /* win_mes.c's scene_fov */
    "sym 11d878d0 0 4\n"    /* win_mes.c's scene_roll */
    "sym 067f69f0 0 4\n"    /* win_mes.c's scene_shift_x */
    "sym 942eb522 0 12\n"    /* win_mes.c's scene_target */
    "sym e8424af6 0 4\n"    /* win_mes.c's win_mes_lines */
    "sym b239bb43 0 4\n"    /* win_mes.c's win_mes_tbl */
    "sym 38431210 0 4\n"    /* win_mes.c's win_score_step */
    "sym 8a96f2d3 0 80\n"    /* work.c's CS_Option_Work */
    "sym 910b298c 0 36\n"    /* work.c's CS_Pause_Work */
    "sym d15b64c8 0 16\n"    /* work.c's CS_Train_Work */
    "sym 4a888f3a 0 240\n"    /* work.c's Csw */
    "sym eff98b3c 0 232\n"    /* work.c's Global_work */
    "nosum sym eff98b3c E8 20\n"
    "sym eff98b3c FC 440\n"
    "nosum sym eff98b3c 2B4 20\n"
    "sym eff98b3c 2C8 440\n"
    "nosum sym eff98b3c 480 20\n"
    "sym eff98b3c 494 440\n"
    "nosum sym eff98b3c 64C 20\n"
    "sym eff98b3c 660 440\n"
    "nosum sym eff98b3c 818 20\n"
    "sym eff98b3c 82C 440\n"
    "nosum sym eff98b3c 9E4 20\n"
    "sym eff98b3c 9F8 440\n"
    "nosum sym eff98b3c BB0 20\n"
    "sym eff98b3c BC4 440\n"
    "nosum sym eff98b3c D7C 20\n"
    "sym eff98b3c D90 440\n"
    "nosum sym eff98b3c F48 20\n"
    "sym eff98b3c F5C 440\n"
    "nosum sym eff98b3c 1114 20\n"
    "sym eff98b3c 1128 440\n"
    "nosum sym eff98b3c 12E0 20\n"
    "sym eff98b3c 12F4 440\n"
    "nosum sym eff98b3c 14AC 20\n"
    "sym eff98b3c 14C0 440\n"
    "nosum sym eff98b3c 1678 20\n"
    "sym eff98b3c 168C 440\n"
    "nosum sym eff98b3c 1844 20\n"
    "sym eff98b3c 1858 440\n"
    "nosum sym eff98b3c 1A10 20\n"
    "sym eff98b3c 1A24 440\n"
    "nosum sym eff98b3c 1BDC 20\n"
    "sym eff98b3c 1BF0 440\n"
    "nosum sym eff98b3c 1DA8 20\n"
    "sym eff98b3c 1DBC 440\n"
    "nosum sym eff98b3c 1F74 20\n"
    "sym eff98b3c 1F88 440\n"
    "nosum sym eff98b3c 2140 20\n"
    "sym eff98b3c 2154 440\n"
    "nosum sym eff98b3c 230C 20\n"
    "sym eff98b3c 2320 440\n"
    "nosum sym eff98b3c 24D8 20\n"
    "sym eff98b3c 24EC 440\n"
    "nosum sym eff98b3c 26A4 20\n"
    "sym eff98b3c 26B8 440\n"
    "nosum sym eff98b3c 2870 20\n"
    "sym eff98b3c 2884 440\n"
    "nosum sym eff98b3c 2A3C 20\n"
    "sym eff98b3c 2A50 440\n"
    "nosum sym eff98b3c 2C08 20\n"
    "sym eff98b3c 2C1C 440\n"
    "nosum sym eff98b3c 2DD4 20\n"
    "sym eff98b3c 2DE8 440\n"
    "nosum sym eff98b3c 2FA0 20\n"
    "sym eff98b3c 2FB4 440\n"
    "nosum sym eff98b3c 316C 20\n"
    "sym eff98b3c 3180 440\n"
    "nosum sym eff98b3c 3338 20\n"
    "sym eff98b3c 334C 440\n"
    "nosum sym eff98b3c 3504 20\n"
    "sym eff98b3c 3518 440\n"
    "nosum sym eff98b3c 36D0 20\n"
    "sym eff98b3c 36E4 440\n"
    "nosum sym eff98b3c 389C 20\n"
    "sym eff98b3c 38B0 440\n"
    "nosum sym eff98b3c 3A68 20\n"
    "sym eff98b3c 3A7C 440\n"
    "nosum sym eff98b3c 3C34 20\n"
    "sym eff98b3c 3C48 440\n"
    "nosum sym eff98b3c 3E00 20\n"
    "sym eff98b3c 3E14 440\n"
    "nosum sym eff98b3c 3FCC 20\n"
    "sym eff98b3c 3FE0 440\n"
    "nosum sym eff98b3c 4198 20\n"
    "sym eff98b3c 41AC 440\n"
    "nosum sym eff98b3c 4364 20\n"
    "sym eff98b3c 4378 440\n"
    "nosum sym eff98b3c 4530 20\n"
    "sym eff98b3c 4544 440\n"
    "nosum sym eff98b3c 46FC 20\n"
    "sym eff98b3c 4710 440\n"
    "nosum sym eff98b3c 48C8 20\n"
    "sym eff98b3c 48DC 440\n"
    "nosum sym eff98b3c 4A94 20\n"
    "sym eff98b3c 4AA8 440\n"
    "nosum sym eff98b3c 4C60 20\n"
    "sym eff98b3c 4C74 440\n"
    "nosum sym eff98b3c 4E2C 20\n"
    "sym eff98b3c 4E40 440\n"
    "nosum sym eff98b3c 4FF8 20\n"
    "sym eff98b3c 500C 440\n"
    "nosum sym eff98b3c 51C4 20\n"
    "sym eff98b3c 51D8 440\n"
    "nosum sym eff98b3c 5390 20\n"
    "sym eff98b3c 53A4 440\n"
    "nosum sym eff98b3c 555C 20\n"
    "sym eff98b3c 5570 440\n"
    "nosum sym eff98b3c 5728 20\n"
    "sym eff98b3c 573C 440\n"
    "nosum sym eff98b3c 58F4 20\n"
    "sym eff98b3c 5908 440\n"
    "nosum sym eff98b3c 5AC0 20\n"
    "sym eff98b3c 5AD4 440\n"
    "nosum sym eff98b3c 5C8C 20\n"
    "sym eff98b3c 5CA0 440\n"
    "nosum sym eff98b3c 5E58 20\n"
    "sym eff98b3c 5E6C 440\n"
    "nosum sym eff98b3c 6024 20\n"
    "sym eff98b3c 6038 440\n"
    "nosum sym eff98b3c 61F0 20\n"
    "sym eff98b3c 6204 440\n"
    "nosum sym eff98b3c 63BC 20\n"
    "sym eff98b3c 63D0 440\n"
    "nosum sym eff98b3c 6588 20\n"
    "sym eff98b3c 659C 440\n"
    "nosum sym eff98b3c 6754 20\n"
    "sym eff98b3c 6768 440\n"
    "nosum sym eff98b3c 6920 20\n"
    "sym eff98b3c 6934 440\n"
    "nosum sym eff98b3c 6AEC 20\n"
    "sym eff98b3c 6B00 440\n"
    "nosum sym eff98b3c 6CB8 20\n"
    "sym eff98b3c 6CCC 440\n"
    "nosum sym eff98b3c 6E84 20\n"
    "sym eff98b3c 6E98 440\n"
    "nosum sym eff98b3c 7050 20\n"
    "sym eff98b3c 7064 440\n"
    "nosum sym eff98b3c 721C 20\n"
    "sym eff98b3c 7230 440\n"
    "nosum sym eff98b3c 73E8 20\n"
    "sym eff98b3c 73FC 440\n"
    "nosum sym eff98b3c 75B4 20\n"
    "sym eff98b3c 75C8 440\n"
    "nosum sym eff98b3c 7780 20\n"
    "sym eff98b3c 7794 440\n"
    "nosum sym eff98b3c 794C 20\n"
    "sym eff98b3c 7960 440\n"
    "nosum sym eff98b3c 7B18 20\n"
    "sym eff98b3c 7B2C 440\n"
    "nosum sym eff98b3c 7CE4 20\n"
    "sym eff98b3c 7CF8 440\n"
    "nosum sym eff98b3c 7EB0 20\n"
    "sym eff98b3c 7EC4 440\n"
    "nosum sym eff98b3c 807C 20\n"
    "sym eff98b3c 8090 440\n"
    "nosum sym eff98b3c 8248 20\n"
    "sym eff98b3c 825C 440\n"
    "nosum sym eff98b3c 8414 20\n"
    "sym eff98b3c 8428 440\n"
    "nosum sym eff98b3c 85E0 20\n"
    "sym eff98b3c 85F4 440\n"
    "nosum sym eff98b3c 87AC 20\n"
    "sym eff98b3c 87C0 440\n"
    "nosum sym eff98b3c 8978 20\n"
    "sym eff98b3c 898C 440\n"
    "nosum sym eff98b3c 8B44 20\n"
    "sym eff98b3c 8B58 440\n"
    "nosum sym eff98b3c 8D10 20\n"
    "sym eff98b3c 8D24 440\n"
    "nosum sym eff98b3c 8EDC 20\n"
    "sym eff98b3c 8EF0 440\n"
    "nosum sym eff98b3c 90A8 20\n"
    "sym eff98b3c 90BC 440\n"
    "nosum sym eff98b3c 9274 20\n"
    "sym eff98b3c 9288 440\n"
    "nosum sym eff98b3c 9440 20\n"
    "sym eff98b3c 9454 440\n"
    "nosum sym eff98b3c 960C 20\n"
    "sym eff98b3c 9620 440\n"
    "nosum sym eff98b3c 97D8 20\n"
    "sym eff98b3c 97EC 440\n"
    "nosum sym eff98b3c 99A4 20\n"
    "sym eff98b3c 99B8 440\n"
    "nosum sym eff98b3c 9B70 20\n"
    "sym eff98b3c 9B84 440\n"
    "nosum sym eff98b3c 9D3C 20\n"
    "sym eff98b3c 9D50 440\n"
    "nosum sym eff98b3c 9F08 20\n"
    "sym eff98b3c 9F1C 440\n"
    "nosum sym eff98b3c A0D4 20\n"
    "sym eff98b3c A0E8 440\n"
    "nosum sym eff98b3c A2A0 20\n"
    "sym eff98b3c A2B4 440\n"
    "nosum sym eff98b3c A46C 20\n"
    "sym eff98b3c A480 440\n"
    "nosum sym eff98b3c A638 20\n"
    "sym eff98b3c A64C 440\n"
    "nosum sym eff98b3c A804 20\n"
    "sym eff98b3c A818 440\n"
    "nosum sym eff98b3c A9D0 20\n"
    "sym eff98b3c A9E4 440\n"
    "nosum sym eff98b3c AB9C 20\n"
    "sym eff98b3c ABB0 440\n"
    "nosum sym eff98b3c AD68 20\n"
    "sym eff98b3c AD7C 440\n"
    "nosum sym eff98b3c AF34 20\n"
    "sym eff98b3c AF48 440\n"
    "nosum sym eff98b3c B100 20\n"
    "sym eff98b3c B114 440\n"
    "nosum sym eff98b3c B2CC 20\n"
    "sym eff98b3c B2E0 440\n"
    "nosum sym eff98b3c B498 20\n"
    "sym eff98b3c B4AC 440\n"
    "nosum sym eff98b3c B664 20\n"
    "sym eff98b3c B678 440\n"
    "nosum sym eff98b3c B830 20\n"
    "sym eff98b3c B844 440\n"
    "nosum sym eff98b3c B9FC 20\n"
    "sym eff98b3c BA10 440\n"
    "nosum sym eff98b3c BBC8 20\n"
    "sym eff98b3c BBDC 440\n"
    "nosum sym eff98b3c BD94 20\n"
    "sym eff98b3c BDA8 440\n"
    "nosum sym eff98b3c BF60 20\n"
    "sym eff98b3c BF74 440\n"
    "nosum sym eff98b3c C12C 20\n"
    "sym eff98b3c C140 440\n"
    "nosum sym eff98b3c C2F8 20\n"
    "sym eff98b3c C30C 440\n"
    "nosum sym eff98b3c C4C4 20\n"
    "sym eff98b3c C4D8 440\n"
    "nosum sym eff98b3c C690 20\n"
    "sym eff98b3c C6A4 440\n"
    "nosum sym eff98b3c C85C 20\n"
    "sym eff98b3c C870 440\n"
    "nosum sym eff98b3c CA28 20\n"
    "sym eff98b3c CA3C 440\n"
    "nosum sym eff98b3c CBF4 20\n"
    "sym eff98b3c CC08 440\n"
    "nosum sym eff98b3c CDC0 20\n"
    "sym eff98b3c CDD4 440\n"
    "nosum sym eff98b3c CF8C 20\n"
    "sym eff98b3c CFA0 440\n"
    "nosum sym eff98b3c D158 20\n"
    "sym eff98b3c D16C 440\n"
    "nosum sym eff98b3c D324 20\n"
    "sym eff98b3c D338 440\n"
    "nosum sym eff98b3c D4F0 20\n"
    "sym eff98b3c D504 440\n"
    "nosum sym eff98b3c D6BC 20\n"
    "sym eff98b3c D6D0 440\n"
    "nosum sym eff98b3c D888 20\n"
    "sym eff98b3c D89C 440\n"
    "nosum sym eff98b3c DA54 20\n"
    "sym eff98b3c DA68 440\n"
    "nosum sym eff98b3c DC20 20\n"
    "sym eff98b3c DC34 440\n"
    "nosum sym eff98b3c DDEC 20\n"
    "sym eff98b3c DE00 440\n"
    "nosum sym eff98b3c DFB8 20\n"
    "sym eff98b3c DFCC 440\n"
    "nosum sym eff98b3c E184 20\n"
    "sym eff98b3c E198 440\n"
    "nosum sym eff98b3c E350 20\n"
    "sym eff98b3c E364 440\n"
    "nosum sym eff98b3c E51C 20\n"
    "sym eff98b3c E530 440\n"
    "nosum sym eff98b3c E6E8 20\n"
    "sym eff98b3c E6FC 440\n"
    "nosum sym eff98b3c E8B4 20\n"
    "sym eff98b3c E8C8 440\n"
    "nosum sym eff98b3c EA80 20\n"
    "sym eff98b3c EA94 440\n"
    "nosum sym eff98b3c EC4C 20\n"
    "sym eff98b3c EC60 440\n"
    "nosum sym eff98b3c EE18 20\n"
    "sym eff98b3c EE2C 440\n"
    "nosum sym eff98b3c EFE4 20\n"
    "sym eff98b3c EFF8 440\n"
    "nosum sym eff98b3c F1B0 20\n"
    "sym eff98b3c F1C4 440\n"
    "nosum sym eff98b3c F37C 20\n"
    "sym eff98b3c F390 440\n"
    "nosum sym eff98b3c F548 20\n"
    "sym eff98b3c F55C 440\n"
    "nosum sym eff98b3c F714 20\n"
    "sym eff98b3c F728 440\n"
    "nosum sym eff98b3c F8E0 20\n"
    "sym eff98b3c F8F4 440\n"
    "nosum sym eff98b3c FAAC 20\n"
    "sym eff98b3c FAC0 440\n"
    "nosum sym eff98b3c FC78 20\n"
    "sym eff98b3c FC8C 440\n"
    "nosum sym eff98b3c FE44 20\n"
    "sym eff98b3c FE58 440\n"
    "nosum sym eff98b3c 10010 20\n"
    "sym eff98b3c 10024 440\n"
    "nosum sym eff98b3c 101DC 20\n"
    "sym eff98b3c 101F0 440\n"
    "nosum sym eff98b3c 103A8 20\n"
    "sym eff98b3c 103BC 440\n"
    "nosum sym eff98b3c 10574 20\n"
    "sym eff98b3c 10588 440\n"
    "nosum sym eff98b3c 10740 20\n"
    "sym eff98b3c 10754 440\n"
    "nosum sym eff98b3c 1090C 20\n"
    "sym eff98b3c 10920 440\n"
    "nosum sym eff98b3c 10AD8 20\n"
    "sym eff98b3c 10AEC 440\n"
    "nosum sym eff98b3c 10CA4 20\n"
    "sym eff98b3c 10CB8 440\n"
    "nosum sym eff98b3c 10E70 20\n"
    "sym eff98b3c 10E84 440\n"
    "nosum sym eff98b3c 1103C 20\n"
    "sym eff98b3c 11050 440\n"
    "nosum sym eff98b3c 11208 20\n"
    "sym eff98b3c 1121C 440\n"
    "nosum sym eff98b3c 113D4 20\n"
    "sym eff98b3c 113E8 440\n"
    "nosum sym eff98b3c 115A0 20\n"
    "sym eff98b3c 115B4 440\n"
    "nosum sym eff98b3c 1176C 20\n"
    "sym eff98b3c 11780 440\n"
    "nosum sym eff98b3c 11938 20\n"
    "sym eff98b3c 1194C 440\n"
    "nosum sym eff98b3c 11B04 20\n"
    "sym eff98b3c 11B18 440\n"
    "nosum sym eff98b3c 11CD0 20\n"
    "sym eff98b3c 11CE4 440\n"
    "nosum sym eff98b3c 11E9C 20\n"
    "sym eff98b3c 11EB0 440\n"
    "nosum sym eff98b3c 12068 20\n"
    "sym eff98b3c 1207C 440\n"
    "nosum sym eff98b3c 12234 20\n"
    "sym eff98b3c 12248 440\n"
    "nosum sym eff98b3c 12400 20\n"
    "sym eff98b3c 12414 440\n"
    "nosum sym eff98b3c 125CC 20\n"
    "sym eff98b3c 125E0 440\n"
    "nosum sym eff98b3c 12798 20\n"
    "sym eff98b3c 127AC 440\n"
    "nosum sym eff98b3c 12964 20\n"
    "sym eff98b3c 12978 440\n"
    "nosum sym eff98b3c 12B30 20\n"
    "sym eff98b3c 12B44 440\n"
    "nosum sym eff98b3c 12CFC 20\n"
    "sym eff98b3c 12D10 440\n"
    "nosum sym eff98b3c 12EC8 20\n"
    "sym eff98b3c 12EDC 440\n"
    "nosum sym eff98b3c 13094 20\n"
    "sym eff98b3c 130A8 440\n"
    "nosum sym eff98b3c 13260 20\n"
    "sym eff98b3c 13274 440\n"
    "nosum sym eff98b3c 1342C 20\n"
    "sym eff98b3c 13440 440\n"
    "nosum sym eff98b3c 135F8 20\n"
    "sym eff98b3c 1360C 440\n"
    "nosum sym eff98b3c 137C4 20\n"
    "sym eff98b3c 137D8 440\n"
    "nosum sym eff98b3c 13990 20\n"
    "sym eff98b3c 139A4 440\n"
    "nosum sym eff98b3c 13B5C 20\n"
    "sym eff98b3c 13B70 440\n"
    "nosum sym eff98b3c 13D28 20\n"
    "sym eff98b3c 13D3C 440\n"
    "nosum sym eff98b3c 13EF4 20\n"
    "sym eff98b3c 13F08 440\n"
    "nosum sym eff98b3c 140C0 20\n"
    "sym eff98b3c 140D4 440\n"
    "nosum sym eff98b3c 1428C 20\n"
    "sym eff98b3c 142A0 440\n"
    "nosum sym eff98b3c 14458 20\n"
    "sym eff98b3c 1446C 440\n"
    "nosum sym eff98b3c 14624 20\n"
    "sym eff98b3c 14638 440\n"
    "nosum sym eff98b3c 147F0 20\n"
    "sym eff98b3c 14804 440\n"
    "nosum sym eff98b3c 149BC 20\n"
    "sym eff98b3c 149D0 440\n"
    "nosum sym eff98b3c 14B88 20\n"
    "sym eff98b3c 14B9C 440\n"
    "nosum sym eff98b3c 14D54 20\n"
    "sym eff98b3c 14D68 440\n"
    "nosum sym eff98b3c 14F20 20\n"
    "sym eff98b3c 14F34 440\n"
    "nosum sym eff98b3c 150EC 20\n"
    "sym eff98b3c 15100 440\n"
    "nosum sym eff98b3c 152B8 20\n"
    "sym eff98b3c 152CC 440\n"
    "nosum sym eff98b3c 15484 20\n"
    "sym eff98b3c 15498 440\n"
    "nosum sym eff98b3c 15650 20\n"
    "sym eff98b3c 15664 440\n"
    "nosum sym eff98b3c 1581C 20\n"
    "sym eff98b3c 15830 440\n"
    "nosum sym eff98b3c 159E8 20\n"
    "sym eff98b3c 159FC 440\n"
    "nosum sym eff98b3c 15BB4 20\n"
    "sym eff98b3c 15BC8 440\n"
    "nosum sym eff98b3c 15D80 20\n"
    "sym eff98b3c 15D94 440\n"
    "nosum sym eff98b3c 15F4C 20\n"
    "sym eff98b3c 15F60 440\n"
    "nosum sym eff98b3c 16118 20\n"
    "sym eff98b3c 1612C 440\n"
    "nosum sym eff98b3c 162E4 20\n"
    "sym eff98b3c 162F8 440\n"
    "nosum sym eff98b3c 164B0 20\n"
    "sym eff98b3c 164C4 440\n"
    "nosum sym eff98b3c 1667C 20\n"
    "sym eff98b3c 16690 440\n"
    "nosum sym eff98b3c 16848 20\n"
    "sym eff98b3c 1685C 440\n"
    "nosum sym eff98b3c 16A14 20\n"
    "sym eff98b3c 16A28 440\n"
    "nosum sym eff98b3c 16BE0 20\n"
    "sym eff98b3c 16BF4 440\n"
    "nosum sym eff98b3c 16DAC 20\n"
    "sym eff98b3c 16DC0 440\n"
    "nosum sym eff98b3c 16F78 20\n"
    "sym eff98b3c 16F8C 440\n"
    "nosum sym eff98b3c 17144 20\n"
    "sym eff98b3c 17158 440\n"
    "nosum sym eff98b3c 17310 20\n"
    "sym eff98b3c 17324 440\n"
    "nosum sym eff98b3c 174DC 20\n"
    "sym eff98b3c 174F0 440\n"
    "nosum sym eff98b3c 176A8 20\n"
    "sym eff98b3c 176BC 440\n"
    "nosum sym eff98b3c 17874 20\n"
    "sym eff98b3c 17888 440\n"
    "nosum sym eff98b3c 17A40 20\n"
    "sym eff98b3c 17A54 440\n"
    "nosum sym eff98b3c 17C0C 20\n"
    "sym eff98b3c 17C20 440\n"
    "nosum sym eff98b3c 17DD8 20\n"
    "sym eff98b3c 17DEC 440\n"
    "nosum sym eff98b3c 17FA4 20\n"
    "sym eff98b3c 17FB8 440\n"
    "nosum sym eff98b3c 18170 20\n"
    "sym eff98b3c 18184 440\n"
    "nosum sym eff98b3c 1833C 20\n"
    "sym eff98b3c 18350 440\n"
    "nosum sym eff98b3c 18508 20\n"
    "sym eff98b3c 1851C 440\n"
    "nosum sym eff98b3c 186D4 20\n"
    "sym eff98b3c 186E8 440\n"
    "nosum sym eff98b3c 188A0 20\n"
    "sym eff98b3c 188B4 440\n"
    "nosum sym eff98b3c 18A6C 20\n"
    "sym eff98b3c 18A80 440\n"
    "nosum sym eff98b3c 18C38 20\n"
    "sym eff98b3c 18C4C 440\n"
    "nosum sym eff98b3c 18E04 20\n"
    "sym eff98b3c 18E18 440\n"
    "nosum sym eff98b3c 18FD0 20\n"
    "sym eff98b3c 18FE4 440\n"
    "nosum sym eff98b3c 1919C 20\n"
    "sym eff98b3c 191B0 440\n"
    "nosum sym eff98b3c 19368 20\n"
    "sym eff98b3c 1937C 440\n"
    "nosum sym eff98b3c 19534 20\n"
    "sym eff98b3c 19548 440\n"
    "nosum sym eff98b3c 19700 20\n"
    "sym eff98b3c 19714 440\n"
    "nosum sym eff98b3c 198CC 20\n"
    "sym eff98b3c 198E0 440\n"
    "nosum sym eff98b3c 19A98 20\n"
    "sym eff98b3c 19AAC 440\n"
    "nosum sym eff98b3c 19C64 20\n"
    "sym eff98b3c 19C78 440\n"
    "nosum sym eff98b3c 19E30 20\n"
    "sym eff98b3c 19E44 440\n"
    "nosum sym eff98b3c 19FFC 20\n"
    "sym eff98b3c 1A010 440\n"
    "nosum sym eff98b3c 1A1C8 20\n"
    "sym eff98b3c 1A1DC 440\n"
    "nosum sym eff98b3c 1A394 20\n"
    "sym eff98b3c 1A3A8 440\n"
    "nosum sym eff98b3c 1A560 20\n"
    "sym eff98b3c 1A574 440\n"
    "nosum sym eff98b3c 1A72C 20\n"
    "sym eff98b3c 1A740 440\n"
    "nosum sym eff98b3c 1A8F8 20\n"
    "sym eff98b3c 1A90C 440\n"
    "nosum sym eff98b3c 1AAC4 20\n"
    "sym eff98b3c 1AAD8 440\n"
    "nosum sym eff98b3c 1AC90 20\n"
    "sym eff98b3c 1ACA4 440\n"
    "nosum sym eff98b3c 1AE5C 20\n"
    "sym eff98b3c 1AE70 440\n"
    "nosum sym eff98b3c 1B028 20\n"
    "sym eff98b3c 1B03C 440\n"
    "nosum sym eff98b3c 1B1F4 20\n"
    "sym eff98b3c 1B208 440\n"
    "nosum sym eff98b3c 1B3C0 20\n"
    "sym eff98b3c 1B3D4 440\n"
    "nosum sym eff98b3c 1B58C 20\n"
    "sym eff98b3c 1B5A0 440\n"
    "nosum sym eff98b3c 1B758 20\n"
    "sym eff98b3c 1B76C 440\n"
    "nosum sym eff98b3c 1B924 20\n"
    "sym eff98b3c 1B938 440\n"
    "nosum sym eff98b3c 1BAF0 20\n"
    "sym eff98b3c 1BB04 440\n"
    "nosum sym eff98b3c 1BCBC 20\n"
    "sym eff98b3c 1BCD0 440\n"
    "nosum sym eff98b3c 1BE88 20\n"
    "sym eff98b3c 1BE9C 440\n"
    "nosum sym eff98b3c 1C054 20\n"
    "sym eff98b3c 1C068 440\n"
    "nosum sym eff98b3c 1C220 20\n"
    "sym eff98b3c 1C234 440\n"
    "nosum sym eff98b3c 1C3EC 20\n"
    "sym eff98b3c 1C400 440\n"
    "nosum sym eff98b3c 1C5B8 20\n"
    "sym eff98b3c 1C5CC 440\n"
    "nosum sym eff98b3c 1C784 20\n"
    "sym eff98b3c 1C798 440\n"
    "nosum sym eff98b3c 1C950 20\n"
    "sym eff98b3c 1C964 440\n"
    "nosum sym eff98b3c 1CB1C 20\n"
    "sym eff98b3c 1CB30 440\n"
    "nosum sym eff98b3c 1CCE8 20\n"
    "sym eff98b3c 1CCFC 440\n"
    "nosum sym eff98b3c 1CEB4 20\n"
    "sym eff98b3c 1CEC8 440\n"
    "nosum sym eff98b3c 1D080 20\n"
    "sym eff98b3c 1D094 440\n"
    "nosum sym eff98b3c 1D24C 20\n"
    "sym eff98b3c 1D260 440\n"
    "nosum sym eff98b3c 1D418 20\n"
    "sym eff98b3c 1D42C 440\n"
    "nosum sym eff98b3c 1D5E4 20\n"
    "sym eff98b3c 1D5F8 440\n"
    "nosum sym eff98b3c 1D7B0 20\n"
    "sym eff98b3c 1D7C4 440\n"
    "nosum sym eff98b3c 1D97C 20\n"
    "sym eff98b3c 1D990 440\n"
    "nosum sym eff98b3c 1DB48 20\n"
    "sym eff98b3c 1DB5C 440\n"
    "nosum sym eff98b3c 1DD14 20\n"
    "sym eff98b3c 1DD28 440\n"
    "nosum sym eff98b3c 1DEE0 20\n"
    "sym eff98b3c 1DEF4 440\n"
    "nosum sym eff98b3c 1E0AC 20\n"
    "sym eff98b3c 1E0C0 440\n"
    "nosum sym eff98b3c 1E278 20\n"
    "sym eff98b3c 1E28C 440\n"
    "nosum sym eff98b3c 1E444 20\n"
    "sym eff98b3c 1E458 440\n"
    "nosum sym eff98b3c 1E610 20\n"
    "sym eff98b3c 1E624 440\n"
    "nosum sym eff98b3c 1E7DC 20\n"
    "sym eff98b3c 1E7F0 440\n"
    "nosum sym eff98b3c 1E9A8 20\n"
    "sym eff98b3c 1E9BC 440\n"
    "nosum sym eff98b3c 1EB74 20\n"
    "sym eff98b3c 1EB88 440\n"
    "nosum sym eff98b3c 1ED40 20\n"
    "sym eff98b3c 1ED54 440\n"
    "nosum sym eff98b3c 1EF0C 20\n"
    "sym eff98b3c 1EF20 440\n"
    "nosum sym eff98b3c 1F0D8 20\n"
    "sym eff98b3c 1F0EC 440\n"
    "nosum sym eff98b3c 1F2A4 20\n"
    "sym eff98b3c 1F2B8 440\n"
    "nosum sym eff98b3c 1F470 20\n"
    "sym eff98b3c 1F484 440\n"
    "nosum sym eff98b3c 1F63C 20\n"
    "sym eff98b3c 1F650 440\n"
    "nosum sym eff98b3c 1F808 20\n"
    "sym eff98b3c 1F81C 440\n"
    "nosum sym eff98b3c 1F9D4 20\n"
    "sym eff98b3c 1F9E8 440\n"
    "nosum sym eff98b3c 1FBA0 20\n"
    "sym eff98b3c 1FBB4 440\n"
    "nosum sym eff98b3c 1FD6C 20\n"
    "sym eff98b3c 1FD80 440\n"
    "nosum sym eff98b3c 1FF38 20\n"
    "sym eff98b3c 1FF4C 440\n"
    "nosum sym eff98b3c 20104 20\n"
    "sym eff98b3c 20118 440\n"
    "nosum sym eff98b3c 202D0 20\n"
    "sym eff98b3c 202E4 440\n"
    "nosum sym eff98b3c 2049C 20\n"
    "sym eff98b3c 204B0 440\n"
    "nosum sym eff98b3c 20668 20\n"
    "sym eff98b3c 2067C 440\n"
    "nosum sym eff98b3c 20834 20\n"
    "sym eff98b3c 20848 440\n"
    "nosum sym eff98b3c 20A00 20\n"
    "sym eff98b3c 20A14 440\n"
    "nosum sym eff98b3c 20BCC 20\n"
    "sym eff98b3c 20BE0 440\n"
    "nosum sym eff98b3c 20D98 20\n"
    "sym eff98b3c 20DAC 440\n"
    "nosum sym eff98b3c 20F64 20\n"
    "sym eff98b3c 20F78 440\n"
    "nosum sym eff98b3c 21130 20\n"
    "sym eff98b3c 21144 440\n"
    "nosum sym eff98b3c 212FC 20\n"
    "sym eff98b3c 21310 440\n"
    "nosum sym eff98b3c 214C8 20\n"
    "sym eff98b3c 214DC 440\n"
    "nosum sym eff98b3c 21694 20\n"
    "sym eff98b3c 216A8 440\n"
    "nosum sym eff98b3c 21860 20\n"
    "sym eff98b3c 21874 440\n"
    "nosum sym eff98b3c 21A2C 20\n"
    "sym eff98b3c 21A40 208\n"
    "sym aee8d374 0 4\n"    /* work.c's OverIntFlag */
    "sym 43dc0a97 0 240\n"    /* work.c's Psw */
    "sym 98ddd2ad 0 576\n"    /* work.c's RankingWin */
    "sym db8ca8e6 0 576\n"    /* work.c's RankingWork */
    "sym 54adabcc 0 20\n"    /* work.c's ScreenWork */
    "sym d955c91e 0 4\n"    /* work.c's SortMode */
    "sym 71ac3f40 0 4\n"    /* work.c's Sys */
    "sym 86b38271 0 4\n"    /* work.c's SystemSleep */
    "sym 9961ba99 0 36\n"    /* work.c's SystemWork */
    "nosum sym 9961ba99 24 4\n"
    "sym 9961ba99 28 312\n"
    "sym e2b305e2 0 20\n"    /* work.c's Work_chain_ctr */
    "sym 40efcb68 0 40\n"    /* work.c's Work_chain_end */
    "sym ebd5c38a 0 40\n"    /* work.c's Work_chain_top */
    "sym 229160a5 0 2\n"    /* work.c's Work_free_ctr */
    "sym ec57677f 0 4\n"    /* work.c's Work_free_end */
    "sym 7ab9449d 0 4\n"    /* work.c's Work_free_top */
    "sym 65f4e2e6 0 4\n"    /* work.c's adxf */
    "sym 5e88f9bc 0 12\n"    /* work.c's adxt */
    "sym fb0b9c86 0 62\n"    /* work.c's board_sw */
    "sym e5f38b68 0 32\n"    /* work.c's book */
    "sym ff8b100a 0 4\n"    /* work.c's book_save */
    "sym 72e7448d 0 8\n"    /* work.c's bright_work */
    "nosum sym 72e7448d 8 16\n"
    "sym 72e7448d 18 16\n"
    "sym 9102d425 0 1\n"    /* work.c's char_test_step */
    "sym 193efa06 0 4\n"    /* work.c's coin_old */
    "sym ed1e2507 0 6144\n"    /* work.c's col_work */
    "sym 6d820ff1 0 4\n"    /* work.c's common_head */
    "sym d3e7cf7a 0 1\n"    /* work.c's conf_cont_enable */
    "sym f5fce9a6 0 1\n"    /* work.c's conf_country */
    "sym e5f73e02 0 1\n"    /* work.c's conf_damage_level */
    "sym 5966891d 0 1\n"    /* work.c's conf_demo_sound_half */
    "sym 6f5c4437 0 1\n"    /* work.c's conf_difficulty */
    "sym 29e684ad 0 1\n"    /* work.c's conf_event_flag */
    "sym f735e768 0 1\n"    /* work.c's conf_no_challenge_flag */
    "sym b5d11873 0 1\n"    /* work.c's conf_open_lv */
    "sym d41d3b47 0 1\n"    /* work.c's conf_speed_fix */
    "sym 03d43bca 0 1\n"    /* work.c's conf_stereo */
    "sym 6462d1cb 0 1\n"    /* work.c's conf_time_speed */
    "sym f54972f8 0 1\n"    /* work.c's conf_timer_type */
    "sym 364f9805 0 1\n"    /* work.c's conf_turbo_level */
    "sym 4db1f40c 0 10\n"    /* work.c's conf_unused */
    "sym 0991e637 0 1\n"    /* work.c's conf_vm_write */
    "sym 4e6d71a2 0 1\n"    /* work.c's conf_vms_mode */
    "sym 65414675 0 1\n"    /* work.c's conf_voice_type */
    "sym 13e11ae6 0 4\n"    /* work.c's cont_head */
    "sym 9aaeac71 0 4\n"    /* work.c's credit_conf */
    "sym da138c42 0 1\n"    /* work.c's dbg_mode */
    "sym c401318c 0 1\n"    /* work.c's demo_unused1 */
    "sym e423d595 0 4\n"    /* work.c's effect_head */
    "sym 90b80ec5 0 532\n"    /* work.c's fog_work */
    "sym 8ec5244c 0 4\n"    /* work.c's frame_ready */
    "sym 980a3e82 0 1\n"    /* work.c's game_demo_flag */
    "sym 6d98fb3c 0 1\n"    /* work.c's here_busy_flag */
    "sym 5851eb43 0 4\n"    /* work.c's jamma_cnt */
    "sym 29d4929f 0 4\n"    /* work.c's jamma_err */
    "sym 13b8472c 0 32\n"    /* work.c's jamma_err_cnt1 */
    "sym f0fc8ce5 0 4\n"    /* work.c's jamma_err_timer */
    "sym a53f8ffe 0 4\n"    /* work.c's join_head */
    "sym 81d5e08a 0 256\n"    /* work.c's ld_req */
    "sym 6b6239af 0 1\n"    /* work.c's light_no */
    "sym 16e3479f 0 16\n"    /* work.c's load_w */
    "sym b0870d1c 0 4\n"    /* work.c's mode_file_flag */
    "sym d5c98937 0 4\n"    /* work.c's peri_bit */
    "sym 50dc3bd9 0 1\n"    /* work.c's play_sec */
    "sym a53db9ce 0 232\n"    /* work.c's player_work */
    "nosum sym a53db9ce E8 20\n"
    "sym a53db9ce FC 1536\n"
    "nosum sym a53db9ce 6FC 20\n"
    "sym a53db9ce 710 1304\n"
    "sym e4b41526 0 4\n"    /* work.c's rank_sway_roll */
    "sym b4b8dded 0 4\n"    /* work.c's rank_sway_x */
    "sym a042edea 0 4\n"    /* work.c's rank_sway_y */
    "sym ca04327d 0 1\n"    /* work.c's reload_flag */
    "sym bf6e5d43 0 4\n"    /* work.c's rom_dma_flag */
    "sym b76bf717 0 2\n"    /* work.c's scene_cam_no */
    "sym 837cf4b2 0 4\n"    /* work.c's scene_head */
    "sym 6e2b3f37 0 1\n"    /* work.c's score_wait */
    "sym a1a951f9 0 248\n"    /* work.c's scr_work */
    "nosum sym a1a951f9 F8 128\n"
    "sym a1a951f9 178 48\n"
    "sym 2af7a4c1 0 1\n"    /* work.c's screen_stop_flag */
    "sym 1e38c130 0 4\n"    /* work.c's service_old */
    "sym 3c4908a7 0 1\n"    /* work.c's sprite_keep_flag */
    "sym 19b07d6f 0 2\n"    /* work.c's st_demo_step */
    "sym 341db258 0 4\n"    /* work.c's stage_head */
    "sym f07f7996 0 1\n"    /* work.c's stage_type */
    "sym 12a566a3 0 28\n"    /* work.c's stage_work */
    "nosum sym 12a566a3 1C 4\n"
    "sym 12a566a3 20 28\n"
    "sym 95108d15 0 4\n"    /* work.c's sys_flag */
    "sym e267eabc 0 1\n"    /* work.c's sys_grd_break */
    "sym d66b8c77 0 20\n"    /* work.c's sys_set */
    "sym 3f0d98fd 0 60\n"    /* work.c's sys_sw */
    "sym 1868e993 0 12\n"    /* work.c's sys_work_rest */
    "sym 2238bf70 0 1\n"    /* work.c's tex_req_flag */
    "sym 89128842 0 1\n"    /* work.c's time_over_flag */
    "sym e72a0d9d 0 4\n"    /* work.c's tmr_last */
    "sym 682efb92 0 16\n"    /* work.c's vib_w */
    "sym 186481d9 0 64\n"    /* work.c's vms_side */
    "sym a7ce444f 0 292\n"    /* work.c's vms_work */
    "sym 447faf0d 0 4\n"    /* work.c's vsync_flag */
    "sym c5755cb4 0 128\n"    /* work.c's work_mtx */
    "skip sym 0ad3dbbc\n"    /* system.c's gdfs_dirbuf */
    "skip sym 961644c1\n"    /* system.c's gdfs_work */
    "skip sym fbea5a98\n"    /* system.c's peri_recv_buff */
    "skip sym d877d5ca\n"    /* system.c's peri_send_buff */
    "skip sym 97bd269a\n"    /* vms.c's vms_disk_work */
    "skip sym 6406eb04\n"    /* work.c's adxt_work0 */
    "skip sym e92ee3cf\n"    /* work.c's adxt_work1 */
    "skip sym b93f3c3e\n"    /* work.c's adxt_work2 */
    "skip sym a368aeec\n"    /* work.c's common_tex_work */
    "skip sym 7da1fba4\n"    /* work.c's peri_recv_buff */
    "skip sym e5c43fce\n"    /* work.c's peri_send_buff */
    "skip sym a621c9d6\n"    /* work.c's sprite_work */
    ;
