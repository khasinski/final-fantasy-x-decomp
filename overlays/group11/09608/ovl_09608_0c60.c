#include "p8_motion.h"
#include "p8_types.h"


typedef struct {
    u8 pad00[0x2C];
    void *w2C;
} Ovl09608Mgr;

extern s32 g_withdraw_target_ids[];
extern void effect_task_terminate_after_delay(P8Task *);
extern P8Motion g_motion_seqs[];
extern s32 g_hide_countdowns[];
extern Ovl09608Mgr g_particle_mgr;
extern u8 *g_ppp_packet_buf;

extern void effect_target_set_visible(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);

void party_withdraw_main_task(P8Task *task)
{
    int i;
    int seq_done0, seq_done1, seq_done2;

    for (i = 0; i < 3; i++) {
        if (g_hide_countdowns[i] > 0) {
            if (--g_hide_countdowns[i] <= 0) {
                effect_target_set_visible(g_withdraw_target_ids[i], 0);
            }
        }
    }
    seq_done0 = effect_motion_seq_update(&g_motion_seqs[0]);
    seq_done1 = effect_motion_seq_update(&g_motion_seqs[1]);
    seq_done2 = effect_motion_seq_update(&g_motion_seqs[2]);
    if (particle_mgr_update(&g_particle_mgr, g_ppp_packet_buf) == 1 && seq_done0 == 1 && seq_done1 == 1 && seq_done2 == 1 &&
        g_hide_countdowns[0] <= 0 && g_hide_countdowns[1] <= 0 && g_hide_countdowns[2] <= 0) {
        task->arg.value = 3;
        task->top->fn = effect_task_terminate_after_delay;
    }
}
