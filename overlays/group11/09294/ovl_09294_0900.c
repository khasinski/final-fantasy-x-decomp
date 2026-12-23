#include "bounce_particle.h"
#include "p8_character_path.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 D_01B6F3C0[];
extern void *D_01B07F80;
extern s32 *D_01B07F84;
extern u8 *D_01B07BA0;
extern P8PppMgr D_01B07BA8;
extern u8 D_01B0D2E0[];
extern u8 D_01B00040[];
extern P8PObj D_01B07BF0;
extern P8PObj D_01B071C0[];
extern P8CharacterPath D_01B06A40[];
extern s32 D_01B004D8[];
extern P8SoundFollower D_01B07B40;
extern u8 D_01B00450[];
extern const P8MotCmd D_01B00468[];
extern const P8MotCmd D_01B00478[];
extern P8Motion D_01B06A18;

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
    u8 *p = D_01B6F3C0;
    P8PppMgr *mgr;
    P8PObj *e;
    P8CharacterPath *c;
    s32 i;
    P8Task *t;

    D_01B07F84 = (s32 *)(p + 0x40000);
    D_01B07BA0 = p + 0x140000;
    D_01B07F80 = p;
    mgr = &D_01B07BA8;
    mgr->cfg = P8ParticleConfig(D_01B0D2E0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B07F80, 0x40000);

    effect_targets_get_center_pos(v00);
    {
        P8PObj *e0 = &D_01B07BF0;
        float *dst;
        particle_mgr_start(mgr, e0, 1, 0x1D, 0, 0, 0.5f);
        dst = e0->trans.f;
        MMI_COPY_VEC_A3(dst, v00);
        e0->trans.f[1] -= 4.0f;
        e0->rot.v.y = effect_target_get_yaw(-1);
    }

    c = D_01B06A40;
    effect_chr_path_start(c, -1, v00, 0x1E, 0.02f, 0.03f, 0.99f);
    c->motion.done = 1;
    c->delay = 0xE;
    c->onStep = thwack_path_debris_cb;
    c->onArrival = thwack_return_path_cb;
    c++;

    for (i = 0; i < 18; i++) {
        MsSetChrFormation(i, MsGetChrFormation(i) - 1);
    }

    e = D_01B071C0;
    for (i = 0; i < D_01B004D8[1]; i++, c++) {
        particle_mgr_start(mgr, e, 0, 0x25, 0, (void *)effect_apply_damage_all_no_motion, 0.3f);
        effect_target_get_pos(i, e->trans.f, 1);
        e->rot.v.y = effect_target_get_yaw(i);
        effect_target_get_btl_pos(i, v00);
        e++;
        effect_chr_path_start(c, i, v00, 0x10, 0.6f, 1.2f, 1.0f);
        effect_motion_seq_init(i, &c->motion, D_01B00468);
        c->delay = 0x25;
        c->onStep = thwack_path_dust_cb;
    }

    {
        P8SoundFollower *o = &D_01B07B40;
        effect_sound_follower_start(o, D_01B0D2E0, D_01B00450, 1);
        o->target = -1;
    }
    effect_motion_seq_init(-1, &D_01B06A18, D_01B00478);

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
