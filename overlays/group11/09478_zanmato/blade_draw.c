#include "vu0.h"
#include "shared/math/effect_interpolation.h"
#include "shared/battle/attack/paired_scene.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/script/effect_script.h"
#include "ffx/mdc_model.h"

#include "shared/battle/resident_api.h"
#include "ffx/oef2.h"
typedef unsigned long u64;

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern Scene9478 *g_scene;
extern MdcHdr *g_blade_mdc;
extern u8 g_particle_mgr[];
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void zanmato_get_blade_tip_pos(float *out);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void particle_mgr_start(void *mgr, void *particle, s32 index, float scale, s32 delay, s32 trigger, s32 onFrame);
extern void effect_target_get_bone_pos(s32 idx, s32 bone, s32 offset, void *out);
extern void effect_color_flash_start(void *flash, s32 duration);
extern void effect_screen_fade_gray_start(void *fade, float from, float to, s32 frames, s32 delay);

extern void *effect_target_get_handle(s32 idx);
extern void effect_gs_set_test_gequal_zbuf_clamp(void);
extern void mtx_rot_zxy(float (*)[4], float *);
extern void effect_get_light_color_mtx(void *);
extern void mesh_draw_lit_entry(void *, void *, float (*)[4], float (*)[4], void *, s32);
extern void effect_gs_restore_test_zbuf_nowait(void);
extern void effect_gs_set_overlay_blend_state(void);
extern void zanmato_draw_blade_reflection(void *, void *, float (*)[4], float (*)[4], float (*)[4], float (*)[4], u64, s32, float);
extern void effect_gs_restore_test_zbuf(void);
extern void effect_target_make_scale_rot_mtx(s32, float (*)[4], float *);

/* Two sparks a frame at the tip of the blade; the first register of the script is the time they have left. */
void zanmato_blade_sparks_cb(EffectScript *script)
{
    float base[4];
    s32 alpha;
    s32 i;

    zanmato_get_blade_tip_pos(base);
    if (script->reg[0].number > 0) {
        script->reg[0].number--;
    }
    alpha = (script->reg[0].number << 7) / 80;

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
    Scene9478 *work = g_scene;
    ParticlePoseView *particle = &work->scene.particles.poses[5];
    ColorTrack *color_flash;

    particle_mgr_start(g_particle_mgr, particle, 5, 0.006f, 0, 0, 0);
    particle->rotation[1] = work->scene.heading;
    effect_target_get_bone_pos(-1, 76, 0, particle->translation);

    particle = &work->scene.particles.poses[9];
    particle_mgr_start(g_particle_mgr, particle, 9, 0.03f, 60, 0, 0);
    COPY_VEC(particle->translation, work->scene.origin.f);
    particle->translation[1] -= 0.5f;
    particle->rotation[1] = work->scene.heading;

    color_flash = &work->scene.effects.screen.flashes[0];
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
    effect_screen_fade_gray_start(&work->scene.effects.screen.fades[1], 0.7f, 0.5f, 30, 0);
}

void zanmato_blade_draw_task(P8Task *task)
{
    float bladeMatrix[4][4];
    float reflectionMatrix[4][4];
    float envMatrix[4][4];
    float textureMatrix[4][4];
    float normalMatrix[4][4];
    float lightColors[4][4];
    float offset[4];
    Scene9478 *work = g_scene;
    void *chr_handle = effect_target_get_handle(0);
    MdcHdr *blade;
    u64 *tex;

    Ch_TextureSetImageBase(chr_handle, -1, 15360);
    Ch_TextureSetClutBase(chr_handle, -1, 12000);
    Ch_TextureLoadImage(chr_handle, -1);
    Ch_TextureLoadClut(chr_handle, -1);
    sceGsSyncPath(0, 0);
    effect_gs_set_test_gequal_zbuf_clamp();

    work->scene.offsetY -= 0.08f;
    work->scene.offsetZ -= 0.004f;
    if (work->scene.spinDelay > 0) {
        work->scene.spinDelay--;
    } else if (work->scene.spinFrames > 0) {
        work->scene.spinFrames--;
        wrap_angle(&work->scene.angle, 0.031415928f);
    }

    offset[0] = 0.0f;
    offset[1] = -work->scene.offsetY;
    offset[2] = -work->scene.offsetZ;
    offset[3] = 1.0f;
    sceVu0UnitMatrix(bladeMatrix);
    mtx_rot_zxy(bladeMatrix, work->scene.poses[1].rotation.f);
    sceVu0ApplyMatrix(offset, bladeMatrix, offset);
    {
        float half = 0.5f;
        VU0_SCALE_XYZW_VF1_INPLACE(offset, half);
    }
    VU0_ADD_XYZ_INPLACE(work->scene.transforms[1].m[3], offset);

    offset[0] = 0.0f;
    offset[1] = work->scene.offsetY;
    offset[2] = work->scene.offsetZ;
    offset[3] = 1.0f;
    sceVu0UnitMatrix(bladeMatrix);
    mtx_rot_zxy(bladeMatrix, work->scene.poses[1].rotation.f);
    sceVu0ApplyMatrix(offset, bladeMatrix, offset);
    sceVu0CopyMatrix(bladeMatrix, work->scene.transforms[1].m);
    VU0_ADD_XYZ_INPLACE(bladeMatrix[3], offset);

    blade = g_blade_mdc;
    effect_get_light_color_mtx(lightColors);
    {
        void *first = &blade->entries[0];
        sceVu0UnitMatrix(normalMatrix);
        mtx_rot_zxy(normalMatrix, work->scene.poses[0].rotation.f);

        mesh_draw_lit_entry(chr_handle, first, work->scene.transforms[1].m, normalMatrix, lightColors, 128);
        mesh_draw_lit_entry(chr_handle, &blade->entries[1], bladeMatrix, normalMatrix, lightColors, 128);
        mesh_draw_lit_entry(chr_handle, &blade->entries[2], bladeMatrix, normalMatrix, lightColors, 128);
    }
    effect_gs_restore_test_zbuf_nowait();
    effect_gs_set_overlay_blend_state();

    sceVu0UnitMatrix(reflectionMatrix);
    sceVu0RotMatrixX(reflectionMatrix, reflectionMatrix, -1.5707964f);
    sceVu0RotMatrixY(reflectionMatrix, reflectionMatrix, 1.5707964f);
    reflectionMatrix[3][0] = 1400.0f;
    reflectionMatrix[3][1] = -900.0f - work->scene.offsetY * 80.0f;
    reflectionMatrix[3][2] = -420.0f;

    sceVu0UnitMatrix(envMatrix);
    mtx_rot_zxy(envMatrix, work->scene.poses[1].rotation.f);
    sceVu0UnitMatrix(textureMatrix);
    sceVu0RotMatrixY(textureMatrix, textureMatrix, work->scene.angle);

    {
        MdcHdr *blade2 = g_blade_mdc;
#ifdef FFX_EFFECT_JP
        tex = (u64 *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 10);
#else
        tex = (u64 *)op_oef2_a_get(&g_effect_oef2_data, OEF2_TABLE_TEXTURES, 11);
#endif
        zanmato_draw_blade_reflection(chr_handle, &blade2->entries[2], bladeMatrix, reflectionMatrix, envMatrix, textureMatrix, *tex, 96, 80.0f);
    }
    effect_gs_restore_test_zbuf();

    Ch_TextureSetImageBase(chr_handle, -1, -1);
    Ch_TextureSetClutBase(chr_handle, -1, -1);
}
