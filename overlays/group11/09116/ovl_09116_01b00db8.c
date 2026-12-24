#include "impact_particle.h"
#include "ffx/oef2.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"
extern s32 g_breath_travel_frames;
extern s32 g_breath_start_delay;
extern s32 g_breath_emit_frames;
extern s32 g_breath_fade_delay_frames;
extern u8 g_particle_mgr[];
extern Oef2Hdr g_effect_oef2_data;

extern ImpactParticle *impact_particle_pool_alloc(void);
extern void effect_target_get_bone_mtx_unscaled(s32, s32, float *);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

static __inline__ float wrap_rad_9116(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void cone_breath_emit_cloud_step(void) {
    float mat0[16];
    float mat1[16];
    float pos[4];
    float off[4];
    s32 i;
    s32 frame;
    ImpactParticle *elem;
    ShapeAnimation *tex;

    if (g_breath_start_delay > 0) {
        g_breath_start_delay--;
        return;
    }
    if (g_breath_emit_frames == 0) {
        if (g_breath_fade_delay_frames > 0) {
            g_breath_fade_delay_frames--;
        }
        return;
    }
    g_breath_emit_frames--;

    {
        float rx;
        float ry;
        float pi;
        float f0;
        float fa0;

        f0 = op_random(0.15707964f);
        rx = -2.268928f;
        fa0 = 1.5707964f;
        ry = -1.5707964f;
        rx = f0 + rx;
        f0 = op_random(fa0);
        pi = 3.1415927f;
        ry = f0 + ry;

        sceVu0UnitMatrix(mat0);
        {
            float a = rx;
            if (a > pi) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            sceVu0RotMatrixX(mat0, mat0, a);
        }
        sceVu0RotMatrixY(mat0, mat0, wrap_rad_9116(ry));
    }

    effect_target_get_bone_mtx_unscaled(-1, 16, mat1);
    sceVu0MulMatrix(mat1, mat1, mat0);

    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 7.0f;
    off[3] = 1.0f;
    sceVu0CopyMatrix(mat0, mat1);
    mat0[12] = mat0[13] = mat0[14] = 0.0f;
    sceVu0ApplyMatrix(off, mat0, off);

    MMI_COPY_VEC_A3(pos, &mat1[12]);
    OVL_ADD_XYZ_SPLIT(pos, pos, off);

    frame = g_breath_travel_frames;
    for (i = 0; i < 2; i++) {
        elem = impact_particle_pool_alloc();
        if (elem == 0) {
            return;
        }
        tex = op_oef2_a_get(&g_effect_oef2_data, 9, 0);
        MMI_COPY_VEC_A3(elem->motion.position, pos);
        elem->motion.velocity[0] = 0.0f;
        elem->motion.velocity[1] = 0.0f;
        elem->motion.velocity[2] = op_random(1.5f) + 2.5f;
        elem->motion.velocity[3] = 0.0f;
        sceVu0ApplyMatrix(elem->motion.velocity, mat1, elem->motion.velocity);
        elem->motion.velocity[3] = op_random(3.1415927f);
        elem->motion.acceleration[0] = 0.0f;
        elem->motion.acceleration[1] = 0.0f;
        elem->motion.acceleration[2] = 0.0f;
        elem->motion.acceleration[3] = 1.0f;
        elem->motion.colorHold = (float)frame;
        shape_player_init(&elem->motion.animation, tex);
        elem->motion.startColor.rgba[2] = 0x60;
        elem->motion.startColor.rgba[3] = (rand() % 65) + 32;
        elem->motion.endColor.rgba[3] = 0;
        elem->colorDuration = 8;
        elem->scale = (op_random_p(1.0f) + 1.0f) * 0.3f;
        elem->zOffset = -20.0f;
        elem->floorY = -6.0f;
        elem->delay = 0;

        elem = impact_particle_pool_alloc();
        if (elem == 0) {
            return;
        }
        tex = *particle_mgr_get_shape_anim(g_particle_mgr, 1);
        MMI_COPY_VEC_A3(elem->motion.position, pos);
        elem->motion.velocity[0] = 0.0f;
        elem->motion.velocity[1] = 0.0f;
        elem->motion.velocity[2] = op_random(1.0f) + 2.0f;
        elem->motion.velocity[3] = 0.0f;
        sceVu0ApplyMatrix(elem->motion.velocity, mat1, elem->motion.velocity);
        elem->motion.velocity[3] = op_random(3.1415927f);
        elem->motion.acceleration[0] = 0.0f;
        elem->motion.acceleration[1] = 0.0f;
        elem->motion.acceleration[2] = 0.0f;
        elem->motion.acceleration[3] = 1.0f;
        elem->motion.colorHold = (float)frame;
        shape_player_init(&elem->motion.animation, tex);
        elem->motion.endColor.rgba[3] = 0;
        elem->colorDuration = 8;
        elem->scale = (op_random_p(1.0f) + 1.0f) * 0.5f;
        elem->zOffset = -20.0f;
        elem->floorY = -6.0f;
        elem->delay = 0;
    }

    elem = impact_particle_pool_alloc();
    if (elem == 0) {
        return;
    }
    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 2);
    MMI_COPY_VEC_A3(elem->motion.position, pos);
    elem->motion.velocity[0] = 0.0f;
    elem->motion.velocity[1] = 0.0f;
    elem->motion.velocity[2] = op_random(1.0f) + 7.0f;
    elem->motion.velocity[3] = 0.0f;
    sceVu0ApplyMatrix(elem->motion.velocity, mat1, elem->motion.velocity);
    elem->motion.velocity[3] = op_random(3.1415927f);
    elem->motion.acceleration[0] = 0.0f;
    elem->motion.acceleration[1] = 0.2f;
    elem->motion.acceleration[2] = 0.0f;
    elem->motion.acceleration[3] = 1.0f;
    elem->motion.colorHold = (float)frame;
    shape_player_init(&elem->motion.animation, tex);
    elem->motion.endColor.rgba[3] = 0;
    elem->colorDuration = 8;
    elem->scale = (op_random_p(0.5f) + 1.0f) * 0.01f;
    elem->zOffset = 0.0f;
    elem->floorY = 1000.0f;
    elem->delay = 0;
    elem->stopOnLastFrame = 1;
}
