/*
 * fight.c  The fight's state copied from the running program's works, for the OSC output (port/sdl/osc.c) and
 * netplay's auto delay (port/net/net_play.c) and finished games (port/net/net_report.c), and the players' own colours
 * (port/sdl/custom_color.c).
 * Built into each game program with its own headers, so the Dreamcast's larger PLAYER_WORK is read right.
 * Written for this port.
 */

#include "naomi_host.h"
#include "work.h"

void host_fight(HOST_FIGHT* f) {
    int i, k;
    for (i = 0; i < 2; i++) {
        const PLAYER_WORK* w = &player_work[i];
        HOST_FIGHTER* p = &f->pl[i];
        p->vitality = w->damage_new;
        p->vital_max = w->damage_max;
        p->gauge = w->sp_gauge;
        p->be_flag = w->be_flag;
        p->pl_type = w->pl_type;
        p->groove_no = w->pl_ism_flag;
        p->cpu_flag = w->pl_enemy_flag;
        p->round_win_cnt = w->round_win_cnt;
        p->guard_point = w->guard_point;
        p->guard_max = w->guard_max;
        p->stun_point = w->stun_point;
        p->stun_max = w->stun_max;
        p->ko_flag = w->pl_dead_vc;
        p->power_max = w->power_up_flag != 0;
        p->combo_most = w->combo_max_cnt;
        p->pl_color = w->pl_color;
        p->colors = w->pl_data.col_data;
        p->team_no = w->team_no;
        p->team_cnt = w->team_cnt;
        for (k = 0; k < 4; k++) {
            int m = k < w->team_cnt ? w->team_order[k] : -1;
            p->team_type[k] = m >= 0 && m < 4 ? w->team_pl_type[m] : -1;
            p->team_ratio[k] = m >= 0 && m < 4 ? w->team_ratio[m] + 1 : 0;
            p->member_type[k] = k < w->team_cnt ? w->team_pl_type[k] : -1;
            p->member_color[k] = k < w->team_cnt ? w->team_color[k] : -1;
        }
    }
    f->round_time = SystemWork.round_timer0;
    f->round_no = SystemWork.round;
    f->round_over = SystemWork.round_clr_flag;
    f->time_over = SystemWork.round_timer0 < 0;
    /* the round's, though win_player goes to the side still standing when a draw ends the game */
    f->winner = player_work[0].win_flag == 1 ? 0 : player_work[0].win_flag == 2 ? 1
              : player_work[0].win_flag != 0 ? -1 : SystemWork.win_player;
    /* 0 a KO, 1 a super's, 2 the time, 3 a draw */
    f->round_result = f->winner < 0 ? 3 : f->time_over ? 2 : SystemWork.akebono_type >= 2 ? 1 : 0;
    f->battle_type = SystemWork.pair_mode;
    f->versus = SystemWork.vs_flag;
    f->decided = player_work[0].win_flag != 0;
    /* stage_clr_flag only says it's over; both sides' bits for a game nobody won */
    f->game_won = SystemWork.stage_clr_flag == 0 ? 0 : SystemWork.win_player == 0 ? 1 : SystemWork.win_player == 1 ? 2 : 3;
    f->finish = SystemWork.akebono_type;
}
