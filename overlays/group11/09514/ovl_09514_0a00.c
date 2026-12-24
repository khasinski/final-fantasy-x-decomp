#include "p8_particle_setup.h"
/* 09514 effect initializer (552 B). */

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_damage_particle_sound_cmds[];
extern u8 g_caster_bone_sound_cmds[];
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern float effect_target_get_yaw(int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_set_map_color_mod(int);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_poll_particles_and_terminate(P8Task *);
extern void boss_attach_bone153_cb(P8PObj *);

int boss_negation_scene_init(void)
{
    u8 *mem = g_work_mem;
    P8PppMgr *mgr = &g_particle_mgr;
    P8PObj *particle;
    float yaw;

    g_ppp_packet_buf = mem + 0x40000;
    g_particle_heap_buf = mem;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    yaw = effect_target_get_yaw(-1) + 1.5707964f;
    if (yaw > 3.1415927f) {
        yaw -= 6.2831855f;
    } else if (yaw < -3.1415927f) {
        yaw += 6.2831855f;
    }
    particle = g_caster_particles;
    particle_mgr_start(mgr, particle, 0, 70, 1.2f, 130, effect_apply_damage_all);
    effect_target_get_pos(-1, &particle->trans.v.x, 0);
    particle->rot.v.y = yaw;
    particle->offset.v.x = -400.0f;
    particle->trans.v.y += 150.0f;
    particle->offset.v.z = 200.0f;
    {
        u8 *sound_seq1 = mem + 0x140000;
        effect_sound_seq_init(sound_seq1, g_effect_oef2_data, g_damage_particle_sound_cmds);
        particle->attachment = sound_seq1;
    }
    particle++;
    particle_mgr_start(mgr, particle, 1, 0, 2.0f, 0, 0);
    particle->rot.v.y = effect_target_get_yaw(-1);
    particle->on_tick = boss_attach_bone153_cb;
    {
        u8 *sound_seq2 = mem + 0x140040;
        effect_sound_seq_init(sound_seq2, g_effect_oef2_data, g_caster_bone_sound_cmds);
        particle->attachment = sound_seq2;
    }
    effect_set_map_color_mod(1);
    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
