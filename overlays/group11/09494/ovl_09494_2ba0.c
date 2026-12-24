#include "vu0.h"

typedef struct {
    u8 pad00[0xC0];
    float rot[3];
    u8 padCC[0x38];
    void *p104;
    u8 pad108[0x28];
} Ctx2BA0;

typedef struct {
    u8 pad00[0x130];
    Ctx2BA0 ctx130;
    u8 pad260[0x390];
    u8 unk5F0[0x15B4];
    float f1BA4;
    u8 pad1BA8[0x08];
    u8 unk1BB0[0x30];
    float vec1BE0[4];
    float vec1BF0[4];
    float vec1C00[4];
    u8 pad1C10[0x20];
    float vec1C30[4];
    float vec1C40[4];
    float vec1C50[4];
    u8 pad1C60[0x2B0];
    float f1F10;
    u8 pad1F14[0x0C];
    int w1F20;
    int w1F24;
} Work2BA0;

extern Work2BA0 *g_scene_work;
extern u8 g_particle_mgr[];

extern void blitz_ace_ball_trail_track(void);
extern void effect_target_get_pos(int, void *, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void particle_mgr_start(void *, void *, float, int, int, int, void *);
extern void particle_mgr_free(void *, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

static inline void copy_vec(float *dst, float *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void blitz_ace_ball_shot_init(void)
{
    float v00[4];
    float v10[4];
    float v20[4];
    Work2BA0 *s0 = g_scene_work;
    u8 *s2 = g_particle_mgr;
    float *s5;
    float *s4;
    Ctx2BA0 *ctx;

    particle_mgr_free(s2, s0->unk5F0);
    s5 = s0->vec1C40;
    effect_target_get_pos(0, v00, 4);
    MMI_COPY_VEC_A3(s5, v00);
    v00[1] = s0->f1BA4;
    v10[0] = 0.0f;
    v10[1] = s0->f1F10;
    v10[2] = 0.0f;
    v10[3] = 0.0f;
    v20[0] = 0.0f;
    v20[1] = -25.0f;
    v20[2] = 80.0f;
    v20[3] = 1.0f;
    s4 = s0->vec1C30;
    vec3_add_rotated_offset(v10, v00, v20);
    MMI_COPY_VEC_A3(s4, v00);
    s0->vec1BF0[0] = 0.0f;
    s0->vec1BF0[1] = s0->f1F10;
    s0->vec1BF0[2] = 0.0f;
    s0->vec1BF0[3] = 0.0f;
    effect_target_make_scale_rot_mtx(1, s0->unk1BB0, s0->vec1BF0);
    copy_vec(s0->vec1BE0, v00);
    copy_vec(s0->vec1C00, v00);
    effect_target_set_org_mtx(1, s0->unk1BB0);
    ctx = &s0->ctx130;
    particle_mgr_start(s2, ctx, 0.04f, 1, 0, 0, 0);
    vec3_dir_to_pitch_yaw(v10, s4, s5);
    ctx->rot[0] = v10[0];
    ctx->p104 = (void *)blitz_ace_ball_trail_track;
    ctx->rot[1] = v10[1];
    copy_vec(s0->vec1C50, v10);
    s0->w1F20 = 12;
    s0->w1F24 = 1;
}
