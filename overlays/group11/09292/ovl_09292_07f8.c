/* Effect 09292 (Transform): Four particle effects start one after the other at the position of the caster, after 10,
 * 40, 55 and 95 frames, while it plays its motions. The scene changes nothing on the targets and applies no damage.
 * It ends when the motions and the particles are done. Also used by 09704 (Exits shell.). */
#include "p8_motion.h"
#include "p8_particle_setup.h"

extern u8 g_ovl_buf[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particles[3];
extern P8PObj g_final_particle;
extern u8 g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_caster_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern void effect_script_particles_poll(P8Task *);

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_follower_start(void *, void *, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int transform_scene_init(void) {
    u8 *base = g_ovl_buf;
    int delay;
    int i;
    int *p2;
    P8PppMgr *mgr = &g_ovl_mgr;

    g_ppp_packet_buf = base + 0x40000;
    g_particle_heap_buf = base;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    delay = 10;
    {
        P8PObj *it0 = g_caster_particles;
        /* DEBT(CAST): Advance the translation pointer so EE GCC uses a -12 displacement for yaw. */
        u8 *pd0 = (u8 *)&it0->trans;
        for (i = 0; i < 3; i++) {
            particle_mgr_start(mgr, &it0[i], 0, delay, 0, 0, 0.4f);
            effect_target_get_pos(-1, pd0, 0);
            *(float *)(pd0 - 12) = effect_target_get_yaw(-1);
            if (i == 0) {
                delay += 30;
            } else {
                delay += 15;
            }
            pd0 += sizeof(P8PObj);
        }
    }

    particle_mgr_start(mgr, &g_final_particle, 1, 95, 0, 0, 0.5f);
    effect_target_get_pos(-1, g_final_particle.trans.f, 0);
    g_final_particle.rot.v.y = effect_target_get_yaw(-1);

    p2 = (int *)(base + 0x140000);
    effect_sound_follower_start(p2, g_effect_oef2_data, g_caster_sound_cmds, 1);
    p2[21] = -1;

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
