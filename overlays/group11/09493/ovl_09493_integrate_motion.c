#include "common.h"
#include "vu0.h"

/* Integrate acceleration into the velocity vector. */
#define ADD_VELOCITY(velocity, acceleration)                                                       \
    __asm__ volatile(                                                                              \
        "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"    \
        :                                                                                          \
        : "r"(velocity), "r"(acceleration)                                                         \
        : "memory")

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    s32 unk0;
    s32 count;
} Cnt2258;

extern u8 *D_01B08E28;
extern Cnt2258 D_01B00880;

extern void func_002DD128(float *);
extern void func_002DD1C8(float *, float *, float);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE38(void *, void *, float *);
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
} State;
typedef struct {
    float mat00[12];
    State motion;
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
    /* DEBT(REG): Keep data in $4 for the assignment to it. */
    register u8 *data __asm__("$4") = D_01B08E28;
    Item2258 *it;
    int i;
    it = (Item2258 *)(data + 0x4F50);

    for (i = 0; i < D_01B00880.count; i++, it++) {
        State *m = &it->motion;
        /* DEBT(REG): Keep velocity in $4 for the ADD_VELOCITY operands. */
        register float *velocity __asm__("$4") = it->motion.velocity;
        /* DEBT(REG): Keep frames in $2 for the test ((frames = m->remaining) > 0). */
        register int frames __asm__("$2");
        if ((frames = m->remaining) > 0) {
            frames--;
            /* DEBT(ORDER): Keep frames live across this point. */
            __asm__("" : "+r"(frames));
            m->remaining = frames;
            {
                /* DEBT(REG): Keep mode in $3 for the test (mode == 1). */
                register int mode __asm__("$3") = m->active;
                if (mode == 1) {
                    float t;

                    float *position = it->motion.position;
                    /* DEBT(REG): Keep saved in $19 for the assignment from position. */
                    register float *saved __asm__("$19");
                    float *acceleration = it->motion.acceleration;
                    ADD_VELOCITY(velocity, acceleration);
                    saved = position;
                    VU0_LQC2(1, 0, position);
                    VU0_LQC2(2, 0, velocity);
                    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
                    VU0_SQC2(1, 0, saved);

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
                        Item2258 *base = it;
                        float *dst;
                        /* DEBT(ORDER): Require base at this point to constrain instruction scheduling. */
                        __asm__("" : : "r"(base));
                        dst = base->motion.translated;
                        /* DEBT(ORDER): Keep dst live across this point. */
                        __asm__("" : "+r"(dst));
                        copy_vec(dst, saved);
                    }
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
