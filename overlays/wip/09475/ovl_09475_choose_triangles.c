#include "vu0.h"

#include "triangle_selection.h"

typedef struct {
    u8 pad000[0x760];
    Matrix matrices[3];
    u8 pad820[0x10];
    Vec a[3], b[3], c[3];
    u8 pad8C0[0x410];
    Selected selected[3];
} Work;

extern Work *D_01B0A068;
extern void *func_001038F8(void);
extern float func_002B3DB0(float);
extern int func_002EFD78(void);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_01B03EF8(int, void *);
extern void func_01B039A8(int, void *, int);
extern void func_01B06FF8(void *, void *, void *);
extern void func_01B07100(void *, void *, void *);
extern int func_01B02138(Hit *, void *, void *);
extern void func_01B01938(void *, void *, void *, void *);
extern void func_01B046E0(int, int);

/* Tier 1.5: dst = a - b over xyzw. */
#define VEC_SUB(dst, a, b)                                                                         \
    __asm__ volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.xyzw $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)" \
                     :                                                                             \
                     : "r"(dst), "r"(a), "r"(b)                                                    \
                     : "memory")

/* Tier 1.5: dst = src * s over xyzw, s passed as its IEEE bits in a GPR. */
#define VEC_SCALE(dst, src, bits)                                                                  \
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tqmtc2 %2,$vf2\n\tvmulx.xyzw $vf1,$vf1,$vf2x\n\tsqc2 $vf1,0(%1)" \
                     :                                                                             \
                     : "r"(src), "r"(dst), "r"(bits)                                               \
                     : "memory")

static inline void copy_vec(void *dst, void *src)
{
    /* DEBT(FAKE): Handwritten template uses lq to control the emitted instructions. */
    __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)"
                     : : "r"(dst), "r"(src) : "$7", "memory");
}

/* Scale the computed direction before converting it to angles. */
static inline void scale_direction(float *p)
{
    /* DEBT(REG): Keep point in $4 for the subtract_origin operands. */
    register float *point __asm__("$4") = p;
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tqmtc2 %1, $vf2\n\t"
                     "vmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(point), "r"(0x447A0000) : "memory");
}

/* Subtract the origin from all four components in place. */
static inline void subtract_origin(float *point, float *source)
{
    /* DEBT(REG): Keep origin in $4 for the func_01B039A8 operands. */
    register float *origin __asm__("$4") = source;
    __asm__ volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\t"
                     "vsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(point), "r"(origin) : "memory");
}

void ovl_09475_choose_triangles(void)
{
    Matrix world, matrix;
    Vec origin, position, angles, a, b, c;
    Work *work = D_01B0A068;
    Hit *hits = (Hit *)((u8 *)func_001038F8() + 0x80000);
    Selected *item;
    Hit *hit;
    float angle;
    int index, tries;
    int base, part;
    int count, stride, i;
    int scale = 0x447A0000;

    func_01B03EF8(0, world);
    world[3][0] = world[3][1] = world[3][2] = 0.0f;
    func_01B039A8(-1, origin, 1);
    func_01B039A8(0, position, 4);
    func_01B06FF8(angles, origin, position);
    func_002DD128(matrix);
    angle = -angles[1] + 3.1415927f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    func_002DD318(matrix, matrix, angle);
    func_002DCE38(world, matrix, world);
    func_01B039A8(0, origin, 0);
    VEC_SUB(position, position, origin);
    func_002DCE08(position, matrix, position);
    count = func_01B02138(hits, world, position);
    if (count < 3) {
        func_01B039A8(0, position, 5);
        item = work->selected;
        origin[0] = 5000.0f;
        origin[3] = 1.0f;
        for (part = 2, i = 0; i < 3; item++, part++, i++) {
            func_002DD128(work->matrices[i]);
            copy_vec(work->a[i], position);
            origin[1] = func_002B3DB0(4000.0f);
            origin[2] = func_002B3DB0(4000.0f);
            func_01B07100(angles, work->a[i], origin);
            copy_vec(work->b[i], work->a[i]);
            copy_vec(work->c[i], work->a[i]);
            copy_vec(item->rotation, angles);
            item->rotation[0] += func_002B3DB0(0.09424778f);
            item->rotation[1] += func_002B3DB0(0.09424778f);
            item->rotation[2] = func_002B3DB0(3.1415927f);
            item->direction[0] = 0.0f;
            item->direction[1] = -1.5707964f;
            item->direction[2] = 0.0f;
            item->direction[3] = 0.0f;
            item->matrix = &work->matrices[i];
            item->points[0] = &work->a[i];
            item->points[1] = &work->b[i];
            item->points[2] = &work->c[i];
            func_01B046E0(part, 1);
        }
        return;
    }

    func_01B03EF8(0, world);
    origin[0] = 0.0f;
    origin[1] = 0.0f;
    origin[2] = 0.0f;
    origin[3] = 1.0f;
    item = work->selected;
    stride = count / 3;
    index = 0;
    hit = hits;
    base = 0;
    for (part = 2, i = 0; i < 3; part++, i++, base += stride, item++) {
        for (tries = 0; tries < 10; tries++) {
            int choice = func_002EFD78() % stride;
            index = choice + base;
            hit = &hits[index];
            if (hit->vertices)
                break;
        }
        while (!hit->vertices) {
            if (++index > count - 1)
                index = 0;
            hit = &hits[index];
        }
        copy_vec(item->rotation, angles);
        item->rotation[0] += func_002B3DB0(0.09424778f);
        item->rotation[1] += func_002B3DB0(0.09424778f);
        item->rotation[2] = func_002B3DB0(3.1415927f);
        item->points[0] = &hit->vertices[hit->triangle->vertices[0]];
        item->points[1] = &hit->vertices[hit->triangle->vertices[1]];
        item->points[2] = &hit->vertices[hit->triangle->vertices[2]];
        item->matrix = hit->matrix;
        func_002DCE38(matrix, world, item->matrix);
        func_002DCE08(a, matrix, item->points[0]);
        func_002DCE08(b, matrix, item->points[1]);
        func_002DCE08(c, matrix, item->points[2]);
        func_01B01938(position, a, b, c);
        VEC_SCALE(position, position, scale);
        func_01B06FF8(item->direction, origin, position);
        func_01B046E0(part, 1);
        hit->vertices = 0;
    }
}
