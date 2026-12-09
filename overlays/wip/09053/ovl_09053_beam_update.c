/* Update four rotating beam segments along the moving centerline. */
#include "vu0.h"

typedef float Matrix[4][4];
typedef struct {
    s16 offset, duration;
    s8 flags;
    u8 pad[3];
} BeamFrame;
typedef struct {
    u8 pad00[6];
    s16 count;
    u8 pad08[8];
    BeamFrame frames[1];
} BeamAnimation;
typedef struct {
    BeamAnimation *animation;
    int playing;
    s16 frame, remaining;
    u8 pad0c[4];
    float position[4];
    u32 color;
    float scale;
    u8 pad28[8];
    u8 trail[0x228];
    int strength;
    u8 pad25c[4];
    float angle;
    u8 pad264[12];
} BeamSegment;
typedef struct {
    Matrix transform;
    float start[4], end[4], origin[4];
    BeamSegment segments[4];
    int padA30[2], timer;
} Beam;
typedef struct {
    u32 pad00, color;
    u8 pad08[8];
    void *matrix, *packet;
    u32 pad18, flags;
} BeamDraw;

extern Beam *D_01B05B58;
extern BeamDraw D_01B007A0;
extern u8 D_01B05B60[];
extern void func_002DD968(void *, void *, void *, float);
extern void func_002DD128(void *);
extern void func_002DD1C8(void *, void *, float), func_002DD998(void *, void *, float);
extern void func_002DCE08(void *, void *, void *), func_002DCE38(void *, void *, void *);
extern void *func_002CD590(void *, void *);
extern float func_01B04BF0(float, float, float, float);
extern float func_01B04C80(float, float, float, float, float, float);
extern void func_01B04E38(void *, void *, void *), func_01B05060(void *, void *);
extern void func_01B02EB8(void *, void *), func_01B05730(void *, void *, void *);
extern void func_01B03A88(void *, void *), func_01B038E8(void *), func_01B03E28(void *);

static __inline__ void addPosition(float *out, float *left, float *right)
{
    __asm__ volatile (
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)"
        : : "r"(left), "r"(right) : "memory");
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, out);
}

void func_01B00F30(void *task)
{
    Matrix object, view, projection, rotation, scale, basis;
    float center[4], position[4], offset[4], direction[4];
    Beam *beam = D_01B05B58;
    BeamSegment *seg;
    float t, next;
    /* DEBT(REG): Keep i in $22 for the assignment from 3. */
    register int i __asm__("$22");

    if (beam->timer > 0)
        beam->timer--;
    t = beam->timer ? (float)beam->timer / 20.0f : 0.0f;
    func_002DD968(center, beam->start, beam->end, t);
    seg = beam->segments;
    center[1] -= func_01B04BF0(0, 30, 0, t);
    next = (float)(beam->timer + 1) / 20.0f;
    func_002DD968(offset, beam->start, beam->end, next);
    offset[1] -= func_01B04BF0(0, 30, 0, next);
    func_01B04E38(direction, offset, center);
    func_002DD128(basis);
    func_01B05060(basis, direction);
    offset[0] = 0;
    offset[1] = func_01B04C80(0, 3, 8, 25, 0, t);
    offset[2] = 0;
    offset[3] = 1;
    func_01B02EB8(view, projection);
    func_002DD128(scale);
    scale[0][0] = scale[1][1] = scale[2][2] = 0.05f;

    if (beam->timer) {
        u32 cursor;
        /* DEBT(REG): Keep step in $f21 for the assignment to float angle. */
        register float step __asm__("$f21") = 0.15707964f;

        float *rotation_base = rotation[0];
        float *z_axis = object[2];

        i = 3;
        /* DEBT(ORDER): Keep step live across this point with position, z_axis available. */
        __asm__("" : "+f"(step) : "r"(position), "r"(z_axis));
        cursor = (u32)seg->position;
        for (; i >= 0; cursor += sizeof(BeamSegment), i--, seg++) {
            BeamSegment *active = (BeamSegment *)(cursor - 0x10);
            BeamFrame *frame;
            /* DEBT(REG): Keep point in $20 for the assignment from active->position. */
            register float *point __asm__("$20");
            float angle = active->angle + step;
            D_01B007A0.matrix = object;
            D_01B007A0.flags = 0;
            if (angle > 3.1415927f)
                angle -= 6.2831855f;
            else if (angle < -3.1415927f)
                angle += 6.2831855f;
            active->angle = angle;
            func_002DD128(rotation_base);
            func_002DD1C8(rotation_base, rotation_base, active->angle);
            func_002DCE38(rotation_base, basis, rotation_base);
            func_002DCE08(position, rotation_base, offset);
            addPosition(position, position, center);
            func_002DCE08(position, beam, position);
            addPosition(position, beam->origin, position);
            point = active->position;
            /* DEBT(ORDER): Keep point live across this point. */
            __asm__("" : "+r"(point));
            MMI_COPY_LQ_A3(active->position, position);
            MMI_COPY_SQ_A3(point);
            D_01B007A0.color = active->color;
            func_002DD128(object);
            func_002DD998(object[0], object[0], active->scale);
            func_002DD998(object[1], object[1], active->scale);
            func_002DD998(z_axis, z_axis, active->scale);
            func_002DCE08(object[3], projection, active->position);
            func_002DCE38(object, view, object);

            frame = &active->animation->frames[active->frame];
            if (active->playing && (active->remaining -= 512) <= 0) {
                if (++active->frame >= active->animation->count) {
                    if (frame->flags & 0x80)
                        active->frame = 0;
                    else {
                        active->frame--;
                        active->playing = 0;
                        goto draw;
                    }
                }
                frame = &active->animation->frames[active->frame];
                active->remaining = frame->duration;
            }
draw:
            D_01B007A0.packet = func_002CD590((u8 *)active->animation + frame->offset, &D_01B007A0);
            func_01B05730(seg->trail, scale, point);
        }
        func_01B03A88(D_01B05B60, position);
        /* DEBT(ORDER): Preserve the packet-state dependency between the two draw calls. */
        /* DEBT(ORDER): Require D_01B05B60[0] at this point to constrain instruction scheduling. */
        __asm__ volatile("" : : "m"(D_01B05B60[0]));
        func_01B038E8(D_01B05B60);
    } else if (seg->strength > 0) {
        for (i = 0; i < 4; i++, seg++) {
            seg->strength /= 2;
            func_01B05730(seg->trail, scale, seg->position);
        }
    } else {
        func_01B03E28(task);
    }
}
