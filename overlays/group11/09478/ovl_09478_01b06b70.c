#include "vu0.h"
#include "paired_scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef unsigned long u64;

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

typedef struct Emitter6B70 {
    u8 pad00[0x2C];
    s32 timer;                /* 0x2C */
} Emitter6B70;

typedef struct Res300 {
    u8 pad00[0x10];
    u8 sub10[0x10];
    u8 sub20[0x10];
    u8 sub30[0x10];
} Res300;

extern Scene9478 *D_01B102F0;
extern Res300 *D_01B10300;
extern u8 D_01B101A8[];
struct Oef2Hdr;
extern struct Oef2Hdr D_01B167A0;

extern void zanmato_get_blade_tip_pos(float *out);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void particle_mgr_start(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, float f);
extern void effect_target_get_bone_pos(s32 a0, s32 a1, s32 a2, void *a3);
extern void effect_color_flash_start(void *a0, s32 a1);
extern void effect_screen_fade_gray_start(void *a0, s32 a1, s32 a2, float f12, float f13);

extern void *effect_target_get_handle(s32 a0);
extern s32 Ch_TextureSetImageBase(void *a0, s32 a1, s32 a2);
extern s32 Ch_TextureSetClutBase(void *a0, s32 a1, s32 a2);
extern void Ch_TextureLoadClut(void *a0, s32 a1);
extern void effect_gs_set_test_gequal_zbuf_clamp(void);
extern void mtx_rot_zxy(float (*)[4], float *);
extern void effect_get_light_color_mtx(void *);
extern void mesh_draw_lit_entry(void *, void *, float (*)[4], float (*)[4], void *, s32);
extern void func_01B05050(void);
extern void effect_gs_set_overlay_blend_state(void);
extern void zanmato_draw_blade_reflection(void *, void *, float (*)[4], float (*)[4], float (*)[4], float (*)[4], u64, s32, float);
extern void effect_gs_restore_test_zbuf(void);
extern void effect_target_make_scale_rot_mtx(s32, float (*)[4]);

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void zanmato_blade_sparks_cb(Emitter6B70 *em)
{
    float base[4];
    s32 alpha;
    s32 i;

    zanmato_get_blade_tip_pos(base);
    if (em->timer > 0) {
        em->timer--;
    }
    alpha = (em->timer << 7) / 80;

    i = 0;
    do {
        AnimatedParticleSlot *p = animated_particle_pool_alloc();
        if (p == 0) {
            break;
        }
        shape_player_init(&p->animation, op_oef2_a_get(&D_01B167A0, 9, 0));
        COPY_VEC(p->pos, base);
        p->pos[0] += op_random(2.0f);
        p->pos[2] += op_random(2.0f);
        p->velocity[0] = op_random(0.03f);
        p->velocity[1] = op_random(0.04f) + 0.1f;
        p->velocity[2] = op_random(0.03f);
        p->angle = op_random(3.1415927f);
        p->acceleration[0] = p->velocity[0] * -0.01f;
        p->acceleration[1] = 0.003f;
        p->acceleration[2] = p->velocity[2] * -0.01f;
        p->accelerationScale = 1.0f;
        p->baseScale = op_random(0.025f) + 0.1f;
        p->life = 32;
        p->colorDuration = 0;
        p->endColor.rgba[3] = alpha;
        i++;
    } while (i < 2);
}

void zanmato_slash_flash_start(void)
{
    Scene9478 *g = D_01B102F0;
    ParticlePoseView *s2 = &g->scene.particles.poses[5];
    ColorTrack *v0;

    particle_mgr_start(D_01B101A8, s2, 5, 0, 0, 0, 0.006f);
    s2->rotation[1] = g->scene.heading;
    effect_target_get_bone_pos(-1, 76, 0, s2->translation);

    s2 = &g->scene.particles.poses[9];
    particle_mgr_start(D_01B101A8, s2, 9, 60, 0, 0, 0.03f);
    COPY_VEC(s2->translation, g->scene.origin.f);
    s2->translation[1] -= 0.5f;
    s2->rotation[1] = g->scene.heading;

    v0 = &g->scene.effects.screen.color;
    v0->start[3] = 128;
    v0->start[2] = 128;
    v0->start[1] = 128;
    v0->start[0] = 128;
    v0->end[0] = 128;
    v0->end[1] = 128;
    v0->end[2] = 128;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 72;
    v0->fix = 0;
    effect_color_flash_start(v0, 20);
    effect_screen_fade_gray_start(g->scene.effects.screen.sub17F0, 30, 0, 0.7f, 0.5f);
}

void zanmato_blade_draw_task(void)
{
    float m00[4][4];          /* sp+0x00 */
    float m40[4][4];          /* sp+0x40 */
    float m80[4][4];          /* sp+0x80 */
    float mC0[4][4];          /* sp+0xC0 */
    float m100[4][4];         /* sp+0x100 */
    u8 st140[0x40];           /* sp+0x140 */
    float v180[4];            /* sp+0x180 */
    Scene9478 *g = D_01B102F0;
    void *s8 = effect_target_get_handle(0);
    Res300 *res;
    u64 *tex;

    Ch_TextureSetImageBase(s8, -1, 15360);
    Ch_TextureSetClutBase(s8, -1, 12000);
    Ch_TextureLoadImage(s8, -1);
    Ch_TextureLoadClut(s8, -1);
    func_002DA610(0, 0);
    effect_gs_set_test_gequal_zbuf_clamp();

    g->scene.offsetY -= 0.08f;
    g->scene.offsetZ -= 0.004f;
    if (g->scene.spinDelay > 0) {
        g->scene.spinDelay--;
    } else if (g->scene.spinFrames > 0) {
        g->scene.spinFrames--;
        wrap_angle(&g->scene.angle, 0.031415928f);
    }

    v180[0] = 0.0f;
    v180[1] = -g->scene.offsetY;
    v180[2] = -g->scene.offsetZ;
    v180[3] = 1.0f;
    sceVu0UnitMatrix(m00);
    mtx_rot_zxy(m00, g->scene.poses[1].rotation.f);
    sceVu0ApplyMatrix(v180, m00, v180);
    {
        float half = 0.5f;
        VU0_SCALE_XYZW_VF1_INPLACE(v180, half);
    }
    VU0_ADD_XYZ_INPLACE(g->scene.transforms[1].m[3], v180);

    v180[0] = 0.0f;
    v180[1] = g->scene.offsetY;
    v180[2] = g->scene.offsetZ;
    v180[3] = 1.0f;
    sceVu0UnitMatrix(m00);
    mtx_rot_zxy(m00, g->scene.poses[1].rotation.f);
    sceVu0ApplyMatrix(v180, m00, v180);
    sceVu0CopyMatrix(m00, g->scene.transforms[1].m);
    VU0_ADD_XYZ_INPLACE(m00[3], v180);

    res = D_01B10300;
    effect_get_light_color_mtx(st140);
    {
        void *sub10 = res->sub10;
        sceVu0UnitMatrix(m100);
        mtx_rot_zxy(m100, g->scene.poses[0].rotation.f);

        mesh_draw_lit_entry(s8, sub10, g->scene.transforms[1].m, m100, st140, 128);
        mesh_draw_lit_entry(s8, res->sub20, m00, m100, st140, 128);
        mesh_draw_lit_entry(s8, res->sub30, m00, m100, st140, 128);
    }
    func_01B05050();
    effect_gs_set_overlay_blend_state();

    sceVu0UnitMatrix(m40);
    sceVu0RotMatrixX(m40, m40, -1.5707964f);
    sceVu0RotMatrixY(m40, m40, 1.5707964f);
    m40[3][0] = 1400.0f;
    m40[3][1] = -900.0f - g->scene.offsetY * 80.0f;
    m40[3][2] = -420.0f;

    sceVu0UnitMatrix(m80);
    mtx_rot_zxy(m80, g->scene.poses[1].rotation.f);
    sceVu0UnitMatrix(mC0);
    sceVu0RotMatrixY(mC0, mC0, g->scene.angle);

    {
        Res300 *res2 = D_01B10300;
        tex = (u64 *)op_oef2_a_get(&D_01B167A0, 2, 11);
        zanmato_draw_blade_reflection(s8, res2->sub30, m00, m40, m80, mC0, *tex, 96, 80.0f);
    }
    effect_gs_restore_test_zbuf();

    Ch_TextureSetImageBase(s8, -1, -1);
    Ch_TextureSetClutBase(s8, -1, -1);
}
