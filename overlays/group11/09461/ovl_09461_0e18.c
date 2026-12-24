#include "impact_particle.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "../../types/Vec128.h"

extern s32 g_breath_start_delay;
extern s32 g_breath_emit_frames;
extern s32 g_breath_widen_frames;
extern s32 g_breath_travel_frames;
extern u8 g_effect_oef2_data;
extern u8 g_particle_mgr;

extern void effect_target_get_bone_pos(s32, s32, s32, float *);
extern float effect_target_get_yaw(s32);
extern ScaledImpactParticle *scaled_impact_particle_pool_alloc(void);
extern ShapeAnimation **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

static inline void *call_2b49a0(void *a0, s32 a1, s32 a2)
{
    return op_oef2_a_get(a0, a1, a2);
}

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void stone_breath_emit_cloud_step(void)
{
    ShapeAnimation *data;
    float mat[4][4];
    Vec128 vec40;
    s32 cnt;
    float t;
    float spread;
    /* DEBT(REG): Preserve the X angle in f22 across the random samples. */
    register float rx __asm__("$f22");
    float ry;
    float ang;
    s32 d54;
    s32 i;

    if (g_breath_start_delay > 0) {
        g_breath_start_delay--;
        return;
    }
    if (g_breath_emit_frames <= 0) {
        return;
    }
    g_breath_emit_frames--;
    if (g_breath_widen_frames > 0) {
        g_breath_widen_frames--;
    }
    cnt = g_breath_widen_frames;
    t = (float)cnt / 60.0f;
    spread = (1.0f - t) * 0.7853981852531433f + t * 0.3141592741012573f;
    effect_target_get_bone_pos(-1, 11, 0, vec40.v);
    rx = 0.0f;
    ry = effect_target_get_yaw(-1);
    rx = (op_random(0.15707963705062866f) + op_random_p(0.15707963705062866f)) + rx;
    ry += op_random(spread);
    if (rx > 3.1415927410125732f) {
        rx -= 6.2831854820251465f;
    } else if (rx < -3.1415927410125732f) {
        rx += 6.2831854820251465f;
    }
    ang = ry + 3.1415927410125732f;
    if (ang > 3.1415927410125732f) {
        ang -= 6.2831854820251465f;
    } else if (ang < -3.1415927410125732f) {
        ang += 6.2831854820251465f;
    }
    ry = ang;

    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, rx);
    sceVu0RotMatrixY(mat, mat, ry);

    d54 = g_breath_travel_frames;

    for (i = 0; i < 2; i++) {
        {
            ScaledImpactParticle *p1 = scaled_impact_particle_pool_alloc();
            float sc;
            if (p1 == 0) {
                return;
            }
            data = call_2b49a0(&g_effect_oef2_data, 9, 0);
            copy_vec(p1->motion.position, vec40.v);
            p1->motion.velocity[0] = 0.0f;
            p1->motion.velocity[1] = 0.0f;
            p1->motion.velocity[2] = op_random(1.5f) + 6.0f;
            p1->motion.velocity[3] = 0.0f;
            sceVu0ApplyMatrix(p1->motion.velocity, mat, p1->motion.velocity);
            p1->motion.velocity[3] = op_random(3.1415927410125732f);
            p1->motion.acceleration[0] = 0.0f;
            p1->motion.acceleration[1] = 0.0f;
            p1->motion.acceleration[2] = 0.0f;
            p1->motion.acceleration[3] = 1.0f;
            p1->motion.colorHold = (float)d54;
            shape_player_init(&p1->motion.animation, data);
            p1->motion.startColor.rgba[2] = 0x60;
            p1->motion.startColor.rgba[3] = (rand() % 0x41) + 0x20;
            p1->motion.endColor.rgba[3] = 0;
            p1->colorDuration = 8;
            sc = (op_random_p(1.0f) + 1.0f) * 0.30000001192092896f;
            p1->delay = 0;
            p1->startScale = 0.10000000149011612f;
            p1->endScale = 1.0f;
            p1->scaleDuration = 10;
            p1->scaleFrame = 0;
            p1->zOffset = -5.0f;
            p1->scale = sc;
            p1->floorY = sc * -18.0f;
        }

        {
            ScaledImpactParticle *p2 = scaled_impact_particle_pool_alloc();
            float sc;
            if (p2 == 0) {
                return;
            }
            data = *particle_mgr_get_shape_anim(&g_particle_mgr, 1);
            copy_vec(p2->motion.position, vec40.v);
            p2->motion.velocity[0] = 0.0f;
            p2->motion.velocity[1] = 0.0f;
            p2->motion.velocity[2] = op_random(1.0f) + 4.800000190734863f;
            p2->motion.velocity[3] = 0.0f;
            sceVu0ApplyMatrix(p2->motion.velocity, mat, p2->motion.velocity);
            p2->motion.velocity[3] = op_random(3.1415927410125732f);
            p2->motion.acceleration[0] = 0.0f;
            p2->motion.acceleration[1] = 0.0f;
            p2->motion.acceleration[2] = 0.0f;
            p2->motion.acceleration[3] = 1.0f;
            p2->motion.colorHold = (float)d54;
            shape_player_init(&p2->motion.animation, data);
            p2->motion.endColor.rgba[3] = 0;
            p2->colorDuration = 8;
            sc = (op_random_p(1.0f) + 1.0f) * 0.699999988079071f;
            p2->startScale = 0.10000000149011612f;
            p2->scaleDuration = 10;
            p2->zOffset = -5.0f;
            p2->delay = 0;
            p2->scale = sc;
            p2->endScale = 1.0f;
            p2->scaleFrame = 0;
            p2->floorY = sc * -10.0f;
        }
    }

    {
        ScaledImpactParticle *p3 = scaled_impact_particle_pool_alloc();
        float sc;
        if (p3 == 0) {
            return;
        }
        data = *particle_mgr_get_shape_anim(&g_particle_mgr, 2);
        copy_vec(p3->motion.position, vec40.v);
        p3->motion.velocity[0] = 0.0f;
        p3->motion.velocity[1] = 0.0f;
        p3->motion.velocity[2] = op_random(1.0f) + 16.799999237060547f;
        p3->motion.velocity[3] = 0.0f;
        sceVu0ApplyMatrix(p3->motion.velocity, mat, p3->motion.velocity);
        p3->motion.velocity[3] = op_random(3.1415927410125732f);
        p3->motion.colorHold = (float)d54;
        p3->motion.acceleration[0] = 0.0f;
        p3->motion.acceleration[2] = 0.0f;
        p3->motion.acceleration[3] = 1.0f;
        p3->motion.acceleration[1] = 0.20000000298023224f;
        shape_player_init(&p3->motion.animation, data);
        p3->colorDuration = 8;
        p3->motion.endColor.rgba[3] = 0;
        sc = (op_random_p(0.5f) + 1.0f) * 0.009999999776482582f;
        p3->stopOnLastFrame = 1;
        p3->floorY = 1000.0f;
        p3->zOffset = 0.0f;
        p3->delay = 0;
        p3->scale = sc;
    }
}
