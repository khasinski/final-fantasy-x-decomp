#include "vu0.h"

typedef float Vec[4];
typedef float Matrix[4][4];

typedef struct {
    Matrix *matrix;
    Vec *vertices;
    u16 *indices;
} Hit;

typedef struct {
    Vec rotation, direction;
    Matrix *matrix;
    Vec *a, *b, *c;
} Selected;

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
    int count, tries;
    int i;
    /* DEBT(REG): Keep index in $19 for the assignment from 0. */
    register int index __asm__("$19");
    int stride;
    /* DEBT(REG): Keep base in $20 for the assignment from 0. */
    register int base __asm__("$20");
    int part;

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
    subtract_origin(position, origin);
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
            item->a = &work->a[i];
            item->b = &work->b[i];
            item->c = &work->c[i];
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
    hit = hits;
    index = 0;
    base = 0;
    for (part = 2, i = 0; i < 3; part++, i++, base += stride, item++) {
        /* DEBT(ORDER): Require base at this point to constrain instruction scheduling. */
        __asm__("" : : "r"(base));
        for (tries = 0; tries < 10; tries++) {
            /* DEBT(REG): Keep choice in $3 for the assignment to index. */
            register int choice __asm__("$3") = func_002EFD78() % stride;
            /* DEBT(ORDER): Keep choice live across this point. */
            __asm__("" : "+r"(choice));
            index = choice + base;
            hit = &hits[index];
            if (hit->vertices)
                break;
        }
        while (!hit->vertices) {
            if (++index > count - 1)
                index = 0;
            /* DEBT(ORDER): Require index at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(index));
            hit = &hits[index];
        }
        copy_vec(item->rotation, angles);
        item->rotation[0] += func_002B3DB0(0.09424778f);
        item->rotation[1] += func_002B3DB0(0.09424778f);
        item->rotation[2] = func_002B3DB0(3.1415927f);
        item->a = &hit->vertices[hit->indices[0]];
        item->b = &hit->vertices[hit->indices[1]];
        item->c = &hit->vertices[hit->indices[2]];
        item->matrix = hit->matrix;
        func_002DCE38(matrix, world, item->matrix);
        func_002DCE08(a, matrix, item->a);
        func_002DCE08(b, matrix, item->b);
        func_002DCE08(c, matrix, item->c);
        func_01B01938(position, a, b, c);
        scale_direction(position);
        func_01B06FF8(item->direction, origin, position);
        func_01B046E0(part, 1);
        hit->vertices = 0;
    }
}
