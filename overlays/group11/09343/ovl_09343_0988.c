#include "p8_motion.h"
#include "blur_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
/* 09343 effect init (916 B). */

#include "vu0.h"

typedef struct {
    int pad00;
    int count;
} OvlCount_09343_0988;

typedef struct {
    float f00;
    float f04;
    u8 pad08[0x08];
    float f10;
    float f14;
    u8 pad18[0x28];
} OvlLight;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_04f0[];
extern u8 g_ovl_dat_0508[];
extern u8 g_ovl_dat_0520[];
extern const P8MotCmd g_ovl_dat_0538[];
extern OvlCount_09343_0988 g_ovl_dat_0590;
extern u8 particle_apply_damage[];
extern P8Motion g_ovl_5308;
extern P8PObj g_ovl_5330[];
extern BlurTrack g_ovl_5cb0[];
extern OvlLight g_ovl_5cf0[];
extern P8SoundFollower g_ovl_5d70;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_5f40;
extern void *g_ovl_ptr_6070;
extern void *g_ovl_ptr_6074;

extern void effect_script_particles_poll(P8Task *);
extern int effect_target_get_chr_id(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_set_map_color_mod(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern int particle_mgr_start(void *, void *, float, int, int, int, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern float vec3_distance(void *, void *);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_fade_gray_start(void *, float, float, int, int);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, int);

int ochu_dance_scene_init(void)
{
    float pos0[4];
    float pos1[4];
    float vec[4];
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8PObj *ctx;
    OvlLight *l;
    BlurTrack *f;
    int i;

    g_ovl_ptr_6070 = p;
    g_ovl_ptr_6074 = p + 0x40000;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_6070, 0x40000);

    ctx = &g_ovl_5f40;
    particle_mgr_start(mgr, ctx, 0.75f, 1, 27, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 3);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] -= 8.0f;
    effect_sound_seq_init(p + 0x140000, g_ovl_res, g_ovl_dat_0508);
    ctx->attachment = p + 0x140000;

    MMI_COPY_VEC_A3(pos0, ctx->trans.f);
    pos0[1] = 0.0f;

    ctx = g_ovl_5330;
    for (i = 0; i < g_ovl_dat_0590.count; i++, ctx++) {
        effect_target_get_pos(i, pos1, 0);
        pos1[1] = 0.0f;
        vec3_dir_to_pitch_yaw(vec, pos1, pos0);
        particle_mgr_start(mgr, ctx, 0.2f, 0, (int)(vec3_distance(pos0, pos1) * 0.8f), 0, particle_apply_damage);
        effect_target_get_pos(i, ctx->trans.f, 1);
        ctx->rot.v.y = vec[1];
        ctx->param.chr = effect_target_get_chr_id(i);
        effect_sound_seq_init(p + ((i << 6) + 0x140040), g_ovl_res, g_ovl_dat_0520);
        ctx->attachment = p + ((i << 6) + 0x140040);
    }

    l = g_ovl_5cf0;
    effect_screen_fade_gray_start(l, 1.0f, 0.5f, 30, 0);
    l->f10 = 0.65f;
    l->f14 = 0.65f;
    l++;
    effect_screen_fade_gray_start(l, 0.5f, 1.0f, 16, 110);
    l->f00 = 0.65f;
    l->f04 = 0.65f;

    effect_set_map_color_mod(1);

    f = g_ovl_5cb0;
    f->end = 80;
    f->start = 0;
    f->delay = 0;
    f->onFinish = 0;
    effect_screen_blur_start(f, 30);
    f++;
    f->onFinish = 0;
    f->start = 80;
    f->end = 0;
    f->delay = 110;
    effect_screen_blur_start(f, 16);

    effect_sound_follower_start(&g_ovl_5d70, g_ovl_res, g_ovl_dat_04f0, 1);
    g_ovl_5d70.target = -1;
    effect_motion_seq_init(-1, &g_ovl_5308, g_ovl_dat_0538);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
