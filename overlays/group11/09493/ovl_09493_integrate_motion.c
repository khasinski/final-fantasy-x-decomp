#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"

/* Integrate acceleration into the velocity vector. */
#define ADD_VELOCITY(velocity, acceleration)                                                       \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"    \
        :                                                                                          \
        : "r"(velocity), "r"(acceleration)                                                         \
        : "memory")

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    s32 unk0;
    s32 count;
} Cnt2258;

extern u8 *D_01B08E28;
extern Cnt2258 D_01B00880;

extern void func_01B03968(s32, s32);
extern s32 func_01B024A8(s32);
extern void func_01B03A58(s32, s32);

extern void func_01B02828(int, float *);

typedef struct {
    float position[4];
    float rotated[12];
    float translated[4];
    float angles[4], ends[4], limit[4], velocity[4], acceleration[4];
    int remaining, duration, rotate, active;
} State_09493_integrate_motion;
typedef struct {
    float mat00[12];
    State_09493_integrate_motion motion;
} Item2258;

static inline float lerp_ang(float a, float b, float t) {
    float r = a * (1.0f - t) + b * t;
    if (r > 3.1415927f) {
        r -= 6.2831855f;
    } else if (r < -3.1415927f) {
        r += 6.2831855f;
    }
    return r;
}

void func_01B01C90(void) {
    float mat[16];
    u8 *data = D_01B08E28;
    Item2258 *it;
    int i;
    it = (Item2258 *)(data + 0x4F50);

    for (i = 0; i < D_01B00880.count; i++, it++) {
        State_09493_integrate_motion *m = &it->motion;
        float *velocity = it->motion.velocity;
        if (m->remaining > 0) {
            m->remaining--;
            if (m->active == 1) {
                float t;

                float *position = it->motion.position;
                float *saved;
                float *acceleration = it->motion.acceleration;
                ADD_VELOCITY(velocity, acceleration);
                saved = position;
                __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                                 "lqc2     $vf2, 0(%1)\n"
                                 "vadd.xyz $vf1, $vf1, $vf2\n"
                                 "sqc2     $vf1, 0(%2)"
                                 :
                                 : "r"(position), "r"(velocity), "r"(saved)
                                 : "memory");

                t = (float)it->motion.remaining / (float)m->duration;
                m->angles[0] = lerp_ang(m->ends[0], 0.0f, t);
                m->angles[1] = lerp_ang(m->ends[1], 0.0f, t);
                m->angles[2] = lerp_ang(m->ends[2], 0.0f, t);

                if (m->rotate == 1) {
                    func_002DD128(mat);
                    func_002DD1C8(mat, mat, m->angles[2]);
                    func_002DD270(mat, mat, m->angles[0]);
                    func_002DD318(mat, mat, m->angles[1]);
                    func_002DCE38(it->motion.rotated, it->mat00, mat);
                }
                {
                    float *dst;
                    Item2258 *base = it;
                    dst = base->motion.translated;
                    copy_vec(dst, saved);
                }
            }
            if (m->remaining == 0) {
                func_01B03968(i, 0);
                func_01B02828(i, it->motion.translated);
                func_01B03A58(func_01B024A8(i), 0);
            }
        }
    }
}
