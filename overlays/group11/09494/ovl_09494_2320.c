#include "common.h"

#include "vector_ops.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad00[0x1B50];
    u8 f1B50[0x40];
    Vec4 v1B90;
    Vec4 v1BA0;
    u8 pad1BB0[0x80];
    Vec4 v1C30;
    Vec4 v1C40;
    u8 pad1C50[0x2D0];
    int w1F20;
} Ovl09494Work_09494_2320;

extern Ovl09494Work_09494_2320 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

void blitz_ace_uw_ascend_start(void)
{
    Vec4 off;
    Ovl09494Work_09494_2320 *w = g_scene_work;

    copy_vec(&w->v1C30, &w->v1BA0);
    copy_vec(&w->v1C40, &w->v1BA0);
    w->v1B90.x = -1.4137167f;
    off.x = 0.0f;
    off.y = -50.0f;
    off.z = 0.0f;
    off.w = 1.0f;
    vec3_add_rotated_offset(&w->v1B90, &w->v1C40, &off);
    effect_target_make_scale_rot_mtx(-1, w->f1B50, &w->v1B90);
    w->w1F20 = 30;
}
