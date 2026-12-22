#include "triangle_scene.h"
#include "vu0.h"

#include "ovl_resident.h"
extern void effect_target_get_root_mtx(int, void *);
extern void effect_target_get_pos(int, void *, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void func_01B01938(void *, void *, void *, void *);
extern void effect_target_set_hide_effect(int, int);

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
    MMI_COPY_VEC_A3(dst, src);
}

void ovl_09475_choose_triangles(void)
{
    Matrix world, matrix;
    Vec origin, position, angles, a, b, c;
    TriangleScene *work = D_01B0A068;
    Hit *hits = (Hit *)((u8 *)Sg_PacketGetPtr() + 0x80000);
    Selected *item;
    Hit *hit;
    float angle;
    int index, tries;
    int base, part;
    int count, stride, i;
    int scale = 0x447A0000; /* 1000.0f as IEEE bits for VEC_SCALE */

    effect_target_get_root_mtx(0, world);
    world[3][0] = world[3][1] = world[3][2] = 0.0f;
    effect_target_get_pos(-1, origin, 1);
    effect_target_get_pos(0, position, 4);
    vec3_dir_to_pitch_yaw(angles, origin, position);
    sceVu0UnitMatrix(matrix);
    angle = -angles[1] + 3.1415927f;
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    sceVu0RotMatrixY(matrix, matrix, angle);
    sceVu0MulMatrix(world, matrix, world);
    effect_target_get_pos(0, origin, 0);
    VEC_SUB(position, position, origin);
    sceVu0ApplyMatrix(position, matrix, position);
    count = func_01B02138(hits, world, position);
    if (count < 3) {
        effect_target_get_pos(0, position, 5);
        item = work->selected;
        origin[0] = 5000.0f;
        origin[3] = 1.0f;
        for (part = 2, i = 0; i < 3; part++, i++, item++) {
            sceVu0UnitMatrix(work->matrices[i]);
            copy_vec(work->a[i], position);
            origin[1] = op_random(4000.0f);
            origin[2] = op_random(4000.0f);
            vec3_add_rotated_offset(angles, work->a[i], origin);
            copy_vec(work->b[i], work->a[i]);
            copy_vec(work->c[i], work->a[i]);
            copy_vec(item->rotation, angles);
            item->rotation[0] += op_random(0.09424778f);
            item->rotation[1] += op_random(0.09424778f);
            item->rotation[2] = op_random(3.1415927f);
            item->direction[0] = 0.0f;
            item->direction[1] = -1.5707964f;
            item->direction[2] = 0.0f;
            item->direction[3] = 0.0f;
            item->matrix = &work->matrices[i];
            item->points[0] = &work->a[i];
            item->points[1] = &work->b[i];
            item->points[2] = &work->c[i];
            effect_target_set_hide_effect(part, 1);
        }
        return;
    }

    effect_target_get_root_mtx(0, world);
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
        item->rotation[0] += op_random(0.09424778f);
        item->rotation[1] += op_random(0.09424778f);
        item->rotation[2] = op_random(3.1415927f);
        item->points[0] = &hit->vertices[hit->triangle->vertex[0]];
        item->points[1] = &hit->vertices[hit->triangle->vertex[1]];
        item->points[2] = &hit->vertices[hit->triangle->vertex[2]];
        item->matrix = hit->matrix;
        sceVu0MulMatrix(matrix, world, item->matrix);
        sceVu0ApplyMatrix(a, matrix, item->points[0]);
        sceVu0ApplyMatrix(b, matrix, item->points[1]);
        sceVu0ApplyMatrix(c, matrix, item->points[2]);
        func_01B01938(position, a, b, c);
        VEC_SCALE(position, position, scale);
        vec3_dir_to_pitch_yaw(item->direction, origin, position);
        effect_target_set_hide_effect(part, 1);
        hit->vertices = 0;
    }
}
