/* Draw a trail along four recorded positions, interpolating sprites at decreasing intervals. */
#include "vu0.h"

typedef float Vector[4];
typedef struct TrailSource TrailSource;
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
    int pad1c, frame;
    u8 *animation;
    TrailSource *source;
    u8 pad2c[4];
    Vector history[4];
    u8 first[0x30], second[0x30], rotation[0x30], emitter[0x238];
    int flags;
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

extern u8 D_01B00B04;
extern Vector D_01B00980[4], D_01B00A30[4], D_01B00A70[4];
extern void *D_01B00048;
extern void func_002DD0B0(void *, void *), func_002DD0C0(void *, void *);
extern void func_002DD038(void *, void *, void *), func_002DCFB8(void *, void *, float);
extern void func_002DD128(void *);
extern float KeVu0VecLen(void *);
extern void *func_002CD590(void *, void *);
extern void func_01B26338(void *), func_01B26240(void *), func_01B27968(void *),
    func_01B278C0(void *), func_01B28DB8(void *), func_01B28D10(void *),
    func_01B2CCF0(void *), func_01B2CCC8(void *);

void func_01B1B290(Task *task)
{
    struct {
        u8 pad00[0x80];
        Vector basis[4], matrix[4], current, previous, difference, next, color, colorStep;
        Draw draw;
        Visit visit;
        u8 pad198[8];
        void *release[10];
    } work;
    Trail *trail = task->trail;
    Vector *history;
    u8 *shape;
    int index, stop, copies;
    int first;
    float scale, spacing, remaining, distance, length;

    work.visit.source = trail->source;
    work.visit.mark = D_01B00B04;
    work.visit.source->methods->visit(&work.visit);
    switch (trail->state) {
    case 0:
        trail->state++;
        trail->frame = 0;
    case 1:
        index = trail->frame % 4;
        index = 3 - index;
        first = index;
        func_002DD0B0(trail->history[index], trail->source->position);
        if (++trail->frame < 2)
            return;
        {
            float *color = work.color;
            float fade = 0.046666667f;
            work.color[0] = 128;
            work.color[1] = 110;
            work.color[2] = 60;
            work.color[3] = 64;
            work.current[0] = 128;
            work.current[1] = 0;
            work.current[2] = 0;
            work.current[3] = 0;

            copies = 16;
            /* DEBT(ORDER): Keep copies live across this point. */
            __asm__("" : "+r"(copies));
            func_002DD038(work.previous, color, work.current);
            history = trail->history;
            /* DEBT(ORDER): Require history at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(history));
            func_002DCFB8(work.colorStep, work.previous, 15);
            spacing = scale = 1;
            work.draw.field18 = 0;
            work.draw.intensity = 128;
            work.draw.matrix = work.matrix;
            work.draw.field08 = 0;
            work.draw.field0c = work.draw.field0e = 0;
            work.draw.field1c = 0;
            shape = trail->animation + *(s16 *)(trail->animation + 0x10);
            func_002DD0C0(work.basis, D_01B00980);
            work.basis[0][0] *= 0.2f;
            work.basis[1][1] *= 0.2f;
            work.basis[2][2] *= 0.2f;
            func_002DD128(work.matrix);
            stop = trail->frame < 5 ? 0 : first;
            /* DEBT(ORDER): Require copies at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(copies));
            func_002DD0B0(work.current, history[index]);
            index++;
            func_002DD0B0(work.previous, work.current);
            if (first == 3)
                index = 0;
            func_002DD0B0(work.next, history[index]);
            func_002DD038(work.difference, work.next, work.previous);
            distance = KeVu0VecLen(work.difference);
            length = distance;
            remaining = spacing;
            for (;;) {
                /* DEBT(ORDER): Require work.color, work.draw.color at this point to constrain instruction scheduling. */
                __asm__("" : : "r"(work.color), "r"(work.draw.color));
                VU0_KE_FTOI0_SB4(work.draw.color, work.color);
                VU0_KE_SCALE_XYZ(work.matrix[0], work.basis[0], scale);
                VU0_KE_SCALE_XYZ(work.matrix[1], work.basis[1], scale);
                VU0_KE_APPLY_MATRIX(work.matrix[3], D_01B00A30, work.current);
                VU0_MUL_MATRIX(work.matrix, D_01B00A70, work.matrix);
                work.draw.packet = D_01B00048;
                D_01B00048 = func_002CD590(shape, &work.draw);
                if (--copies == 0)
                    return;
                VU0_KE_SUB_XYZW(color, color, work.colorStep);
                spacing -= fade;
                scale -= fade;
                if (spacing <= 0)
                    return;
                for (;;) {
                    if (spacing <= distance) {
                        VU0_KE_SCALE_XYZW(work.current, work.difference, remaining / length);
                        VU0_KE_ADD_XYZW(work.current, work.previous, work.current);
                        remaining += spacing;
                        distance -= spacing;
                        break;
                    }
                    if (index++ == 3)
                        index = 0;
                    if (index == stop)
                        return;
                    VU0_KE_COPY_XYZW(work.previous, work.next);
                    VU0_KE_COPY_XYZW(work.next, history[index]);
                    VU0_KE_SUB_XYZW(work.difference, work.next, work.previous);
                    remaining -= length;
                    length = VU0_KE_LENGTH_XYZ(work.difference);
                    distance += length;
                }
            }
        }
    case 0x1000:
        if (trail->flags & 4) {
            work.release[0] = trail->first;
            func_01B26338(&work.release[0]);
            work.release[1] = trail->first;
            func_01B26240(&work.release[1]);
            work.release[2] = trail->second;
            func_01B26338(&work.release[2]);
            work.release[3] = trail->second;
            func_01B26240(&work.release[3]);
            work.release[4] = trail->rotation;
            func_01B27968(&work.release[4]);
            work.release[5] = trail->rotation;
            func_01B278C0(&work.release[5]);
            work.release[6] = trail->emitter;
            func_01B28DB8(&work.release[6]);
            work.release[7] = trail->emitter;
            func_01B28D10(&work.release[7]);
            work.release[8] = task->handle;
            func_01B2CCF0(&work.release[8]);
            work.release[9] = task->handle;
            func_01B2CCC8(&work.release[9]);
            trail->state = 0x2000;
        }
        break;
    }
}
