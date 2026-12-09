/* Draw a fading trail of rotating sprites along the sixteen most recent source positions. */
#include "vu0.h"

typedef float Vector[4];
typedef struct TrailSource TrailSource;
typedef struct {
    s16 imageOffset, duration;
    u8 flags, pad[3];
} AnimationFrame;
typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
    AnimationFrame frames[1];
} Animation;
typedef struct {
    TrailSource *source;
    u8 flags, mark;
} Visit;
typedef struct {
    void *slots[7];
    void (*visit)(Visit *);
} Methods;
struct TrailSource {
    Methods *methods;
    u8 pad04[0xcc];
    Vector position;
};
typedef struct {
    u8 pad00[0x18];
    u32 state;
    unsigned int ticks;
    int timer, samples;
    float opacity;
    Animation *animation;
    TrailSource *source;
    u8 pad34[12];
    Vector history[16];
    u8 first[0x30], second[0x30], rotation[0x30], emitter[0x238];
} Trail;
typedef struct {
    void *handle;
    Trail *trail;
} Task;
typedef struct {
    u16 pad00, intensity;
    u8 color[4];
    u32 field08;
    u16 field0c, field0e;
    void *matrix, *packet;
    u8 field18, pad19[3];
    u32 field1c;
    u8 pad20[16];
} Draw;

extern u8 D_01B008E4;
extern Vector D_01B00760[4], D_01B00810[4], D_01B00850[4];
extern void *D_01B00048;
extern float eff_sin_t[4096];
extern void func_002DD0B0(void *, void *), func_002DD0C0(void *, void *);
extern void func_002DD038(void *, void *, void *), func_002DCFB8(void *, void *, float);
extern void func_002DD128(void *);
extern float KeVu0VecLen(void *);
extern void *func_002CD590(void *, void *);
extern void func_01B0B8F8(void *), func_01B0B800(void *), func_01B0BD78(void *),
    func_01B0BCD0(void *), func_01B0CA30(void *), func_01B0C988(void *),
    func_01B10968(void *), func_01B10940(void *);

void func_01B04470(Task *task)
{
    struct {
        u8 pad00[0x80];
        Vector basis[4], matrix[4], current, previous, difference, next, color, colorStep, rotation;
        Draw draw;
        Visit visit;
        u8 pad1a8[8];
        void *release[10];
    } work;
    Trail *trail = task->trail;
    Vector *history;
    Animation *shape;
    int index, stop, copies;
    int first;
    unsigned int seed;
    float opacity, scale, spacing, remaining, distance, length;

    work.visit.source = trail->source;
    work.visit.mark = D_01B008E4;
    work.visit.source->methods->visit(&work.visit);
retry:
    switch (trail->state) {
    case 0:
        if (trail->timer > 0)
            break;
        trail->state++;
        trail->opacity = 1.0f;
        trail->timer = 20;
        trail->ticks = 0;
        trail->samples = 0;
        break;
    case 1:
        if (trail->timer <= 0) {
            trail->opacity -= 0.06666667f;
            if (trail->opacity <= 0) {
                trail->state = 0x1000;
                goto retry;
            }
            opacity = trail->opacity;
        } else {
            opacity = 1.0f;
        }
        index = 15 - trail->samples % 16;
        first = index;
        func_002DD0B0(trail->history[index], trail->source->position);
        if (++trail->samples < 2)
            break;
        {
            float *color = work.color;
            int duration, frameCount;
            unsigned int clock;
            AnimationFrame *entries;
            float fade = 0.003968254f;
            work.color[0] = 128;
            work.color[1] = 110;
            work.color[2] = 60;
            work.color[3] = opacity * 64.0f;
            work.current[0] = 128;
            work.current[1] = 0;
            work.current[2] = 0;
            work.current[3] = 0;

            seed = 0;
            copies = 64;
            /* DEBT(REG): The retail draw count remains live across the setup calls. */
            /* DEBT(ORDER): Keep copies live across this point. */
            __asm__("" : "+r"(copies));
            func_002DD038(work.previous, color, work.current);
            history = trail->history;
            /* DEBT(ORDER): Require history at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(history));
            func_002DCFB8(work.colorStep, work.previous, 63);
            spacing = scale = 0.3f;
            work.draw.field18 = 0;
            work.draw.intensity = 128;
            work.draw.matrix = work.matrix;
            work.draw.field08 = 0;
            work.draw.field0c = work.draw.field0e = 0;
            work.draw.field1c = 0;
            shape = trail->animation;
            func_002DD0C0(work.basis, D_01B00760);
            work.basis[0][0] *= 0.2f;
            work.basis[1][1] *= 0.2f;
            work.basis[2][2] *= 0.2f;
            func_002DD128(work.matrix);
            stop = trail->samples < 17 ? 0 : first;
            /* DEBT(ORDER): Require copies at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(copies));
            func_002DD0B0(work.current, history[index]);
            index++;
            func_002DD0B0(work.previous, work.current);
            if (first == 15)
                index = 0;
            func_002DD0B0(work.next, history[index]);
            func_002DD038(work.difference, work.next, work.previous);
            distance = KeVu0VecLen(work.difference);
            clock = trail->ticks;
            frameCount = shape->count;
            duration = shape->frames[0].duration;
            entries = shape->frames;
            length = distance;
            remaining = spacing;
            for (;;) {
                unsigned int frame;
                u8 *image;
                seed = (seed * 2061 + 7) & 0xffff;
                frame = (clock + seed) / duration % frameCount;
                image = (u8 *)shape + entries[frame].imageOffset;
                /* DEBT(ORDER): Require work.color, work.draw.color at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(work.color), "r"(work.draw.color));
                VU0_KE_FTOI0_SB4(work.draw.color, work.color);
                VU0_KE_SCALE_XYZ(work.matrix[0], work.basis[0], scale);
                VU0_KE_SCALE_XYZ(work.matrix[1], work.basis[1], scale);
                VU0_KE_APPLY_MATRIX(work.matrix[3], D_01B00810, work.current);
                work.rotation[0] = eff_sin_t[seed >> 4];
                work.rotation[1] = eff_sin_t[((seed + 0x4000) >> 4) & 0xfff];
                VU0_LQC2(30, 0, work.matrix);
                VU0_LQC2(29, 0x10, work.matrix);
                VU0_LQC2(31, 0, work.rotation);
                VU0_OP("vmove.xyzw $vf28, $vf30");
                VU0_OP("vmulay.xyzw ACC, $vf30, $vf31y");
                VU0_OP("vmaddx.xyzw $vf30, $vf29, $vf31x");
                VU0_OP("vmulay.xyzw ACC, $vf29, $vf31y");
                VU0_OP("vmsubx.xyzw $vf29, $vf28, $vf31x");
                VU0_SQC2(30, 0, work.matrix);
                VU0_SQC2(29, 0x10, work.matrix);
                VU0_MUL_MATRIX(work.matrix, D_01B00850, work.matrix);
                work.draw.packet = D_01B00048;
                D_01B00048 = func_002CD590(image, &work.draw);
                if (--copies == 0)
                    goto endTrail;
                VU0_KE_SUB_XYZW(color, color, work.colorStep);
                spacing -= fade;
                scale -= fade;
                if (spacing <= 0)
                    goto endTrail;
                for (;;) {
                    if (spacing <= distance) {
                        VU0_KE_SCALE_XYZW(work.current, work.difference, remaining / length);
                        VU0_KE_ADD_XYZW(work.current, work.previous, work.current);
                        remaining += spacing;
                        distance -= spacing;
                        break;
                    }
                    if (index++ == 15)
                        index = 0;
                    if (index == stop)
                        goto endTrail;
                    VU0_KE_COPY_XYZW(work.previous, work.next);
                    VU0_KE_COPY_XYZW(work.next, history[index]);
                    VU0_KE_SUB_XYZW(work.difference, work.next, work.previous);
                    remaining -= length;
                    length = VU0_KE_LENGTH_XYZ(work.difference);
                    distance += length;
                }
            }
        }
    endTrail:
        trail->ticks += 512;
        break;
    case 0x1000:
        work.release[0] = trail->first;
        func_01B0B8F8(&work.release[0]);
        work.release[1] = trail->first;
        func_01B0B800(&work.release[1]);
        work.release[2] = trail->second;
        func_01B0B8F8(&work.release[2]);
        work.release[3] = trail->second;
        func_01B0B800(&work.release[3]);
        work.release[4] = trail->rotation;
        func_01B0BD78(&work.release[4]);
        work.release[5] = trail->rotation;
        func_01B0BCD0(&work.release[5]);
        work.release[6] = trail->emitter;
        func_01B0CA30(&work.release[6]);
        work.release[7] = trail->emitter;
        func_01B0C988(&work.release[7]);
        work.release[8] = task->handle;
        func_01B10968(&work.release[8]);
        work.release[9] = task->handle;
        func_01B10940(&work.release[9]);
        trail->state = 0x2000;
        break;
    }
    trail->timer--;
}
