/* Draw_09556 a fading trail of rotating sprites along the sixteen most recent source positions. */
#include "p6_short_visit.h"
#include "vu0.h"
#include "ovl_resident.h"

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
} Animation_09556;
typedef struct {
    TrailSource *source;
    u8 flags, mark;
} Visit_09556;
struct TrailSource {
    EgoClass *klass;
    u8 pad04[0xcc];
    Vector position;
};
typedef struct {
    u8 pad00[0x18];
    u32 state;
    unsigned int ticks;
    int timer, samples;
    float opacity;
    Animation_09556 *animation;
    TrailSource *source;
    u8 pad34[12];
    Vector history[16];
    u8 first[0x30], second[0x30], rotation[0x30], emitter[0x238];
} Trail_09556;
typedef struct {
    void *handle;
    Trail_09556 *trail;
} Task_09556;
typedef struct {
    u16 pad00, intensity;
    u8 color[4];
    u32 field08;
    u16 field0c, field0e;
    void *matrix, *packet;
    u8 field18, pad19[3];
    u32 field1c;
    u8 pad20[16];
} Draw_09556;

extern u8 D_01B008E4;
extern Vector D_01B00760[4], D_01B00810[4], D_01B00850[4];
extern void *D_01B00048;
extern float eff_sin_t[4096];
extern void sceVu0SubVector(void *, void *, void *), sceVu0DivVector(void *, void *, float);
extern float KeVu0VecLen(void *);
extern void *op_shape_draw(void *, void *);
extern void func_01B0B8F8(void *), func_01B0B800(void *), func_01B0BD78(void *),
    func_01B0BCD0(void *), func_01B0CA30(void *), func_01B0C988(void *),
    EgoListItm_unlink(void *), func_01B10940(void *);

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
DEF_CALL1(func_01B0B8F8)
DEF_CALL1(func_01B0B800)
DEF_CALL1(func_01B0BD78)
DEF_CALL1(func_01B0BCD0)
DEF_CALL1(func_01B0CA30)
DEF_CALL1(func_01B0C988)
DEF_CALL1(EgoListItm_unlink)
DEF_CALL1(func_01B10940)

/* Tier 1.5: rotate the first two matrix rows by the sine (x) and cosine (y) in rotation. */
#define ROTATE_TRAIL_BASIS(matrix, rotation) \
    __asm__ volatile( \
        "lqc2 $vf30, 0(%0)\n\tlqc2 $vf29, 16(%0)\n\tlqc2 $vf31, 0(%1)\n\t" \
        "vmove.xyzw $vf28, $vf30\n\tvmulay.xyzw ACC, $vf30, $vf31y\n\tvmaddx.xyzw $vf30, $vf29, $vf31x\n\t" \
        "vmulay.xyzw ACC, $vf29, $vf31y\n\tvmsubx.xyzw $vf29, $vf28, $vf31x\n\t" \
        "sqc2 $vf30, 0(%0)\n\tsqc2 $vf29, 16(%0)" \
        : : "r"(matrix), "r"(rotation) : "memory")

void func_01B04470(Task_09556 *task)
{
    struct {
        u8 pad00[0x80];
        Vector basis[4], matrix[4], current, previous, difference, next, color, colorStep, rotation;
        Draw_09556 draw;
        Visit_09556 visit;
    } work;
    Trail_09556 *trail = task->trail;
    Vector *history;
    Animation_09556 *shape;
    int index;
    int copies;
    int stop;
    unsigned int seed;
    int first;
    float opacity, scale, spacing, remaining, distance, length;

    work.visit.source = trail->source;
    work.visit.mark = D_01B008E4;
    work.visit.source->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)&work.visit);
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
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            opacity = trail->opacity;
        } else {
            opacity = 1.0f;
        }
        index = trail->samples % 16;
        index = 15 - index;
        first = index;
        sceVu0CopyVector(trail->history[index], trail->source->position);
        if (++trail->samples < 2)
            break;
        {
            int duration, frameCount;
            unsigned int clock;
            float fade = 0.003968254f;
            copies = 64;
            work.color[0] = 128;
            seed = 0;
            work.color[1] = 110;
            work.color[2] = 60;
            work.color[3] = opacity * 64.0f;
            work.current[0] = 128;
            work.current[1] = 0;
            work.current[2] = 0;
            work.current[3] = 0;

            sceVu0SubVector(work.previous, work.color, work.current);
            history = trail->history;
            sceVu0DivVector(work.colorStep, work.previous, 63);
            scale = 0.3f;
            work.draw.field18 = 0;
            work.draw.intensity = 128;
            work.draw.matrix = work.matrix;
            work.draw.field08 = 0;
            work.draw.field0e = work.draw.field0c = 0;
            work.draw.field1c = 0;
            shape = trail->animation;
            sceVu0CopyMatrix(work.basis, D_01B00760);
            work.basis[0][0] *= 0.2f;
            work.basis[1][1] *= 0.2f;
            work.basis[2][2] *= 0.2f;
            sceVu0UnitMatrix(work.matrix);
            stop = trail->samples < 17 ? 0 : first;
            sceVu0CopyVector(work.current, history[index]);
            index++;
            sceVu0CopyVector(work.previous, work.current);
            if (first == 15)
                index = 0;
            sceVu0CopyVector(work.next, history[index]);
            sceVu0SubVector(work.difference, work.next, work.previous);
            distance = KeVu0VecLen(work.difference);
            clock = trail->ticks;
            duration = shape->frames[0].duration;
            frameCount = shape->count;
            length = distance;
            remaining = spacing = scale;
            for (;;) {
                unsigned int frame;
                u8 *image;
                seed = (seed * 2061 + 7) & 0xffff;
                frame = (clock + seed) / duration % frameCount;
                image = (u8 *)shape + shape->frames[frame].imageOffset;
                VU0_KE_FTOI0_SB4(work.draw.color, work.color);
                VU0_KE_SCALE_XYZ(work.matrix[0], work.basis[0], scale);
                VU0_KE_SCALE_XYZ(work.matrix[1], work.basis[1], scale);
                VU0_KE_APPLY_MATRIX(work.matrix[3], D_01B00810, work.current);
                work.rotation[0] = eff_sin_t[seed >> 4];
                work.rotation[1] = eff_sin_t[((seed + 0x4000) >> 4) & 0xfff];
                ROTATE_TRAIL_BASIS(work.matrix, work.rotation);
                VU0_MUL_MATRIX(work.matrix, D_01B00850, work.matrix);
                work.draw.packet = D_01B00048;
                D_01B00048 = op_shape_draw(image, &work.draw);
                if (--copies == 0)
                    goto endTrail; /* DEBT(GOTO): preserve ee-gcc CFG */
                VU0_KE_SUB_XYZW(work.color, work.color, work.colorStep);
                spacing -= fade;
                scale -= fade;
                if (spacing <= 0)
                    goto endTrail; /* DEBT(GOTO): preserve ee-gcc CFG */
                for (;;) {
                    if (spacing <= distance) {
                        VU0_KE_SCALE_XYZW(work.current, work.difference, remaining / length);
                        VU0_KE_ADD_XYZW(work.current, work.previous, work.current);
                        remaining += spacing;
                        distance -= spacing;
                        break;
                    }
                    {
                        int previousIndex = index;
                        index = previousIndex + 1;
                        if (previousIndex == 15)
                            index = 0;
                    }
                    if (index == stop)
                        goto endTrail; /* DEBT(GOTO): preserve ee-gcc CFG */
                    VU0_KE_COPY_XYZW(work.previous, work.next);
                    VU0_KE_COPY_XYZW(work.next, (float *)(index * sizeof(Vector) + (uptr)history));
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
        call_func_01B0B8F8(trail->first);
        call_func_01B0B800(trail->first);
        call_func_01B0B8F8(trail->second);
        call_func_01B0B800(trail->second);
        call_func_01B0BD78(trail->rotation);
        call_func_01B0BCD0(trail->rotation);
        call_func_01B0CA30(trail->emitter);
        call_func_01B0C988(trail->emitter);
        call_EgoListItm_unlink(task->handle);
        call_func_01B10940(task->handle);
        trail->state = 0x2000;
        break;
    }
    trail->timer--;
}
