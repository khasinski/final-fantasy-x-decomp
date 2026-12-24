#include "p8_motion.h"
#include "p8_types.h"
#include "externs.h"
/* 09332 task update & completion check (616 B). */


extern P8Motion g_motion_seqs[];
extern float g_screen_offset_x;
extern float g_screen_offset_y;
extern u8 g_ovl_mgr[];
extern P8PObj g_particles[];

extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void MsScreenOffset(float, float);
extern int particle_mgr_update(void *, void *);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_vec_copy(void *, float *);
extern int effect_sound_seq_update(void *);
extern void effect_target_set_model_hide(int, int, int);
extern void effect_task_terminate_after_delay(P8Task *);

void crane_main_task(P8Task *t)
{
    P8PObj *ctx;
    float pos[4];
    int r0;
    int r1;
    int i;

    if (g_particle_0_delay_frames > 0) {
        if (--g_particle_0_delay_frames == 0) {
            ctx = &g_particles[0];
            particle_mgr_start(g_ovl_mgr, ctx, 0, 0.8f, 0, 0, 0);
            effect_target_get_pos(0, &ctx->trans.v.x, 0);
            ctx->trans.v.y -= 65.0f;
        }
    }
    if (g_particle_1_delay_frames > 0) {
        if (--g_particle_1_delay_frames == 0) {
            ctx = &g_particles[1];
            particle_mgr_start(g_ovl_mgr, ctx, 1, 0.8f, 0, 0, 0);
            effect_target_get_pos(0, &ctx->trans.v.x, 3);
            ctx->trans.v.y -= 10.0f;
        }
    }
    if (g_screen_shake_countdown > 0) {
        g_screen_shake_countdown--;
    } else {
        if (g_screen_shake_countdown >= -15) {
            if (g_screen_shake_countdown & 1) {
                g_screen_offset_x = -2.0f;
            } else {
                g_screen_offset_x = 2.0f;
            }
            MsScreenOffset(g_screen_offset_x, g_screen_offset_y);
        }
        g_screen_shake_countdown--;
    }
    r0 = particle_mgr_update(g_ovl_mgr, g_ppp_packet_buf);
    for (i = 0; i < 2; i++) {
        effect_motion_seq_update(&g_motion_seqs[i]);
    }
    effect_target_get_pos(-1, pos, 0);
    effect_vec_copy(g_caster_sound_seq, pos);
    r1 = effect_sound_seq_update(g_caster_sound_seq);
    if (r0 == 1 && r1 == 1 && g_motion_seqs[0].done == 1 && g_motion_seqs[1].done == 1) {
        effect_target_set_model_hide(0, 0, 1);
        effect_target_set_model_hide(0, 1, 1);
        effect_target_set_model_hide(0, 2, 1);
        MsScreenOffset(0.0f, 0.0f);
        t->arg.value = 3;
        t->top->fn = effect_task_terminate_after_delay;
    }
}
