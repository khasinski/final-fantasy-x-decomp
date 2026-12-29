/* Effect 09421 (Pollen, Goodnight): the caster gives off yellow spores for 27 frames. Later a cloud of the same
 * spores forms above every target. Then a hit effect starts on each target, at slightly different times, and deals
 * the damage. This file sets the scene up, and pollen_main_task ends it when motion, particles and spores are
 * finished. */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_config.h"

#include "vu0.h"
#include "targets.h"
#include "shared/sound/hit_sound.h"
#include "shared/battle/resident_api.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern u8 g_target_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Targets g_targets;
extern void particle_apply_damage(P8PObj *);
extern P8Motion g_motion_seq;
extern PollenTarget g_target_particles[];
extern void *g_shape_packet_buf;
extern P8PObj g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern void shape_draw_work_reset_packet(P8Task *);
extern void pollen_main_task(P8Task *);
extern void pollen_emit_spores_cb(P8PObj *);
extern void pollen_emit_cloud_task(P8Task *);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(P8SoundSequence *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(P8PppMgr *, void *, void *, int);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void *animated_particle_pool_init(void *, int);

int pollen_scene_init(void)
{
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    PollenTarget *target;
    P8Task *t;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    res = g_ovl_res;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    particle_mgr_start(mgr, &g_caster_particle, 0, 0.15f, 23, 0, 0);
    effect_target_get_pos(-1, g_caster_particle.trans.f, 0);
    g_caster_particle.rot.v.y = effect_target_get_yaw(-1);
    g_caster_particle.trans.v.y -= 8.0f;
    g_caster_particle.on_tick = pollen_emit_spores_cb;
    {
        P8SoundSequence *sound = (P8SoundSequence *)(p + 0x190000);
        effect_sound_seq_init(sound, res, g_caster_sound_cmds);
        g_caster_particle.attachment = sound;
    }

    target = g_target_particles;
    for (i = 0; i < g_targets.count; i++, target++) {
        float *pos = target->object.trans.f;
        int delay = rand() % 10 + 163;
        P8SoundSequence *sound;

        particle_mgr_start(mgr, &target->object, 1, 0.15f, delay, 0, particle_apply_damage);
        effect_target_get_pos(i, pos, 1);
        target->object.rot.v.y = effect_target_get_yaw(i);
        target->object.param.chr = effect_target_get_chr_id(i);
        sound = &((P8HitSound *)(p + 0x190000))[i + 1].sound;
        effect_sound_seq_init(sound, g_ovl_res, g_target_sound_cmds);
        target->object.attachment = sound;
        MMI_COPY_VEC_A3(target->cloudPosition, pos);
        target->cloudPosition[1] -= 50.0f;
        target->cloudDelay = 103;
        target->cloudFrames = 30;
        t = effect_task_alloc(pollen_emit_cloud_task);
        t->arg.work = target;
        effect_task_enqueue(t);
    }

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    effect_motion_seq_init(-1, &g_motion_seq, g_caster_motion_cmds);
    animated_particle_pool_init(p + 0x180000, 512);
    t = effect_task_alloc(pollen_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
