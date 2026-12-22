#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
static inline void copy_vec(void *dst, void *src) {
    /* DEBT(ORDER): Keep lq/sq split so ee-gcc keeps spill slots at 92(sp)/88(sp)/84(sp) (merging rotates them to 88/84/92). */
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

/* Subtract the interpolated position from the spline endpoint. */
#define ENDPOINT_DELTA(end, delta)                                                                 \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%1)"    \
        :                                                                                          \
        : "r"(end), "r"(delta)                                                                     \
        : "memory")

/* Advance the fading particle by its displacement vector. */
#define ADVANCE_POSITION(pos, velocity)                                                            \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"    \
        :                                                                                          \
        : "r"(pos), "r"(velocity)                                                                  \
        : "memory")

extern u8 *D_01B08E28;
extern u8 D_01B08D60[];

extern void mtx_scale_xyz(float *, float);
extern float bezier_eval_cubic(float, float, float, float, float);
extern void animated_trail_draw(void *, float *, float *);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

typedef struct {
    float p00[4];
    float p10[4];
    float p20[4];
    float p30[4];
    float p40[4];
    float p50[4];
    u8 object[0x130];
    u8 render[0x210];
    u8 color[4];
    u8 pad3a4[0x1C];
    int remaining;
    int duration;
    int fade;
    int pad3CC;
} Item1CA0_09493;

void func_01B01608(void) {
    float mat[16];
    float vec[4];
    u8 *s = D_01B08E28;
    Item1CA0_09493 *it;
    s32 i;

    sceVu0UnitMatrix(mat);
    mtx_scale_xyz(mat, 0.06f);

    it = (Item1CA0_09493 *)(s + 0x1250);
    for (i = 0; i < 16; it++, i++) {
        int fade;
        float *endpoint;
        if (it->remaining > 0) {
            float t;
            s32 j;

            endpoint = it->p30;
            it->remaining--;
            t = (float)it->remaining / (float)it->duration;
            for (j = 0; j < 3; j++) {
                vec[j] = bezier_eval_cubic(endpoint[j], it->p20[j], it->p10[j], it->p00[j], t);
            }
            animated_trail_draw(it->render, mat, vec);
            if (it->remaining == 0) {
                u8 *obj = it->object;
                particle_mgr_start(D_01B08D60, obj, 2, 0, 0, 0, (op_random(0.5f) + 1.0f) * 0.3f);
                *(float *)(obj + 0xC4) = *(float *)(s + 0xFB4);
                copy_vec(it->object + 0xD0, endpoint);
                copy_vec(it->p40, endpoint);
                t = 1.0f / (float)it->duration;
                for (j = 0; j < 3; j++) {
                    it->p50[j] = bezier_eval_cubic(endpoint[j], it->p20[j], it->p10[j], it->p00[j], t);
                }
                ENDPOINT_DELTA(endpoint, it->p50);
                {
                    int frames = 16;
                    it->fade = frames;
                }
            }
        } else if ((fade = it->fade) > 0) {
            int divisor;
            float *pos = it->p40;
            int numerator;
            fade--;
            numerator = fade * 128;
            it->fade = fade;
            divisor = 16;
            it->color[3] = numerator / divisor;
            {
                /* DEBT(REG): Keep velocity in $3 for the ADVANCE_POSITION operands. */
                register float *velocity __asm__("$3") = it->p50;
                ADVANCE_POSITION(pos, velocity);
            }
            animated_trail_draw(it->render, mat, pos);
        }
    }
}
