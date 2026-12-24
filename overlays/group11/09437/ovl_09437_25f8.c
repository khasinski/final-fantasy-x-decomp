#include "common.h"

#include "vector_ops.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x1BA0];
    Vec4 v1BA0;
    u8 pad1BB0[0x60];
    Vec4 v1C10;
    u8 pad1C20[0x2FC];
    int w1F1C;
} Work25F8;

extern Work25F8 *g_scene_work;
extern void op_et_sword_attribute_origin_off(Vec4 *);

void blitz_ace_jump_back_pos(void)
{
    Work25F8 *w = g_scene_work;
    copy_vec(&w->v1BA0, &w->v1C10);
    w->v1BA0.y -= 40.0f;
    op_et_sword_attribute_origin_off(&w->v1BA0);
}

int blitz_ace_has_no_partner(void)
{
    return g_scene_work->w1F1C == -1;
}
