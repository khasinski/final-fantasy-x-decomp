#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/Sub260.h"

#include "../../types/Ovl09494Work_09437.h"

extern Ovl09494Work_09437 *g_scene_work;

extern void *effect_target_get_handle(int);

void blitz_ace_afterimage_start(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    w->w1F14 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void blitz_ace_afterimage_fade(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    op_et_weapon_afterimage_fade(w->w1F14);
    w->w1F14 = -1;
}
