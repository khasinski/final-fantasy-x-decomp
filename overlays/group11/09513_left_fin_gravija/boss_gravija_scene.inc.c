/* Start of the boss version of Gravija (09513, 09595).
 * SCENE_INIT      name of the function
 * BLAST_OFFSET_X  distance of the blast to the side of the boss */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"

extern u8 g_work_mem[];
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern u8 effect_apply_damage_all[];
extern u8 g_damage_particle_sound_cmds[];
extern u8 g_caster_bone_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern P8PppMgr g_particle_mgr;
extern P8PObj g_caster_particles[];

extern void particle_mgr_init(void *, void *, void *, int);
extern void *particle_mgr_start(void *, void *, int, float, int, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern void boss_attach_bone153_cb(P8PObj *);

int SCENE_INIT(void)
{
    u8 *mem = g_work_mem;
    u8 *res = g_effect_oef2_data;
    P8PppMgr *mgr = &g_particle_mgr;
    P8PObj *particle;
    u8 *sound_seq;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle = g_caster_particles;
    particle_mgr_start(mgr, particle, 0, 1.5f, 70, 130, effect_apply_damage_all);
    effect_target_get_pos(-1, &particle->trans.v.x, 0);
    particle->rot.v.y = effect_target_get_yaw(-1);
    particle->offset.v.x = BLAST_OFFSET_X;
    particle->offset.v.z = 200.0f;
    particle->trans.v.y += 200.0f;
    sound_seq = mem + 0x140000;
    effect_sound_seq_init(sound_seq, res, g_damage_particle_sound_cmds);
    particle->attachment = sound_seq;
    particle++;
    particle_mgr_start(mgr, particle, 1, 2.0f, 0, 0, 0);
    particle->rot.v.y = effect_target_get_yaw(-1);
    particle->on_tick = boss_attach_bone153_cb;
    mem += 0x140040;
    effect_sound_seq_init(mem, res, g_caster_bone_sound_cmds);
    particle->attachment = mem;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
