#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_effects.h"

typedef struct {
    u8 pad00[0xD0];
    u8 subD0[0x34];
    void *p104;
    u8 pad108[0x18];
    s32 w120;
    u8 pad124[0xC];
} Entry130;

typedef struct {
    u8 d[0x10];
} Vec10;

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern s32 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern s32 g_dust_emit_frames_left;
extern P8PppMgr g_particle_mgr;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern Entry130 g_charge_particle;
extern Entry130 g_hit_particles[];
extern s32 g_targets[];
extern Vec10 g_charge_path_points[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_target_get_chr_id(s32);
extern void MsMoveSplineSet(s32);
extern void MsMoveSplineRegist(s32, s32, s32, void *);
extern void MsMoveSpline(s32, s32, s32, s32, float);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, s32);
extern void shape_draw_work_reset_packet(P8Task *);
extern void bash_charge_main_task(P8Task *);
extern void bash_charge_emit_dust_task(P8Task *);
extern void bash_charge_orient_targets_cb(void);
extern void bash_charge_attach_bone6_cb(void);
extern void particle_apply_damage(void);

s32 bash_charge_scene_init(void)
{
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    s32 i;
    s32 s2;
    Entry130 *e;
    P8Task *t;

    g_ppp_packet_buf = (s32 *)(p + 0x100000);
    g_shape_packet_buf = p + 0x200000;
    g_particle_heap_buf = p;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x100000);
    e = &g_charge_particle;
    particle_mgr_start(mgr, e, 2, 0x30, 0xA, (void *)bash_charge_orient_targets_cb, 0.4f);
    effect_target_get_pos(0, e->subD0, 0);
    e->p104 = (void *)bash_charge_attach_bone6_cb;

    e = g_hit_particles;
    for (i = 0; i < g_targets[1]; i++, e++) {
        particle_mgr_start(mgr, e, 1, 0x3A, 0, (void *)particle_apply_damage, 0.4f);
        effect_target_get_pos(i, e->subD0, 1);
        e->w120 = effect_target_get_chr_id(i);
    }

    s2 = effect_target_get_chr_id(-1);
    MsMoveSplineSet(0);
    MsMoveSplineRegist(0, s2, 6, 0);
    MsMoveSplineRegist(0, s2, 6, 0);
    for (i = 0; i < 14; i++) {
        MsMoveSplineRegist(0, s2, 0, &g_charge_path_points[i]);
    }
    MsMoveSplineRegist(0, s2, 1, 0);
    MsMoveSplineRegist(0, s2, 1, 0);
    MsMoveSpline(0, s2, 0x80, 0, 0.5f);

    {
        P8SoundFollower *o = &g_caster_sound_follower;
        effect_sound_follower_start(o, g_effect_oef2_data, g_caster_sound_cmds, 1);
        o->target = -1;
    }
    {
        const P8MotCmd *a2_4e0 = g_caster_motion_cmds;
        effect_motion_seq_init(-1, &g_caster_motion_seq, a2_4e0);
    }

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(bash_charge_emit_dust_task);
    effect_task_enqueue(t);

    simple_particle_pool_init(p + 0x220000, 0x200);

    t = effect_task_alloc(bash_charge_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    g_dust_emit_frames_left = 0x5A;
    return 0;
}
