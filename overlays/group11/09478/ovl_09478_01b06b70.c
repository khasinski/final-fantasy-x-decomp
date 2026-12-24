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

extern Scene9478 *g_scene;
extern Res300 *g_blade_mdc;
extern u8 g_particle_mgr[];
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void zanmato_get_blade_tip_pos(float *out);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void particle_mgr_start(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, float f);
extern void effect_target_get_bone_pos(s32 a0, s32 a1, s32 a2, void *a3);
extern void effect_color_flash_start(void *a0, s32 a1);
extern void effect_screen_fade_gray_start(void *a0, s32 a1, s32 a2, float f12, float f13);

extern void *effect_target_get_handle(s32 a0);
extern void effect_gs_set_test_gequal_zbuf_clamp(void);
extern void mtx_rot_zxy(float (*)[4], float *);
extern void effect_get_light_color_mtx(void *);
extern void mesh_draw_lit_entry(void *, void *, float (*)[4], float (*)[4], void *, s32);
extern void effect_gs_restore_test_zbuf_nowait(void);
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
        shape_player_init(&p->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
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
    Scene9478 *g = g_scene;
    ParticlePoseView *particle = &g->scene.particles.poses[5];
    ColorTrack *color_flash;

    particle_mgr_start(g_particle_mgr, particle, 5, 0, 0, 0, 0.006f);
    particle->rotation[1] = g->scene.heading;
    effect_target_get_bone_pos(-1, 76, 0, particle->translation);

    particle = &g->scene.particles.poses[9];
    particle_mgr_start(g_particle_mgr, particle, 9, 60, 0, 0, 0.03f);
    COPY_VEC(particle->translation, g->scene.origin.f);
    particle->translation[1] -= 0.5f;
    particle->rotation[1] = g->scene.heading;

    color_flash = &g->scene.effects.screen.flashes[0];
    color_flash->start[3] = 128;
    color_flash->start[2] = 128;
    color_flash->start[1] = 128;
    color_flash->start[0] = 128;
    color_flash->end[0] = 128;
    color_flash->end[1] = 128;
    color_flash->end[2] = 128;
    color_flash->end[3] = 0;
    color_flash->delay = 0;
    color_flash->blend = 72;
    color_flash->fix = 0;
    effect_color_flash_start(color_flash, 20);
    effect_screen_fade_gray_start(&g->scene.effects.screen.fades[1], 30, 0, 0.7f, 0.5f);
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
    Scene9478 *g = g_scene;
    void *chr_handle = effect_target_get_handle(0);
    Res300 *res;
    u64 *tex;

    Ch_TextureSetImageBase(chr_handle, -1, 15360);
    Ch_TextureSetClutBase(chr_handle, -1, 12000);
    Ch_TextureLoadImage(chr_handle, -1);
    Ch_TextureLoadClut(chr_handle, -1);
    sceGsSyncPath(0, 0);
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

    res = g_blade_mdc;
    effect_get_light_color_mtx(st140);
    {
        void *sub10 = res->sub10;
        sceVu0UnitMatrix(m100);
        mtx_rot_zxy(m100, g->scene.poses[0].rotation.f);

        mesh_draw_lit_entry(chr_handle, sub10, g->scene.transforms[1].m, m100, st140, 128);
        mesh_draw_lit_entry(chr_handle, res->sub20, m00, m100, st140, 128);
        mesh_draw_lit_entry(chr_handle, res->sub30, m00, m100, st140, 128);
    }
    effect_gs_restore_test_zbuf_nowait();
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
        Res300 *res2 = g_blade_mdc;
        tex = (u64 *)op_oef2_a_get(&g_effect_oef2_data, 2, 11);
        zanmato_draw_blade_reflection(chr_handle, res2->sub30, m00, m40, m80, mC0, *tex, 96, 80.0f);
    }
    effect_gs_restore_test_zbuf();

    Ch_TextureSetImageBase(chr_handle, -1, -1);
    Ch_TextureSetClutBase(chr_handle, -1, -1);
}
