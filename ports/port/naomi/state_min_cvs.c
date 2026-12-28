/* state_min_cvs.c  The variables rollback saves (naomi_state.c), for the original's arcade version and its
   Dreamcast's. Made by port/tools/mtrace.py names from traces of matches: don't edit by hand */

#include "naomi_state.h"

const char state_min_cvs_text[] =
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
    "sym 0baf4d7f 0 12\n"    /* disp.c's fade_vtx_a */
    "nosum sym 0baf4d7f C 4\n"
    "sym 0baf4d7f 10 12\n"
    "nosum sym 0baf4d7f 1C 4\n"
    "sym 0baf4d7f 20 12\n"
    "nosum sym 0baf4d7f 2C 4\n"
    "sym 0baf4d7f 30 12\n"
    "nosum sym 0baf4d7f 3C 4\n"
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
    "sym eb6c61c7 0 1\n"    /* ngp_link.c's ngp_busy */
    "sym a92d22aa 0 2\n"    /* o_sub1.c's Krnd0 */
    "sym bda312ad 0 2\n"    /* o_sub1.c's Krnd1 */
    "sym ec8b883e 0 4\n"    /* obj_uv.c's uv_cnt */
    "sym c65411bd 0 4\n"    /* obj_uv.c's uv_num */
    "sym 51137c00 0 1\n"    /* opt_card.c's card_auto */
    "sym 3c5ac506 0 1\n"    /* opt_card.c's card_msg_no */
    "sym d71b689d 0 1\n"    /* opt_card.c's card_sel_end */
    "sym 18f88f35 0 1\n"    /* opt_card.c's mc_card_end */
    "sym 8a6ebbf4 0 1\n"    /* opt_card.c's mc_mes_on */
    "sym 071e1288 0 1\n"    /* opt_card.c's mc_page_end */
    "sym 6ac5a1a6 0 1\n"    /* opt_card.c's mc_turn */
    "sym 049d2c3f 0 1\n"    /* opt_card.c's mc_yn_f */
    "sym f682c754 0 8\n"    /* pl_act.c's keep_pw */
    "sym 0b0e0c46 0 2\n"    /* pl_main.c's catch_rl */
    "sym f9ae83ba 0 4\n"    /* pl_main.c's catch_x */
    "sym fbe82767 0 2\n"    /* pl_main.c's gp_guard_timer */
    "sym a282c7df 0 2\n"    /* pl_main.c's gp_hp_max */
    "sym 4e313e25 0 4\n"    /* pl_main.c's gp_hp_max_timer */
    "sym 416d023d 0 2\n"    /* pl_main.c's gp_hp_min */
    "sym e781480b 0 4\n"    /* pl_main.c's gp_hp_min_timer */
    "sym bcfccf0d 0 4\n"    /* pl_main.c's gp_jmark_timer */
    "sym 52cde429 0 2\n"    /* pl_main.c's gp_penalty */
    "sym 579ca987 0 4\n"    /* pl_main.c's gp_penalty_timer */
    "sym 1278d60a 0 2\n"    /* pl_main.c's pl_action_flag */
    "sym ea1b31c6 0 2\n"    /* pl_main.c's vital_rec_flag */
    "sym 304d867b 0 4\n"    /* pl_main.c's vital_rec_timer */
    "sym cbaf7593 0 1\n"    /* ranking.c's rank_dx */
    "sym 46877cc8 0 1\n"    /* ranking.c's rank_dy */
    "sym 3137ebed 0 1\n"    /* ranking.c's rank_kind */
    "sym 473b9fe6 0 1\n"    /* ranking.c's rank_team */
    "sym 39bdd70e 0 16\n"    /* s_play.c's appear_pair */
    "sym 2d185877 0 2\n"    /* s_play.c's hurry_flag */
    "sym bc61e6f8 0 2\n"    /* s_play.c's win_limit_timer */
    "sym 81b4cc1a 0 2\n"    /* s_play.c's win_wait_timer */
    "sym cf72b894 0 64\n"    /* sa_ef.c's sa_flash_vtx */
    "sym 574a2852 0 12\n"    /* scr.c's eye_from */
    "sym 8029ad36 0 2\n"    /* scr.c's eye_last_no */
    "sym 765d0b0b 0 4\n"    /* scr.c's eye_move_cnt */
    "sym 2ed023c4 0 1\n"    /* scr.c's eye_move_flag */
    "sym aa0455b1 0 1\n"    /* scr.c's eye_move_no */
    "sym d218ce86 0 36\n"    /* scr.c's eye_now */
    "sym 2b8cfb70 0 12\n"    /* scr.c's eye_step */
    "sym 9ba3198a 0 4\n"    /* scr.c's scr_demo_in_cnt */
    "sym 05fe2235 0 4\n"    /* scr.c's scr_demo_out_cnt */
    "sym aefad744 0 4\n"    /* scr.c's scr_demo_wait_cnt */
    "sym 366e0cc0 0 4\n"    /* scr.c's scr_wait_cnt */
    "sym 2da7b004 0 12\n"    /* scr.c's target_from */
    "sym a7278208 0 2\n"    /* scr.c's target_last_no */
    "sym 50cc16cd 0 4\n"    /* scr.c's target_move_cnt */
    "sym 7d9fbd5a 0 1\n"    /* scr.c's target_move_flag */
    "sym 9a529f17 0 1\n"    /* scr.c's target_move_no */
    "sym 1bc85c58 0 36\n"    /* scr.c's target_now */
    "sym f42fa3da 0 12\n"    /* scr.c's target_step */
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
    "sym 3d28ed09 0 66\n"    /* select.c's sel_use_tbl */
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
    "nosum sym 3fca50a7 0 4\n"    /* sys_trans.c's str2_cnt */
    "nosum sym fb15fa09 0 4\n"    /* sys_trans.c's str_cnt */
    "sym 77cd0e4c 0 4\n"    /* sys_trans.c's trans2_cnt */
    "sym 324f96ac 0 4\n"    /* sys_trans.c's trans_cnt */
    "sym cf725f05 0 64\n"    /* sys_trans.c's trans_tbl */
    "sym 377a338e 0 4\n"    /* system.c's gd_drv_req */
    "sym e1339940 0 4\n"    /* system.c's play_now */
    "sym 625d6757 0 8\n"    /* system.c's rec_cnt */
    "sym 30c29091 0 4\n"    /* system.c's rec_frame */
    "sym d9850e6c 0 1\n"    /* train_menu.c's cmd_top */
    "sym f908dcde 0 1\n"    /* train_menu.c's cmd_wait */
    "sym 8318dd2d 0 4\n"    /* vib.c's vib_num */
    "sym 2ffff023 0 2\n"    /* vib.c's vib_ok */
    "sym ff357d43 0 4\n"    /* vib.c's vib_pow */
    "sym 8bdbc4b3 0 6\n"    /* vib.c's vib_unit */
    "sym 5957b7ce 0 4\n"    /* vm_point.c's replay_over */
    "sym 0d9e74a1 0 704\n"    /* vms.c's vms_slot */
    "sym e9a41b80 0 2\n"    /* win_mes.c's mes_kind */
    "sym c2cd08ce 0 12\n"    /* win_mes.c's scene_eye */
    "sym e16009c8 0 4\n"    /* win_mes.c's scene_fov */
    "sym 11d878d0 0 4\n"    /* win_mes.c's scene_roll */
    "sym 067f69f0 0 4\n"    /* win_mes.c's scene_shift_x */
    "sym 942eb522 0 12\n"    /* win_mes.c's scene_target */
    "nosum sym e8424af6 0 4\n"    /* win_mes.c's win_mes_lines */
    "nosum sym b239bb43 0 4\n"    /* win_mes.c's win_mes_tbl */
    "sym 38431210 0 4\n"    /* win_mes.c's win_score_step */
    "sym 8b0e39d7 0 32\n"    /* work.c's CS_Gmkey_Work */
    "sym 8a96f2d3 0 80\n"    /* work.c's CS_Option_Work */
    "sym 910b298c 0 36\n"    /* work.c's CS_Pause_Work */
    "sym d15b64c8 0 16\n"    /* work.c's CS_Train_Work */
    "sym 4a888f3a 0 240\n"    /* work.c's Csw */
    "sym eff98b3c 0 120\n"    /* work.c's Global_work */
    "nosum sym eff98b3c 78 4\n"
    "sym eff98b3c 7C 96\n"
    "nosum sym eff98b3c DC 20\n"
    "sym eff98b3c F0 328\n"
    "nosum sym eff98b3c 238 4\n"
    "sym eff98b3c 23C 96\n"
    "nosum sym eff98b3c 29C 20\n"
    "sym eff98b3c 2B0 328\n"
    "nosum sym eff98b3c 3F8 4\n"
    "sym eff98b3c 3FC 96\n"
    "nosum sym eff98b3c 45C 20\n"
    "sym eff98b3c 470 328\n"
    "nosum sym eff98b3c 5B8 4\n"
    "sym eff98b3c 5BC 96\n"
    "nosum sym eff98b3c 61C 20\n"
    "sym eff98b3c 630 328\n"
    "nosum sym eff98b3c 778 4\n"
    "sym eff98b3c 77C 96\n"
    "nosum sym eff98b3c 7DC 20\n"
    "sym eff98b3c 7F0 328\n"
    "nosum sym eff98b3c 938 4\n"
    "sym eff98b3c 93C 96\n"
    "nosum sym eff98b3c 99C 20\n"
    "sym eff98b3c 9B0 328\n"
    "nosum sym eff98b3c AF8 4\n"
    "sym eff98b3c AFC 96\n"
    "nosum sym eff98b3c B5C 20\n"
    "sym eff98b3c B70 328\n"
    "nosum sym eff98b3c CB8 4\n"
    "sym eff98b3c CBC 96\n"
    "nosum sym eff98b3c D1C 20\n"
    "sym eff98b3c D30 328\n"
    "nosum sym eff98b3c E78 4\n"
    "sym eff98b3c E7C 96\n"
    "nosum sym eff98b3c EDC 20\n"
    "sym eff98b3c EF0 328\n"
    "nosum sym eff98b3c 1038 4\n"
    "sym eff98b3c 103C 96\n"
    "nosum sym eff98b3c 109C 20\n"
    "sym eff98b3c 10B0 328\n"
    "nosum sym eff98b3c 11F8 4\n"
    "sym eff98b3c 11FC 96\n"
    "nosum sym eff98b3c 125C 20\n"
    "sym eff98b3c 1270 328\n"
    "nosum sym eff98b3c 13B8 4\n"
    "sym eff98b3c 13BC 96\n"
    "nosum sym eff98b3c 141C 20\n"
    "sym eff98b3c 1430 328\n"
    "nosum sym eff98b3c 1578 4\n"
    "sym eff98b3c 157C 96\n"
    "nosum sym eff98b3c 15DC 20\n"
    "sym eff98b3c 15F0 328\n"
    "nosum sym eff98b3c 1738 4\n"
    "sym eff98b3c 173C 96\n"
    "nosum sym eff98b3c 179C 20\n"
    "sym eff98b3c 17B0 328\n"
    "nosum sym eff98b3c 18F8 4\n"
    "sym eff98b3c 18FC 96\n"
    "nosum sym eff98b3c 195C 20\n"
    "sym eff98b3c 1970 328\n"
    "nosum sym eff98b3c 1AB8 4\n"
    "sym eff98b3c 1ABC 96\n"
    "nosum sym eff98b3c 1B1C 20\n"
    "sym eff98b3c 1B30 328\n"
    "nosum sym eff98b3c 1C78 4\n"
    "sym eff98b3c 1C7C 96\n"
    "nosum sym eff98b3c 1CDC 20\n"
    "sym eff98b3c 1CF0 328\n"
    "nosum sym eff98b3c 1E38 4\n"
    "sym eff98b3c 1E3C 96\n"
    "nosum sym eff98b3c 1E9C 20\n"
    "sym eff98b3c 1EB0 328\n"
    "nosum sym eff98b3c 1FF8 4\n"
    "sym eff98b3c 1FFC 96\n"
    "nosum sym eff98b3c 205C 20\n"
    "sym eff98b3c 2070 328\n"
    "nosum sym eff98b3c 21B8 4\n"
    "sym eff98b3c 21BC 96\n"
    "nosum sym eff98b3c 221C 20\n"
    "sym eff98b3c 2230 328\n"
    "nosum sym eff98b3c 2378 4\n"
    "sym eff98b3c 237C 96\n"
    "nosum sym eff98b3c 23DC 20\n"
    "sym eff98b3c 23F0 328\n"
    "nosum sym eff98b3c 2538 4\n"
    "sym eff98b3c 253C 96\n"
    "nosum sym eff98b3c 259C 20\n"
    "sym eff98b3c 25B0 328\n"
    "nosum sym eff98b3c 26F8 4\n"
    "sym eff98b3c 26FC 96\n"
    "nosum sym eff98b3c 275C 20\n"
    "sym eff98b3c 2770 328\n"
    "nosum sym eff98b3c 28B8 4\n"
    "sym eff98b3c 28BC 96\n"
    "nosum sym eff98b3c 291C 20\n"
    "sym eff98b3c 2930 328\n"
    "nosum sym eff98b3c 2A78 4\n"
    "sym eff98b3c 2A7C 96\n"
    "nosum sym eff98b3c 2ADC 20\n"
    "sym eff98b3c 2AF0 328\n"
    "nosum sym eff98b3c 2C38 4\n"
    "sym eff98b3c 2C3C 96\n"
    "nosum sym eff98b3c 2C9C 20\n"
    "sym eff98b3c 2CB0 328\n"
    "nosum sym eff98b3c 2DF8 4\n"
    "sym eff98b3c 2DFC 96\n"
    "nosum sym eff98b3c 2E5C 20\n"
    "sym eff98b3c 2E70 328\n"
    "nosum sym eff98b3c 2FB8 4\n"
    "sym eff98b3c 2FBC 96\n"
    "nosum sym eff98b3c 301C 20\n"
    "sym eff98b3c 3030 328\n"
    "nosum sym eff98b3c 3178 4\n"
    "sym eff98b3c 317C 96\n"
    "nosum sym eff98b3c 31DC 20\n"
    "sym eff98b3c 31F0 328\n"
    "nosum sym eff98b3c 3338 4\n"
    "sym eff98b3c 333C 96\n"
    "nosum sym eff98b3c 339C 20\n"
    "sym eff98b3c 33B0 328\n"
    "nosum sym eff98b3c 34F8 4\n"
    "sym eff98b3c 34FC 96\n"
    "nosum sym eff98b3c 355C 20\n"
    "sym eff98b3c 3570 328\n"
    "nosum sym eff98b3c 36B8 4\n"
    "sym eff98b3c 36BC 96\n"
    "nosum sym eff98b3c 371C 20\n"
    "sym eff98b3c 3730 328\n"
    "nosum sym eff98b3c 3878 4\n"
    "sym eff98b3c 387C 96\n"
    "nosum sym eff98b3c 38DC 20\n"
    "sym eff98b3c 38F0 328\n"
    "nosum sym eff98b3c 3A38 4\n"
    "sym eff98b3c 3A3C 96\n"
    "nosum sym eff98b3c 3A9C 20\n"
    "sym eff98b3c 3AB0 328\n"
    "nosum sym eff98b3c 3BF8 4\n"
    "sym eff98b3c 3BFC 96\n"
    "nosum sym eff98b3c 3C5C 20\n"
    "sym eff98b3c 3C70 328\n"
    "nosum sym eff98b3c 3DB8 4\n"
    "sym eff98b3c 3DBC 96\n"
    "nosum sym eff98b3c 3E1C 20\n"
    "sym eff98b3c 3E30 328\n"
    "nosum sym eff98b3c 3F78 4\n"
    "sym eff98b3c 3F7C 96\n"
    "nosum sym eff98b3c 3FDC 20\n"
    "sym eff98b3c 3FF0 328\n"
    "nosum sym eff98b3c 4138 4\n"
    "sym eff98b3c 413C 96\n"
    "nosum sym eff98b3c 419C 20\n"
    "sym eff98b3c 41B0 328\n"
    "nosum sym eff98b3c 42F8 4\n"
    "sym eff98b3c 42FC 96\n"
    "nosum sym eff98b3c 435C 20\n"
    "sym eff98b3c 4370 328\n"
    "nosum sym eff98b3c 44B8 4\n"
    "sym eff98b3c 44BC 96\n"
    "nosum sym eff98b3c 451C 20\n"
    "sym eff98b3c 4530 328\n"
    "nosum sym eff98b3c 4678 4\n"
    "sym eff98b3c 467C 96\n"
    "nosum sym eff98b3c 46DC 20\n"
    "sym eff98b3c 46F0 328\n"
    "nosum sym eff98b3c 4838 4\n"
    "sym eff98b3c 483C 96\n"
    "nosum sym eff98b3c 489C 20\n"
    "sym eff98b3c 48B0 328\n"
    "nosum sym eff98b3c 49F8 4\n"
    "sym eff98b3c 49FC 96\n"
    "nosum sym eff98b3c 4A5C 20\n"
    "sym eff98b3c 4A70 328\n"
    "nosum sym eff98b3c 4BB8 4\n"
    "sym eff98b3c 4BBC 96\n"
    "nosum sym eff98b3c 4C1C 20\n"
    "sym eff98b3c 4C30 328\n"
    "nosum sym eff98b3c 4D78 4\n"
    "sym eff98b3c 4D7C 96\n"
    "nosum sym eff98b3c 4DDC 20\n"
    "sym eff98b3c 4DF0 328\n"
    "nosum sym eff98b3c 4F38 4\n"
    "sym eff98b3c 4F3C 96\n"
    "nosum sym eff98b3c 4F9C 20\n"
    "sym eff98b3c 4FB0 328\n"
    "nosum sym eff98b3c 50F8 4\n"
    "sym eff98b3c 50FC 96\n"
    "nosum sym eff98b3c 515C 20\n"
    "sym eff98b3c 5170 328\n"
    "nosum sym eff98b3c 52B8 4\n"
    "sym eff98b3c 52BC 96\n"
    "nosum sym eff98b3c 531C 20\n"
    "sym eff98b3c 5330 328\n"
    "nosum sym eff98b3c 5478 4\n"
    "sym eff98b3c 547C 96\n"
    "nosum sym eff98b3c 54DC 20\n"
    "sym eff98b3c 54F0 328\n"
    "nosum sym eff98b3c 5638 4\n"
    "sym eff98b3c 563C 96\n"
    "nosum sym eff98b3c 569C 20\n"
    "sym eff98b3c 56B0 328\n"
    "nosum sym eff98b3c 57F8 4\n"
    "sym eff98b3c 57FC 96\n"
    "nosum sym eff98b3c 585C 20\n"
    "sym eff98b3c 5870 328\n"
    "nosum sym eff98b3c 59B8 4\n"
    "sym eff98b3c 59BC 96\n"
    "nosum sym eff98b3c 5A1C 20\n"
    "sym eff98b3c 5A30 328\n"
    "nosum sym eff98b3c 5B78 4\n"
    "sym eff98b3c 5B7C 96\n"
    "nosum sym eff98b3c 5BDC 20\n"
    "sym eff98b3c 5BF0 328\n"
    "nosum sym eff98b3c 5D38 4\n"
    "sym eff98b3c 5D3C 96\n"
    "nosum sym eff98b3c 5D9C 20\n"
    "sym eff98b3c 5DB0 328\n"
    "nosum sym eff98b3c 5EF8 4\n"
    "sym eff98b3c 5EFC 96\n"
    "nosum sym eff98b3c 5F5C 20\n"
    "sym eff98b3c 5F70 328\n"
    "nosum sym eff98b3c 60B8 4\n"
    "sym eff98b3c 60BC 96\n"
    "nosum sym eff98b3c 611C 20\n"
    "sym eff98b3c 6130 328\n"
    "nosum sym eff98b3c 6278 4\n"
    "sym eff98b3c 627C 96\n"
    "nosum sym eff98b3c 62DC 20\n"
    "sym eff98b3c 62F0 328\n"
    "nosum sym eff98b3c 6438 4\n"
    "sym eff98b3c 643C 96\n"
    "nosum sym eff98b3c 649C 20\n"
    "sym eff98b3c 64B0 328\n"
    "nosum sym eff98b3c 65F8 4\n"
    "sym eff98b3c 65FC 96\n"
    "nosum sym eff98b3c 665C 20\n"
    "sym eff98b3c 6670 328\n"
    "nosum sym eff98b3c 67B8 4\n"
    "sym eff98b3c 67BC 96\n"
    "nosum sym eff98b3c 681C 20\n"
    "sym eff98b3c 6830 328\n"
    "nosum sym eff98b3c 6978 4\n"
    "sym eff98b3c 697C 96\n"
    "nosum sym eff98b3c 69DC 20\n"
    "sym eff98b3c 69F0 328\n"
    "nosum sym eff98b3c 6B38 4\n"
    "sym eff98b3c 6B3C 96\n"
    "nosum sym eff98b3c 6B9C 20\n"
    "sym eff98b3c 6BB0 328\n"
    "nosum sym eff98b3c 6CF8 4\n"
    "sym eff98b3c 6CFC 96\n"
    "nosum sym eff98b3c 6D5C 20\n"
    "sym eff98b3c 6D70 328\n"
    "nosum sym eff98b3c 6EB8 4\n"
    "sym eff98b3c 6EBC 96\n"
    "nosum sym eff98b3c 6F1C 20\n"
    "sym eff98b3c 6F30 328\n"
    "nosum sym eff98b3c 7078 4\n"
    "sym eff98b3c 707C 96\n"
    "nosum sym eff98b3c 70DC 20\n"
    "sym eff98b3c 70F0 328\n"
    "nosum sym eff98b3c 7238 4\n"
    "sym eff98b3c 723C 96\n"
    "nosum sym eff98b3c 729C 20\n"
    "sym eff98b3c 72B0 328\n"
    "nosum sym eff98b3c 73F8 4\n"
    "sym eff98b3c 73FC 96\n"
    "nosum sym eff98b3c 745C 20\n"
    "sym eff98b3c 7470 328\n"
    "nosum sym eff98b3c 75B8 4\n"
    "sym eff98b3c 75BC 96\n"
    "nosum sym eff98b3c 761C 20\n"
    "sym eff98b3c 7630 328\n"
    "nosum sym eff98b3c 7778 4\n"
    "sym eff98b3c 777C 96\n"
    "nosum sym eff98b3c 77DC 20\n"
    "sym eff98b3c 77F0 328\n"
    "nosum sym eff98b3c 7938 4\n"
    "sym eff98b3c 793C 96\n"
    "nosum sym eff98b3c 799C 20\n"
    "sym eff98b3c 79B0 328\n"
    "nosum sym eff98b3c 7AF8 4\n"
    "sym eff98b3c 7AFC 96\n"
    "nosum sym eff98b3c 7B5C 20\n"
    "sym eff98b3c 7B70 328\n"
    "nosum sym eff98b3c 7CB8 4\n"
    "sym eff98b3c 7CBC 96\n"
    "nosum sym eff98b3c 7D1C 20\n"
    "sym eff98b3c 7D30 328\n"
    "nosum sym eff98b3c 7E78 4\n"
    "sym eff98b3c 7E7C 96\n"
    "nosum sym eff98b3c 7EDC 20\n"
    "sym eff98b3c 7EF0 328\n"
    "nosum sym eff98b3c 8038 4\n"
    "sym eff98b3c 803C 96\n"
    "nosum sym eff98b3c 809C 20\n"
    "sym eff98b3c 80B0 328\n"
    "nosum sym eff98b3c 81F8 4\n"
    "sym eff98b3c 81FC 96\n"
    "nosum sym eff98b3c 825C 20\n"
    "sym eff98b3c 8270 328\n"
    "nosum sym eff98b3c 83B8 4\n"
    "sym eff98b3c 83BC 96\n"
    "nosum sym eff98b3c 841C 20\n"
    "sym eff98b3c 8430 328\n"
    "nosum sym eff98b3c 8578 4\n"
    "sym eff98b3c 857C 96\n"
    "nosum sym eff98b3c 85DC 20\n"
    "sym eff98b3c 85F0 328\n"
    "nosum sym eff98b3c 8738 4\n"
    "sym eff98b3c 873C 96\n"
    "nosum sym eff98b3c 879C 20\n"
    "sym eff98b3c 87B0 328\n"
    "nosum sym eff98b3c 88F8 4\n"
    "sym eff98b3c 88FC 96\n"
    "nosum sym eff98b3c 895C 20\n"
    "sym eff98b3c 8970 328\n"
    "nosum sym eff98b3c 8AB8 4\n"
    "sym eff98b3c 8ABC 96\n"
    "nosum sym eff98b3c 8B1C 20\n"
    "sym eff98b3c 8B30 328\n"
    "nosum sym eff98b3c 8C78 4\n"
    "sym eff98b3c 8C7C 96\n"
    "nosum sym eff98b3c 8CDC 20\n"
    "sym eff98b3c 8CF0 328\n"
    "nosum sym eff98b3c 8E38 4\n"
    "sym eff98b3c 8E3C 96\n"
    "nosum sym eff98b3c 8E9C 20\n"
    "sym eff98b3c 8EB0 328\n"
    "nosum sym eff98b3c 8FF8 4\n"
    "sym eff98b3c 8FFC 96\n"
    "nosum sym eff98b3c 905C 20\n"
    "sym eff98b3c 9070 328\n"
    "nosum sym eff98b3c 91B8 4\n"
    "sym eff98b3c 91BC 96\n"
    "nosum sym eff98b3c 921C 20\n"
    "sym eff98b3c 9230 328\n"
    "nosum sym eff98b3c 9378 4\n"
    "sym eff98b3c 937C 96\n"
    "nosum sym eff98b3c 93DC 20\n"
    "sym eff98b3c 93F0 328\n"
    "nosum sym eff98b3c 9538 4\n"
    "sym eff98b3c 953C 96\n"
    "nosum sym eff98b3c 959C 20\n"
    "sym eff98b3c 95B0 328\n"
    "nosum sym eff98b3c 96F8 4\n"
    "sym eff98b3c 96FC 96\n"
    "nosum sym eff98b3c 975C 20\n"
    "sym eff98b3c 9770 328\n"
    "nosum sym eff98b3c 98B8 4\n"
    "sym eff98b3c 98BC 96\n"
    "nosum sym eff98b3c 991C 20\n"
    "sym eff98b3c 9930 328\n"
    "nosum sym eff98b3c 9A78 4\n"
    "sym eff98b3c 9A7C 96\n"
    "nosum sym eff98b3c 9ADC 20\n"
    "sym eff98b3c 9AF0 328\n"
    "nosum sym eff98b3c 9C38 4\n"
    "sym eff98b3c 9C3C 96\n"
    "nosum sym eff98b3c 9C9C 20\n"
    "sym eff98b3c 9CB0 328\n"
    "nosum sym eff98b3c 9DF8 4\n"
    "sym eff98b3c 9DFC 96\n"
    "nosum sym eff98b3c 9E5C 20\n"
    "sym eff98b3c 9E70 328\n"
    "nosum sym eff98b3c 9FB8 4\n"
    "sym eff98b3c 9FBC 96\n"
    "nosum sym eff98b3c A01C 20\n"
    "sym eff98b3c A030 328\n"
    "nosum sym eff98b3c A178 4\n"
    "sym eff98b3c A17C 96\n"
    "nosum sym eff98b3c A1DC 20\n"
    "sym eff98b3c A1F0 328\n"
    "nosum sym eff98b3c A338 4\n"
    "sym eff98b3c A33C 96\n"
    "nosum sym eff98b3c A39C 20\n"
    "sym eff98b3c A3B0 328\n"
    "nosum sym eff98b3c A4F8 4\n"
    "sym eff98b3c A4FC 96\n"
    "nosum sym eff98b3c A55C 20\n"
    "sym eff98b3c A570 328\n"
    "nosum sym eff98b3c A6B8 4\n"
    "sym eff98b3c A6BC 96\n"
    "nosum sym eff98b3c A71C 20\n"
    "sym eff98b3c A730 328\n"
    "nosum sym eff98b3c A878 4\n"
    "sym eff98b3c A87C 96\n"
    "nosum sym eff98b3c A8DC 20\n"
    "sym eff98b3c A8F0 328\n"
    "nosum sym eff98b3c AA38 4\n"
    "sym eff98b3c AA3C 96\n"
    "nosum sym eff98b3c AA9C 20\n"
    "sym eff98b3c AAB0 328\n"
    "nosum sym eff98b3c ABF8 4\n"
    "sym eff98b3c ABFC 96\n"
    "nosum sym eff98b3c AC5C 20\n"
    "sym eff98b3c AC70 328\n"
    "nosum sym eff98b3c ADB8 4\n"
    "sym eff98b3c ADBC 96\n"
    "nosum sym eff98b3c AE1C 20\n"
    "sym eff98b3c AE30 328\n"
    "nosum sym eff98b3c AF78 4\n"
    "sym eff98b3c AF7C 96\n"
    "nosum sym eff98b3c AFDC 20\n"
    "sym eff98b3c AFF0 328\n"
    "nosum sym eff98b3c B138 4\n"
    "sym eff98b3c B13C 96\n"
    "nosum sym eff98b3c B19C 20\n"
    "sym eff98b3c B1B0 328\n"
    "nosum sym eff98b3c B2F8 4\n"
    "sym eff98b3c B2FC 96\n"
    "nosum sym eff98b3c B35C 20\n"
    "sym eff98b3c B370 328\n"
    "nosum sym eff98b3c B4B8 4\n"
    "sym eff98b3c B4BC 96\n"
    "nosum sym eff98b3c B51C 20\n"
    "sym eff98b3c B530 328\n"
    "nosum sym eff98b3c B678 4\n"
    "sym eff98b3c B67C 96\n"
    "nosum sym eff98b3c B6DC 20\n"
    "sym eff98b3c B6F0 328\n"
    "nosum sym eff98b3c B838 4\n"
    "sym eff98b3c B83C 96\n"
    "nosum sym eff98b3c B89C 20\n"
    "sym eff98b3c B8B0 328\n"
    "nosum sym eff98b3c B9F8 4\n"
    "sym eff98b3c B9FC 96\n"
    "nosum sym eff98b3c BA5C 20\n"
    "sym eff98b3c BA70 328\n"
    "nosum sym eff98b3c BBB8 4\n"
    "sym eff98b3c BBBC 96\n"
    "nosum sym eff98b3c BC1C 20\n"
    "sym eff98b3c BC30 328\n"
    "nosum sym eff98b3c BD78 4\n"
    "sym eff98b3c BD7C 96\n"
    "nosum sym eff98b3c BDDC 20\n"
    "sym eff98b3c BDF0 328\n"
    "nosum sym eff98b3c BF38 4\n"
    "sym eff98b3c BF3C 96\n"
    "nosum sym eff98b3c BF9C 20\n"
    "sym eff98b3c BFB0 328\n"
    "nosum sym eff98b3c C0F8 4\n"
    "sym eff98b3c C0FC 96\n"
    "nosum sym eff98b3c C15C 20\n"
    "sym eff98b3c C170 328\n"
    "nosum sym eff98b3c C2B8 4\n"
    "sym eff98b3c C2BC 96\n"
    "nosum sym eff98b3c C31C 20\n"
    "sym eff98b3c C330 328\n"
    "nosum sym eff98b3c C478 4\n"
    "sym eff98b3c C47C 96\n"
    "nosum sym eff98b3c C4DC 20\n"
    "sym eff98b3c C4F0 328\n"
    "nosum sym eff98b3c C638 4\n"
    "sym eff98b3c C63C 96\n"
    "nosum sym eff98b3c C69C 20\n"
    "sym eff98b3c C6B0 328\n"
    "nosum sym eff98b3c C7F8 4\n"
    "sym eff98b3c C7FC 96\n"
    "nosum sym eff98b3c C85C 20\n"
    "sym eff98b3c C870 328\n"
    "nosum sym eff98b3c C9B8 4\n"
    "sym eff98b3c C9BC 96\n"
    "nosum sym eff98b3c CA1C 20\n"
    "sym eff98b3c CA30 328\n"
    "nosum sym eff98b3c CB78 4\n"
    "sym eff98b3c CB7C 96\n"
    "nosum sym eff98b3c CBDC 20\n"
    "sym eff98b3c CBF0 328\n"
    "nosum sym eff98b3c CD38 4\n"
    "sym eff98b3c CD3C 96\n"
    "nosum sym eff98b3c CD9C 20\n"
    "sym eff98b3c CDB0 328\n"
    "nosum sym eff98b3c CEF8 4\n"
    "sym eff98b3c CEFC 96\n"
    "nosum sym eff98b3c CF5C 20\n"
    "sym eff98b3c CF70 328\n"
    "nosum sym eff98b3c D0B8 4\n"
    "sym eff98b3c D0BC 96\n"
    "nosum sym eff98b3c D11C 20\n"
    "sym eff98b3c D130 328\n"
    "nosum sym eff98b3c D278 4\n"
    "sym eff98b3c D27C 96\n"
    "nosum sym eff98b3c D2DC 20\n"
    "sym eff98b3c D2F0 328\n"
    "nosum sym eff98b3c D438 4\n"
    "sym eff98b3c D43C 96\n"
    "nosum sym eff98b3c D49C 20\n"
    "sym eff98b3c D4B0 328\n"
    "nosum sym eff98b3c D5F8 4\n"
    "sym eff98b3c D5FC 96\n"
    "nosum sym eff98b3c D65C 20\n"
    "sym eff98b3c D670 328\n"
    "nosum sym eff98b3c D7B8 4\n"
    "sym eff98b3c D7BC 96\n"
    "nosum sym eff98b3c D81C 20\n"
    "sym eff98b3c D830 328\n"
    "nosum sym eff98b3c D978 4\n"
    "sym eff98b3c D97C 96\n"
    "nosum sym eff98b3c D9DC 20\n"
    "sym eff98b3c D9F0 328\n"
    "nosum sym eff98b3c DB38 4\n"
    "sym eff98b3c DB3C 96\n"
    "nosum sym eff98b3c DB9C 20\n"
    "sym eff98b3c DBB0 328\n"
    "nosum sym eff98b3c DCF8 4\n"
    "sym eff98b3c DCFC 96\n"
    "nosum sym eff98b3c DD5C 20\n"
    "sym eff98b3c DD70 328\n"
    "nosum sym eff98b3c DEB8 4\n"
    "sym eff98b3c DEBC 96\n"
    "nosum sym eff98b3c DF1C 20\n"
    "sym eff98b3c DF30 328\n"
    "nosum sym eff98b3c E078 4\n"
    "sym eff98b3c E07C 96\n"
    "nosum sym eff98b3c E0DC 20\n"
    "sym eff98b3c E0F0 328\n"
    "nosum sym eff98b3c E238 4\n"
    "sym eff98b3c E23C 96\n"
    "nosum sym eff98b3c E29C 20\n"
    "sym eff98b3c E2B0 328\n"
    "nosum sym eff98b3c E3F8 4\n"
    "sym eff98b3c E3FC 96\n"
    "nosum sym eff98b3c E45C 20\n"
    "sym eff98b3c E470 328\n"
    "nosum sym eff98b3c E5B8 4\n"
    "sym eff98b3c E5BC 96\n"
    "nosum sym eff98b3c E61C 20\n"
    "sym eff98b3c E630 328\n"
    "nosum sym eff98b3c E778 4\n"
    "sym eff98b3c E77C 96\n"
    "nosum sym eff98b3c E7DC 20\n"
    "sym eff98b3c E7F0 328\n"
    "nosum sym eff98b3c E938 4\n"
    "sym eff98b3c E93C 96\n"
    "nosum sym eff98b3c E99C 20\n"
    "sym eff98b3c E9B0 328\n"
    "nosum sym eff98b3c EAF8 4\n"
    "sym eff98b3c EAFC 96\n"
    "nosum sym eff98b3c EB5C 20\n"
    "sym eff98b3c EB70 328\n"
    "nosum sym eff98b3c ECB8 4\n"
    "sym eff98b3c ECBC 96\n"
    "nosum sym eff98b3c ED1C 20\n"
    "sym eff98b3c ED30 328\n"
    "nosum sym eff98b3c EE78 4\n"
    "sym eff98b3c EE7C 96\n"
    "nosum sym eff98b3c EEDC 20\n"
    "sym eff98b3c EEF0 328\n"
    "nosum sym eff98b3c F038 4\n"
    "sym eff98b3c F03C 96\n"
    "nosum sym eff98b3c F09C 20\n"
    "sym eff98b3c F0B0 328\n"
    "nosum sym eff98b3c F1F8 4\n"
    "sym eff98b3c F1FC 96\n"
    "nosum sym eff98b3c F25C 20\n"
    "sym eff98b3c F270 328\n"
    "nosum sym eff98b3c F3B8 4\n"
    "sym eff98b3c F3BC 96\n"
    "nosum sym eff98b3c F41C 20\n"
    "sym eff98b3c F430 328\n"
    "nosum sym eff98b3c F578 4\n"
    "sym eff98b3c F57C 96\n"
    "nosum sym eff98b3c F5DC 20\n"
    "sym eff98b3c F5F0 328\n"
    "nosum sym eff98b3c F738 4\n"
    "sym eff98b3c F73C 96\n"
    "nosum sym eff98b3c F79C 20\n"
    "sym eff98b3c F7B0 328\n"
    "nosum sym eff98b3c F8F8 4\n"
    "sym eff98b3c F8FC 96\n"
    "nosum sym eff98b3c F95C 20\n"
    "sym eff98b3c F970 328\n"
    "nosum sym eff98b3c FAB8 4\n"
    "sym eff98b3c FABC 96\n"
    "nosum sym eff98b3c FB1C 20\n"
    "sym eff98b3c FB30 328\n"
    "nosum sym eff98b3c FC78 4\n"
    "sym eff98b3c FC7C 96\n"
    "nosum sym eff98b3c FCDC 20\n"
    "sym eff98b3c FCF0 328\n"
    "nosum sym eff98b3c FE38 4\n"
    "sym eff98b3c FE3C 96\n"
    "nosum sym eff98b3c FE9C 20\n"
    "sym eff98b3c FEB0 328\n"
    "nosum sym eff98b3c FFF8 4\n"
    "sym eff98b3c FFFC 96\n"
    "nosum sym eff98b3c 1005C 20\n"
    "sym eff98b3c 10070 328\n"
    "nosum sym eff98b3c 101B8 4\n"
    "sym eff98b3c 101BC 96\n"
    "nosum sym eff98b3c 1021C 20\n"
    "sym eff98b3c 10230 328\n"
    "nosum sym eff98b3c 10378 4\n"
    "sym eff98b3c 1037C 96\n"
    "nosum sym eff98b3c 103DC 20\n"
    "sym eff98b3c 103F0 328\n"
    "nosum sym eff98b3c 10538 4\n"
    "sym eff98b3c 1053C 96\n"
    "nosum sym eff98b3c 1059C 20\n"
    "sym eff98b3c 105B0 328\n"
    "nosum sym eff98b3c 106F8 4\n"
    "sym eff98b3c 106FC 96\n"
    "nosum sym eff98b3c 1075C 20\n"
    "sym eff98b3c 10770 328\n"
    "nosum sym eff98b3c 108B8 4\n"
    "sym eff98b3c 108BC 96\n"
    "nosum sym eff98b3c 1091C 20\n"
    "sym eff98b3c 10930 328\n"
    "nosum sym eff98b3c 10A78 4\n"
    "sym eff98b3c 10A7C 96\n"
    "nosum sym eff98b3c 10ADC 20\n"
    "sym eff98b3c 10AF0 328\n"
    "nosum sym eff98b3c 10C38 4\n"
    "sym eff98b3c 10C3C 96\n"
    "nosum sym eff98b3c 10C9C 20\n"
    "sym eff98b3c 10CB0 328\n"
    "nosum sym eff98b3c 10DF8 4\n"
    "sym eff98b3c 10DFC 96\n"
    "nosum sym eff98b3c 10E5C 20\n"
    "sym eff98b3c 10E70 328\n"
    "nosum sym eff98b3c 10FB8 4\n"
    "sym eff98b3c 10FBC 96\n"
    "nosum sym eff98b3c 1101C 20\n"
    "sym eff98b3c 11030 328\n"
    "nosum sym eff98b3c 11178 4\n"
    "sym eff98b3c 1117C 96\n"
    "nosum sym eff98b3c 111DC 20\n"
    "sym eff98b3c 111F0 328\n"
    "nosum sym eff98b3c 11338 4\n"
    "sym eff98b3c 1133C 96\n"
    "nosum sym eff98b3c 1139C 20\n"
    "sym eff98b3c 113B0 328\n"
    "nosum sym eff98b3c 114F8 4\n"
    "sym eff98b3c 114FC 96\n"
    "nosum sym eff98b3c 1155C 20\n"
    "sym eff98b3c 11570 328\n"
    "nosum sym eff98b3c 116B8 4\n"
    "sym eff98b3c 116BC 96\n"
    "nosum sym eff98b3c 1171C 20\n"
    "sym eff98b3c 11730 328\n"
    "nosum sym eff98b3c 11878 4\n"
    "sym eff98b3c 1187C 96\n"
    "nosum sym eff98b3c 118DC 20\n"
    "sym eff98b3c 118F0 328\n"
    "nosum sym eff98b3c 11A38 4\n"
    "sym eff98b3c 11A3C 96\n"
    "nosum sym eff98b3c 11A9C 20\n"
    "sym eff98b3c 11AB0 328\n"
    "nosum sym eff98b3c 11BF8 4\n"
    "sym eff98b3c 11BFC 96\n"
    "nosum sym eff98b3c 11C5C 20\n"
    "sym eff98b3c 11C70 328\n"
    "nosum sym eff98b3c 11DB8 4\n"
    "sym eff98b3c 11DBC 96\n"
    "nosum sym eff98b3c 11E1C 20\n"
    "sym eff98b3c 11E30 328\n"
    "nosum sym eff98b3c 11F78 4\n"
    "sym eff98b3c 11F7C 96\n"
    "nosum sym eff98b3c 11FDC 20\n"
    "sym eff98b3c 11FF0 328\n"
    "nosum sym eff98b3c 12138 4\n"
    "sym eff98b3c 1213C 96\n"
    "nosum sym eff98b3c 1219C 20\n"
    "sym eff98b3c 121B0 328\n"
    "nosum sym eff98b3c 122F8 4\n"
    "sym eff98b3c 122FC 96\n"
    "nosum sym eff98b3c 1235C 20\n"
    "sym eff98b3c 12370 328\n"
    "nosum sym eff98b3c 124B8 4\n"
    "sym eff98b3c 124BC 96\n"
    "nosum sym eff98b3c 1251C 20\n"
    "sym eff98b3c 12530 328\n"
    "nosum sym eff98b3c 12678 4\n"
    "sym eff98b3c 1267C 96\n"
    "nosum sym eff98b3c 126DC 20\n"
    "sym eff98b3c 126F0 328\n"
    "nosum sym eff98b3c 12838 4\n"
    "sym eff98b3c 1283C 96\n"
    "nosum sym eff98b3c 1289C 20\n"
    "sym eff98b3c 128B0 328\n"
    "nosum sym eff98b3c 129F8 4\n"
    "sym eff98b3c 129FC 96\n"
    "nosum sym eff98b3c 12A5C 20\n"
    "sym eff98b3c 12A70 328\n"
    "nosum sym eff98b3c 12BB8 4\n"
    "sym eff98b3c 12BBC 96\n"
    "nosum sym eff98b3c 12C1C 20\n"
    "sym eff98b3c 12C30 328\n"
    "nosum sym eff98b3c 12D78 4\n"
    "sym eff98b3c 12D7C 96\n"
    "nosum sym eff98b3c 12DDC 20\n"
    "sym eff98b3c 12DF0 328\n"
    "nosum sym eff98b3c 12F38 4\n"
    "sym eff98b3c 12F3C 96\n"
    "nosum sym eff98b3c 12F9C 20\n"
    "sym eff98b3c 12FB0 328\n"
    "nosum sym eff98b3c 130F8 4\n"
    "sym eff98b3c 130FC 96\n"
    "nosum sym eff98b3c 1315C 20\n"
    "sym eff98b3c 13170 328\n"
    "nosum sym eff98b3c 132B8 4\n"
    "sym eff98b3c 132BC 96\n"
    "nosum sym eff98b3c 1331C 20\n"
    "sym eff98b3c 13330 328\n"
    "nosum sym eff98b3c 13478 4\n"
    "sym eff98b3c 1347C 96\n"
    "nosum sym eff98b3c 134DC 20\n"
    "sym eff98b3c 134F0 328\n"
    "nosum sym eff98b3c 13638 4\n"
    "sym eff98b3c 1363C 96\n"
    "nosum sym eff98b3c 1369C 20\n"
    "sym eff98b3c 136B0 328\n"
    "nosum sym eff98b3c 137F8 4\n"
    "sym eff98b3c 137FC 96\n"
    "nosum sym eff98b3c 1385C 20\n"
    "sym eff98b3c 13870 328\n"
    "nosum sym eff98b3c 139B8 4\n"
    "sym eff98b3c 139BC 96\n"
    "nosum sym eff98b3c 13A1C 20\n"
    "sym eff98b3c 13A30 328\n"
    "nosum sym eff98b3c 13B78 4\n"
    "sym eff98b3c 13B7C 96\n"
    "nosum sym eff98b3c 13BDC 20\n"
    "sym eff98b3c 13BF0 328\n"
    "nosum sym eff98b3c 13D38 4\n"
    "sym eff98b3c 13D3C 96\n"
    "nosum sym eff98b3c 13D9C 20\n"
    "sym eff98b3c 13DB0 328\n"
    "nosum sym eff98b3c 13EF8 4\n"
    "sym eff98b3c 13EFC 96\n"
    "nosum sym eff98b3c 13F5C 20\n"
    "sym eff98b3c 13F70 328\n"
    "nosum sym eff98b3c 140B8 4\n"
    "sym eff98b3c 140BC 96\n"
    "nosum sym eff98b3c 1411C 20\n"
    "sym eff98b3c 14130 328\n"
    "nosum sym eff98b3c 14278 4\n"
    "sym eff98b3c 1427C 96\n"
    "nosum sym eff98b3c 142DC 20\n"
    "sym eff98b3c 142F0 328\n"
    "nosum sym eff98b3c 14438 4\n"
    "sym eff98b3c 1443C 96\n"
    "nosum sym eff98b3c 1449C 20\n"
    "sym eff98b3c 144B0 328\n"
    "nosum sym eff98b3c 145F8 4\n"
    "sym eff98b3c 145FC 96\n"
    "nosum sym eff98b3c 1465C 20\n"
    "sym eff98b3c 14670 328\n"
    "nosum sym eff98b3c 147B8 4\n"
    "sym eff98b3c 147BC 96\n"
    "nosum sym eff98b3c 1481C 20\n"
    "sym eff98b3c 14830 328\n"
    "nosum sym eff98b3c 14978 4\n"
    "sym eff98b3c 1497C 96\n"
    "nosum sym eff98b3c 149DC 20\n"
    "sym eff98b3c 149F0 328\n"
    "nosum sym eff98b3c 14B38 4\n"
    "sym eff98b3c 14B3C 96\n"
    "nosum sym eff98b3c 14B9C 20\n"
    "sym eff98b3c 14BB0 328\n"
    "nosum sym eff98b3c 14CF8 4\n"
    "sym eff98b3c 14CFC 96\n"
    "nosum sym eff98b3c 14D5C 20\n"
    "sym eff98b3c 14D70 328\n"
    "nosum sym eff98b3c 14EB8 4\n"
    "sym eff98b3c 14EBC 96\n"
    "nosum sym eff98b3c 14F1C 20\n"
    "sym eff98b3c 14F30 328\n"
    "nosum sym eff98b3c 15078 4\n"
    "sym eff98b3c 1507C 96\n"
    "nosum sym eff98b3c 150DC 20\n"
    "sym eff98b3c 150F0 328\n"
    "nosum sym eff98b3c 15238 4\n"
    "sym eff98b3c 1523C 96\n"
    "nosum sym eff98b3c 1529C 20\n"
    "sym eff98b3c 152B0 328\n"
    "nosum sym eff98b3c 153F8 4\n"
    "sym eff98b3c 153FC 96\n"
    "nosum sym eff98b3c 1545C 20\n"
    "sym eff98b3c 15470 328\n"
    "nosum sym eff98b3c 155B8 4\n"
    "sym eff98b3c 155BC 96\n"
    "nosum sym eff98b3c 1561C 20\n"
    "sym eff98b3c 15630 328\n"
    "nosum sym eff98b3c 15778 4\n"
    "sym eff98b3c 1577C 96\n"
    "nosum sym eff98b3c 157DC 20\n"
    "sym eff98b3c 157F0 328\n"
    "nosum sym eff98b3c 15938 4\n"
    "sym eff98b3c 1593C 96\n"
    "nosum sym eff98b3c 1599C 20\n"
    "sym eff98b3c 159B0 328\n"
    "nosum sym eff98b3c 15AF8 4\n"
    "sym eff98b3c 15AFC 96\n"
    "nosum sym eff98b3c 15B5C 20\n"
    "sym eff98b3c 15B70 328\n"
    "nosum sym eff98b3c 15CB8 4\n"
    "sym eff98b3c 15CBC 96\n"
    "nosum sym eff98b3c 15D1C 20\n"
    "sym eff98b3c 15D30 328\n"
    "nosum sym eff98b3c 15E78 4\n"
    "sym eff98b3c 15E7C 96\n"
    "nosum sym eff98b3c 15EDC 20\n"
    "sym eff98b3c 15EF0 328\n"
    "nosum sym eff98b3c 16038 4\n"
    "sym eff98b3c 1603C 96\n"
    "nosum sym eff98b3c 1609C 20\n"
    "sym eff98b3c 160B0 328\n"
    "nosum sym eff98b3c 161F8 4\n"
    "sym eff98b3c 161FC 96\n"
    "nosum sym eff98b3c 1625C 20\n"
    "sym eff98b3c 16270 328\n"
    "nosum sym eff98b3c 163B8 4\n"
    "sym eff98b3c 163BC 96\n"
    "nosum sym eff98b3c 1641C 20\n"
    "sym eff98b3c 16430 328\n"
    "nosum sym eff98b3c 16578 4\n"
    "sym eff98b3c 1657C 96\n"
    "nosum sym eff98b3c 165DC 20\n"
    "sym eff98b3c 165F0 328\n"
    "nosum sym eff98b3c 16738 4\n"
    "sym eff98b3c 1673C 96\n"
    "nosum sym eff98b3c 1679C 20\n"
    "sym eff98b3c 167B0 328\n"
    "nosum sym eff98b3c 168F8 4\n"
    "sym eff98b3c 168FC 96\n"
    "nosum sym eff98b3c 1695C 20\n"
    "sym eff98b3c 16970 328\n"
    "nosum sym eff98b3c 16AB8 4\n"
    "sym eff98b3c 16ABC 96\n"
    "nosum sym eff98b3c 16B1C 20\n"
    "sym eff98b3c 16B30 328\n"
    "nosum sym eff98b3c 16C78 4\n"
    "sym eff98b3c 16C7C 96\n"
    "nosum sym eff98b3c 16CDC 20\n"
    "sym eff98b3c 16CF0 328\n"
    "nosum sym eff98b3c 16E38 4\n"
    "sym eff98b3c 16E3C 96\n"
    "nosum sym eff98b3c 16E9C 20\n"
    "sym eff98b3c 16EB0 328\n"
    "nosum sym eff98b3c 16FF8 4\n"
    "sym eff98b3c 16FFC 96\n"
    "nosum sym eff98b3c 1705C 20\n"
    "sym eff98b3c 17070 328\n"
    "nosum sym eff98b3c 171B8 4\n"
    "sym eff98b3c 171BC 96\n"
    "nosum sym eff98b3c 1721C 20\n"
    "sym eff98b3c 17230 328\n"
    "nosum sym eff98b3c 17378 4\n"
    "sym eff98b3c 1737C 96\n"
    "nosum sym eff98b3c 173DC 20\n"
    "sym eff98b3c 173F0 328\n"
    "nosum sym eff98b3c 17538 4\n"
    "sym eff98b3c 1753C 96\n"
    "nosum sym eff98b3c 1759C 20\n"
    "sym eff98b3c 175B0 328\n"
    "nosum sym eff98b3c 176F8 4\n"
    "sym eff98b3c 176FC 96\n"
    "nosum sym eff98b3c 1775C 20\n"
    "sym eff98b3c 17770 328\n"
    "nosum sym eff98b3c 178B8 4\n"
    "sym eff98b3c 178BC 96\n"
    "nosum sym eff98b3c 1791C 20\n"
    "sym eff98b3c 17930 328\n"
    "nosum sym eff98b3c 17A78 4\n"
    "sym eff98b3c 17A7C 96\n"
    "nosum sym eff98b3c 17ADC 20\n"
    "sym eff98b3c 17AF0 328\n"
    "nosum sym eff98b3c 17C38 4\n"
    "sym eff98b3c 17C3C 96\n"
    "nosum sym eff98b3c 17C9C 20\n"
    "sym eff98b3c 17CB0 328\n"
    "nosum sym eff98b3c 17DF8 4\n"
    "sym eff98b3c 17DFC 96\n"
    "nosum sym eff98b3c 17E5C 20\n"
    "sym eff98b3c 17E70 328\n"
    "nosum sym eff98b3c 17FB8 4\n"
    "sym eff98b3c 17FBC 96\n"
    "nosum sym eff98b3c 1801C 20\n"
    "sym eff98b3c 18030 328\n"
    "nosum sym eff98b3c 18178 4\n"
    "sym eff98b3c 1817C 96\n"
    "nosum sym eff98b3c 181DC 20\n"
    "sym eff98b3c 181F0 328\n"
    "nosum sym eff98b3c 18338 4\n"
    "sym eff98b3c 1833C 96\n"
    "nosum sym eff98b3c 1839C 20\n"
    "sym eff98b3c 183B0 328\n"
    "nosum sym eff98b3c 184F8 4\n"
    "sym eff98b3c 184FC 96\n"
    "nosum sym eff98b3c 1855C 20\n"
    "sym eff98b3c 18570 328\n"
    "nosum sym eff98b3c 186B8 4\n"
    "sym eff98b3c 186BC 96\n"
    "nosum sym eff98b3c 1871C 20\n"
    "sym eff98b3c 18730 328\n"
    "nosum sym eff98b3c 18878 4\n"
    "sym eff98b3c 1887C 96\n"
    "nosum sym eff98b3c 188DC 20\n"
    "sym eff98b3c 188F0 328\n"
    "nosum sym eff98b3c 18A38 4\n"
    "sym eff98b3c 18A3C 96\n"
    "nosum sym eff98b3c 18A9C 20\n"
    "sym eff98b3c 18AB0 328\n"
    "nosum sym eff98b3c 18BF8 4\n"
    "sym eff98b3c 18BFC 96\n"
    "nosum sym eff98b3c 18C5C 20\n"
    "sym eff98b3c 18C70 328\n"
    "nosum sym eff98b3c 18DB8 4\n"
    "sym eff98b3c 18DBC 96\n"
    "nosum sym eff98b3c 18E1C 20\n"
    "sym eff98b3c 18E30 328\n"
    "nosum sym eff98b3c 18F78 4\n"
    "sym eff98b3c 18F7C 96\n"
    "nosum sym eff98b3c 18FDC 20\n"
    "sym eff98b3c 18FF0 328\n"
    "nosum sym eff98b3c 19138 4\n"
    "sym eff98b3c 1913C 96\n"
    "nosum sym eff98b3c 1919C 20\n"
    "sym eff98b3c 191B0 328\n"
    "nosum sym eff98b3c 192F8 4\n"
    "sym eff98b3c 192FC 96\n"
    "nosum sym eff98b3c 1935C 20\n"
    "sym eff98b3c 19370 328\n"
    "nosum sym eff98b3c 194B8 4\n"
    "sym eff98b3c 194BC 96\n"
    "nosum sym eff98b3c 1951C 20\n"
    "sym eff98b3c 19530 328\n"
    "nosum sym eff98b3c 19678 4\n"
    "sym eff98b3c 1967C 96\n"
    "nosum sym eff98b3c 196DC 20\n"
    "sym eff98b3c 196F0 328\n"
    "nosum sym eff98b3c 19838 4\n"
    "sym eff98b3c 1983C 96\n"
    "nosum sym eff98b3c 1989C 20\n"
    "sym eff98b3c 198B0 328\n"
    "nosum sym eff98b3c 199F8 4\n"
    "sym eff98b3c 199FC 96\n"
    "nosum sym eff98b3c 19A5C 20\n"
    "sym eff98b3c 19A70 328\n"
    "nosum sym eff98b3c 19BB8 4\n"
    "sym eff98b3c 19BBC 96\n"
    "nosum sym eff98b3c 19C1C 20\n"
    "sym eff98b3c 19C30 328\n"
    "nosum sym eff98b3c 19D78 4\n"
    "sym eff98b3c 19D7C 96\n"
    "nosum sym eff98b3c 19DDC 20\n"
    "sym eff98b3c 19DF0 328\n"
    "nosum sym eff98b3c 19F38 4\n"
    "sym eff98b3c 19F3C 96\n"
    "nosum sym eff98b3c 19F9C 20\n"
    "sym eff98b3c 19FB0 328\n"
    "nosum sym eff98b3c 1A0F8 4\n"
    "sym eff98b3c 1A0FC 96\n"
    "nosum sym eff98b3c 1A15C 20\n"
    "sym eff98b3c 1A170 328\n"
    "nosum sym eff98b3c 1A2B8 4\n"
    "sym eff98b3c 1A2BC 96\n"
    "nosum sym eff98b3c 1A31C 20\n"
    "sym eff98b3c 1A330 328\n"
    "nosum sym eff98b3c 1A478 4\n"
    "sym eff98b3c 1A47C 96\n"
    "nosum sym eff98b3c 1A4DC 20\n"
    "sym eff98b3c 1A4F0 328\n"
    "nosum sym eff98b3c 1A638 4\n"
    "sym eff98b3c 1A63C 96\n"
    "nosum sym eff98b3c 1A69C 20\n"
    "sym eff98b3c 1A6B0 328\n"
    "nosum sym eff98b3c 1A7F8 4\n"
    "sym eff98b3c 1A7FC 96\n"
    "nosum sym eff98b3c 1A85C 20\n"
    "sym eff98b3c 1A870 328\n"
    "nosum sym eff98b3c 1A9B8 4\n"
    "sym eff98b3c 1A9BC 96\n"
    "nosum sym eff98b3c 1AA1C 20\n"
    "sym eff98b3c 1AA30 328\n"
    "nosum sym eff98b3c 1AB78 4\n"
    "sym eff98b3c 1AB7C 96\n"
    "nosum sym eff98b3c 1ABDC 20\n"
    "sym eff98b3c 1ABF0 328\n"
    "nosum sym eff98b3c 1AD38 4\n"
    "sym eff98b3c 1AD3C 96\n"
    "nosum sym eff98b3c 1AD9C 20\n"
    "sym eff98b3c 1ADB0 328\n"
    "nosum sym eff98b3c 1AEF8 4\n"
    "sym eff98b3c 1AEFC 96\n"
    "nosum sym eff98b3c 1AF5C 20\n"
    "sym eff98b3c 1AF70 328\n"
    "nosum sym eff98b3c 1B0B8 4\n"
    "sym eff98b3c 1B0BC 96\n"
    "nosum sym eff98b3c 1B11C 20\n"
    "sym eff98b3c 1B130 328\n"
    "nosum sym eff98b3c 1B278 4\n"
    "sym eff98b3c 1B27C 96\n"
    "nosum sym eff98b3c 1B2DC 20\n"
    "sym eff98b3c 1B2F0 328\n"
    "nosum sym eff98b3c 1B438 4\n"
    "sym eff98b3c 1B43C 96\n"
    "nosum sym eff98b3c 1B49C 20\n"
    "sym eff98b3c 1B4B0 328\n"
    "nosum sym eff98b3c 1B5F8 4\n"
    "sym eff98b3c 1B5FC 96\n"
    "nosum sym eff98b3c 1B65C 20\n"
    "sym eff98b3c 1B670 328\n"
    "nosum sym eff98b3c 1B7B8 4\n"
    "sym eff98b3c 1B7BC 96\n"
    "nosum sym eff98b3c 1B81C 20\n"
    "sym eff98b3c 1B830 328\n"
    "nosum sym eff98b3c 1B978 4\n"
    "sym eff98b3c 1B97C 96\n"
    "nosum sym eff98b3c 1B9DC 20\n"
    "sym eff98b3c 1B9F0 328\n"
    "nosum sym eff98b3c 1BB38 4\n"
    "sym eff98b3c 1BB3C 96\n"
    "nosum sym eff98b3c 1BB9C 20\n"
    "sym eff98b3c 1BBB0 328\n"
    "nosum sym eff98b3c 1BCF8 4\n"
    "sym eff98b3c 1BCFC 96\n"
    "nosum sym eff98b3c 1BD5C 20\n"
    "sym eff98b3c 1BD70 328\n"
    "nosum sym eff98b3c 1BEB8 4\n"
    "sym eff98b3c 1BEBC 96\n"
    "nosum sym eff98b3c 1BF1C 20\n"
    "sym eff98b3c 1BF30 328\n"
    "nosum sym eff98b3c 1C078 4\n"
    "sym eff98b3c 1C07C 96\n"
    "nosum sym eff98b3c 1C0DC 20\n"
    "sym eff98b3c 1C0F0 328\n"
    "nosum sym eff98b3c 1C238 4\n"
    "sym eff98b3c 1C23C 96\n"
    "nosum sym eff98b3c 1C29C 20\n"
    "sym eff98b3c 1C2B0 328\n"
    "nosum sym eff98b3c 1C3F8 4\n"
    "sym eff98b3c 1C3FC 96\n"
    "nosum sym eff98b3c 1C45C 20\n"
    "sym eff98b3c 1C470 328\n"
    "nosum sym eff98b3c 1C5B8 4\n"
    "sym eff98b3c 1C5BC 96\n"
    "nosum sym eff98b3c 1C61C 20\n"
    "sym eff98b3c 1C630 328\n"
    "nosum sym eff98b3c 1C778 4\n"
    "sym eff98b3c 1C77C 96\n"
    "nosum sym eff98b3c 1C7DC 20\n"
    "sym eff98b3c 1C7F0 328\n"
    "nosum sym eff98b3c 1C938 4\n"
    "sym eff98b3c 1C93C 96\n"
    "nosum sym eff98b3c 1C99C 20\n"
    "sym eff98b3c 1C9B0 328\n"
    "nosum sym eff98b3c 1CAF8 4\n"
    "sym eff98b3c 1CAFC 96\n"
    "nosum sym eff98b3c 1CB5C 20\n"
    "sym eff98b3c 1CB70 328\n"
    "nosum sym eff98b3c 1CCB8 4\n"
    "sym eff98b3c 1CCBC 96\n"
    "nosum sym eff98b3c 1CD1C 20\n"
    "sym eff98b3c 1CD30 328\n"
    "nosum sym eff98b3c 1CE78 4\n"
    "sym eff98b3c 1CE7C 96\n"
    "nosum sym eff98b3c 1CEDC 20\n"
    "sym eff98b3c 1CEF0 328\n"
    "nosum sym eff98b3c 1D038 4\n"
    "sym eff98b3c 1D03C 96\n"
    "nosum sym eff98b3c 1D09C 20\n"
    "sym eff98b3c 1D0B0 328\n"
    "nosum sym eff98b3c 1D1F8 4\n"
    "sym eff98b3c 1D1FC 96\n"
    "nosum sym eff98b3c 1D25C 20\n"
    "sym eff98b3c 1D270 328\n"
    "nosum sym eff98b3c 1D3B8 4\n"
    "sym eff98b3c 1D3BC 96\n"
    "nosum sym eff98b3c 1D41C 20\n"
    "sym eff98b3c 1D430 328\n"
    "nosum sym eff98b3c 1D578 4\n"
    "sym eff98b3c 1D57C 96\n"
    "nosum sym eff98b3c 1D5DC 20\n"
    "sym eff98b3c 1D5F0 328\n"
    "nosum sym eff98b3c 1D738 4\n"
    "sym eff98b3c 1D73C 96\n"
    "nosum sym eff98b3c 1D79C 20\n"
    "sym eff98b3c 1D7B0 328\n"
    "nosum sym eff98b3c 1D8F8 4\n"
    "sym eff98b3c 1D8FC 96\n"
    "nosum sym eff98b3c 1D95C 20\n"
    "sym eff98b3c 1D970 328\n"
    "nosum sym eff98b3c 1DAB8 4\n"
    "sym eff98b3c 1DABC 96\n"
    "nosum sym eff98b3c 1DB1C 20\n"
    "sym eff98b3c 1DB30 328\n"
    "nosum sym eff98b3c 1DC78 4\n"
    "sym eff98b3c 1DC7C 96\n"
    "nosum sym eff98b3c 1DCDC 20\n"
    "sym eff98b3c 1DCF0 328\n"
    "nosum sym eff98b3c 1DE38 4\n"
    "sym eff98b3c 1DE3C 96\n"
    "nosum sym eff98b3c 1DE9C 20\n"
    "sym eff98b3c 1DEB0 328\n"
    "nosum sym eff98b3c 1DFF8 4\n"
    "sym eff98b3c 1DFFC 96\n"
    "nosum sym eff98b3c 1E05C 20\n"
    "sym eff98b3c 1E070 328\n"
    "nosum sym eff98b3c 1E1B8 4\n"
    "sym eff98b3c 1E1BC 96\n"
    "nosum sym eff98b3c 1E21C 20\n"
    "sym eff98b3c 1E230 328\n"
    "nosum sym eff98b3c 1E378 4\n"
    "sym eff98b3c 1E37C 96\n"
    "nosum sym eff98b3c 1E3DC 20\n"
    "sym eff98b3c 1E3F0 328\n"
    "nosum sym eff98b3c 1E538 4\n"
    "sym eff98b3c 1E53C 96\n"
    "nosum sym eff98b3c 1E59C 20\n"
    "sym eff98b3c 1E5B0 328\n"
    "nosum sym eff98b3c 1E6F8 4\n"
    "sym eff98b3c 1E6FC 96\n"
    "nosum sym eff98b3c 1E75C 20\n"
    "sym eff98b3c 1E770 328\n"
    "nosum sym eff98b3c 1E8B8 4\n"
    "sym eff98b3c 1E8BC 96\n"
    "nosum sym eff98b3c 1E91C 20\n"
    "sym eff98b3c 1E930 328\n"
    "nosum sym eff98b3c 1EA78 4\n"
    "sym eff98b3c 1EA7C 96\n"
    "nosum sym eff98b3c 1EADC 20\n"
    "sym eff98b3c 1EAF0 328\n"
    "nosum sym eff98b3c 1EC38 4\n"
    "sym eff98b3c 1EC3C 96\n"
    "nosum sym eff98b3c 1EC9C 20\n"
    "sym eff98b3c 1ECB0 328\n"
    "nosum sym eff98b3c 1EDF8 4\n"
    "sym eff98b3c 1EDFC 96\n"
    "nosum sym eff98b3c 1EE5C 20\n"
    "sym eff98b3c 1EE70 328\n"
    "nosum sym eff98b3c 1EFB8 4\n"
    "sym eff98b3c 1EFBC 96\n"
    "nosum sym eff98b3c 1F01C 20\n"
    "sym eff98b3c 1F030 328\n"
    "nosum sym eff98b3c 1F178 4\n"
    "sym eff98b3c 1F17C 96\n"
    "nosum sym eff98b3c 1F1DC 20\n"
    "sym eff98b3c 1F1F0 328\n"
    "nosum sym eff98b3c 1F338 4\n"
    "sym eff98b3c 1F33C 96\n"
    "nosum sym eff98b3c 1F39C 20\n"
    "sym eff98b3c 1F3B0 328\n"
    "nosum sym eff98b3c 1F4F8 4\n"
    "sym eff98b3c 1F4FC 96\n"
    "nosum sym eff98b3c 1F55C 20\n"
    "sym eff98b3c 1F570 328\n"
    "nosum sym eff98b3c 1F6B8 4\n"
    "sym eff98b3c 1F6BC 96\n"
    "nosum sym eff98b3c 1F71C 20\n"
    "sym eff98b3c 1F730 328\n"
    "nosum sym eff98b3c 1F878 4\n"
    "sym eff98b3c 1F87C 96\n"
    "nosum sym eff98b3c 1F8DC 20\n"
    "sym eff98b3c 1F8F0 328\n"
    "nosum sym eff98b3c 1FA38 4\n"
    "sym eff98b3c 1FA3C 96\n"
    "nosum sym eff98b3c 1FA9C 20\n"
    "sym eff98b3c 1FAB0 328\n"
    "nosum sym eff98b3c 1FBF8 4\n"
    "sym eff98b3c 1FBFC 96\n"
    "nosum sym eff98b3c 1FC5C 20\n"
    "sym eff98b3c 1FC70 328\n"
    "nosum sym eff98b3c 1FDB8 4\n"
    "sym eff98b3c 1FDBC 96\n"
    "nosum sym eff98b3c 1FE1C 20\n"
    "sym eff98b3c 1FE30 328\n"
    "nosum sym eff98b3c 1FF78 4\n"
    "sym eff98b3c 1FF7C 96\n"
    "nosum sym eff98b3c 1FFDC 20\n"
    "sym eff98b3c 1FFF0 328\n"
    "nosum sym eff98b3c 20138 4\n"
    "sym eff98b3c 2013C 96\n"
    "nosum sym eff98b3c 2019C 20\n"
    "sym eff98b3c 201B0 328\n"
    "nosum sym eff98b3c 202F8 4\n"
    "sym eff98b3c 202FC 96\n"
    "nosum sym eff98b3c 2035C 20\n"
    "sym eff98b3c 20370 328\n"
    "nosum sym eff98b3c 204B8 4\n"
    "sym eff98b3c 204BC 96\n"
    "nosum sym eff98b3c 2051C 20\n"
    "sym eff98b3c 20530 328\n"
    "nosum sym eff98b3c 20678 4\n"
    "sym eff98b3c 2067C 96\n"
    "nosum sym eff98b3c 206DC 20\n"
    "sym eff98b3c 206F0 328\n"
    "nosum sym eff98b3c 20838 4\n"
    "sym eff98b3c 2083C 96\n"
    "nosum sym eff98b3c 2089C 20\n"
    "sym eff98b3c 208B0 328\n"
    "nosum sym eff98b3c 209F8 4\n"
    "sym eff98b3c 209FC 96\n"
    "nosum sym eff98b3c 20A5C 20\n"
    "sym eff98b3c 20A70 328\n"
    "nosum sym eff98b3c 20BB8 4\n"
    "sym eff98b3c 20BBC 96\n"
    "nosum sym eff98b3c 20C1C 20\n"
    "sym eff98b3c 20C30 208\n"
    "sym aee8d374 0 4\n"    /* work.c's OverIntFlag */
    "sym 89150149 0 1\n"    /* work.c's Pal_flag */
    "sym a074fff2 0 1\n"    /* work.c's Pal_timer */
    "sym da8ca9a7 0 2\n"    /* work.c's Pal_turbo */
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
    "sym da9bc522 0 1\n"    /* work.c's disc_err0 */
    "sym f04ee9a5 0 1\n"    /* work.c's disc_err1 */
    "sym 04c4d9a8 0 1\n"    /* work.c's disc_err2 */
    "sym 89ecd273 0 1\n"    /* work.c's disc_err3 */
    "sym e423d595 0 4\n"    /* work.c's effect_head */
    "sym 9b48d108 0 4\n"    /* work.c's fade_head */
    "sym 311de3d8 0 4\n"    /* work.c's file_ram_no */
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
    "sym a53db9ce 0 220\n"    /* work.c's player_work */
    "nosum sym a53db9ce DC 20\n"
    "sym a53db9ce F0 1528\n"
    "nosum sym a53db9ce 6E8 20\n"
    "sym a53db9ce 6FC 1308\n"
    "sym e4b41526 0 4\n"    /* work.c's rank_sway_roll */
    "sym b4b8dded 0 4\n"    /* work.c's rank_sway_x */
    "sym a042edea 0 4\n"    /* work.c's rank_sway_y */
    "sym ca04327d 0 1\n"    /* work.c's reload_flag */
    "sym bf6e5d43 0 4\n"    /* work.c's rom_dma_flag */
    "sym b76bf717 0 2\n"    /* work.c's scene_cam_no */
    "sym 837cf4b2 0 4\n"    /* work.c's scene_head */
    "sym e5ab632b 0 4\n"    /* work.c's scene_head1 */
    "sym 36f9b99a 0 4\n"    /* work.c's scene_head2 */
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
    "sym a7ce444f 0 260\n"    /* work.c's vms_work */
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
