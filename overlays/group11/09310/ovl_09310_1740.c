#include "p8_motion.h"
#include "common.h"
#include "externs.h"

typedef struct {
    int w00;
    int count;
} Info510_09310_1740;

extern Info510_09310_1740 g_targets;
extern int g_effect_id;
extern P8Motion g_caster_motion_seq;
extern u8 g_particle_mgr[];
extern void *g_ppp_packet_buf;

extern void MsEffectTerminate(int);
extern int blender_spin_targets_step(void);
extern void blender_draw_uv_overlay(void);
extern void effect_target_set_org_mtx(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int effect_sound_seq_update(void *);
extern void effect_vec_copy(void *, float *);
extern int particle_mgr_update(void *, void *);

void blender_main_task(void)
{
    float pos[4];
    int r0, r1, r2, r3;

    blender_draw_uv_overlay();
    effect_target_get_pos(-1, pos, 0);
    effect_vec_copy(g_caster_sound_seq, pos);
    r0 = effect_sound_seq_update(g_caster_sound_seq);
    r1 = blender_spin_targets_step();
    r2 = effect_motion_seq_update(&g_caster_motion_seq);
    r3 = particle_mgr_update(g_particle_mgr, g_ppp_packet_buf);

    if (r3 == 1 && r1 == 1 && r2 == 1 && r0 == 1) {
        int i;
        effect_target_set_calc_norm(-1, 0);
        for (i = 0; i < g_targets.count; i++) {
            effect_target_set_org_mtx(i, 0);
        }
        MsEffectTerminate(g_effect_id);
    }
}
