#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    float rot[2];
    u8 padC8[0x3C];
    void *cb104;
} Sub130;

typedef struct {
    u8 pad00[0x130];
    Sub130 f130;
    u8 pad238[0x3B8];
    u8 f5F0[0x15B4];
    float f1BA4;
    u8 pad1BA8[0x8];
    u8 f1BB0[0x30];
    float f1BE0[4];
    float f1BF0[4];
    float f1C00[4];
    u8 pad1C10[0x20];
    float f1C30[4];
    float f1C40[4];
    float f1C50[4];
    u8 pad1C60[0x2B0];
    float f1F10;
    u8 pad1F14[0x10];
    s32 w1F24;
    s32 w1F28;
} Work2DA8;

extern Work2DA8 *g_scene_work;
extern u8 g_particle_mgr[];
extern u8 blitz_ace_ball_trail_track[];

extern void particle_mgr_free(void *, void *);
extern s32 effect_target_is_flying(s32);
extern void effect_target_get_pos(s32, float *, s32);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_target_set_org_mtx(s32, void *);
extern void particle_mgr_start(void *, void *, float, s32, s32, s32, s32);
extern void vec3_dir_to_pitch_yaw(float *, void *, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void blitz_ace_ball_shot_init(void)
{
    float sp0[4];
    float sp10[4];
    float sp20[4];
    Work2DA8 *w = g_scene_work;
    Sub130 *sub;

    particle_mgr_free(g_particle_mgr, w->f5F0);
    if (effect_target_is_flying(0) == 0) {
        effect_target_get_pos(0, sp0, 6);
        sp0[1] -= 0.5f;
    } else {
        effect_target_get_pos(0, sp0, 4);
    }

    copy_vec(w->f1C40, sp0);
    sp0[1] = w->f1BA4;
    sp10[0] = 0.0f;
    sp10[1] = w->f1F10;
    sp10[2] = 0.0f;
    sp10[3] = 0.0f;
    sp20[0] = 0.0f;
    sp20[1] = -25.0f;
    sp20[2] = 80.0f;
    sp20[3] = 1.0f;
    vec3_add_rotated_offset(sp10, sp0, sp20);

    copy_vec(w->f1C30, sp0);
    w->f1BF0[0] = 0.0f;
    w->f1BF0[1] = w->f1F10;
    w->f1BF0[2] = 0.0f;
    w->f1BF0[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, w->f1BB0, w->f1BF0);

    copy_vec(w->f1BE0, sp0);
    copy_vec(w->f1C00, sp0);
    effect_target_set_org_mtx(1, w->f1BB0);

    sub = &w->f130;
    particle_mgr_start(g_particle_mgr, sub, 0.04f, 1, 0, 0, 0);
    vec3_dir_to_pitch_yaw(sp10, w->f1C30, w->f1C40);

    sub->rot[0] = sp10[0];
    sub->rot[1] = sp10[1];
    sub->cb104 = blitz_ace_ball_trail_track;
    copy_vec(w->f1C50, sp10);

    w->w1F24 = 12;
    w->w1F28 = 1;
}
