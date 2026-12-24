/* Effect 09294 (Thwack): The caster rushes to the middle of the targets with dust and debris on its way, then goes
 * back to its battle position. All targets take the damage and change their place: the battle formation number of
 * characters 0 to 17 is lowered by one, and each target moves to its position in that formation. P8CharacterPath
 * moves the caster and the targets. */
#include "bounce_particle.h"
#include "p8_character_path.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern s32 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_effect_oef2_data[];
extern u8 g_particle_prop_ops[];
extern P8PObj g_target_center_particle;
extern P8PObj g_hit_particles[];
extern P8CharacterPath g_chr_paths[];
extern s32 g_targets[];
extern P8SoundFollower g_caster_sound_follower;
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern P8Motion g_caster_motion_seq;

extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_targets_get_center_pos(void *);
extern P8PObj *particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern float effect_target_get_yaw(s32);
extern void effect_chr_path_start(P8CharacterPath *, s32, float *, s32, float, float, float);
extern signed char MsGetChrFormation(s32);
extern int MsSetChrFormation(s32, s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_target_get_btl_pos(s32, void *);
extern void effect_motion_seq_init(s32, P8Motion *, const P8MotCmd *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_init(void *, s32);
extern P8Task *bounce_particle_pool_init(BounceParticle *, s32);
extern void shape_draw_work_reset_packet(P8Task *);
extern void thwack_main_task(P8Task *);
extern void thwack_path_dust_cb(P8CharacterPath *);
extern void thwack_path_debris_cb(P8CharacterPath *);
extern void thwack_return_path_cb(P8CharacterPath *);
extern void effect_apply_damage_all_no_motion(void);

s32 thwack_scene_init(void)
{
    float v00[4];
    u8 *p = g_work_mem;
    P8PppMgr *mgr;
    P8PObj *e;
    P8CharacterPath *c;
    s32 i;
    P8Task *t;

    g_ppp_packet_buf = (s32 *)(p + 0x40000);
    g_shape_packet_buf = p + 0x140000;
    g_particle_heap_buf = p;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_targets_get_center_pos(v00);
    {
        P8PObj *e0 = &g_target_center_particle;
        float *dst;
        particle_mgr_start(mgr, e0, 1, 0x1D, 0, 0, 0.5f);
        dst = e0->trans.f;
        MMI_COPY_VEC_A3(dst, v00);
        e0->trans.f[1] -= 4.0f;
        e0->rot.v.y = effect_target_get_yaw(-1);
    }

    c = g_chr_paths;
    effect_chr_path_start(c, -1, v00, 0x1E, 0.02f, 0.03f, 0.99f);
    c->motion.done = 1;
    c->delay = 0xE;
    c->onStep = thwack_path_debris_cb;
    c->onArrival = thwack_return_path_cb;
    c++;

    for (i = 0; i < 18; i++) {
        MsSetChrFormation(i, MsGetChrFormation(i) - 1);
    }

    e = g_hit_particles;
    for (i = 0; i < g_targets[1]; i++, c++) {
        particle_mgr_start(mgr, e, 0, 0x25, 0, (void *)effect_apply_damage_all_no_motion, 0.3f);
        effect_target_get_pos(i, e->trans.f, 1);
        e->rot.v.y = effect_target_get_yaw(i);
        effect_target_get_btl_pos(i, v00);
        e++;
        effect_chr_path_start(c, i, v00, 0x10, 0.6f, 1.2f, 1.0f);
        effect_motion_seq_init(i, &c->motion, g_target_motion_cmds);
        c->delay = 0x25;
        c->onStep = thwack_path_dust_cb;
    }

    {
        P8SoundFollower *o = &g_caster_sound_follower;
        effect_sound_follower_start(o, g_effect_oef2_data, g_caster_sound_cmds, 1);
        o->target = -1;
    }
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    simple_particle_pool_init(p + 0x160000, 0x80);
    bounce_particle_pool_init((BounceParticle *)(p + 0x163000), 0x80);

    t = effect_task_alloc(thwack_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
