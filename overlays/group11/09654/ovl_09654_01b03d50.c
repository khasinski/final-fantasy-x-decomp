#include "paired_scene.h"
#include "ovl_resident.h"

typedef struct Tbl0AA8_3D50 {
    s32 w00;
    s32 count;
} Tbl0AA8_3D50;

extern u8 g_work_mem[];
extern Tbl0AA8_3D50 g_targets;
extern Scene9654 *g_scene;

extern void effect_chr_load_start(s32 a0);
extern s32 zanmato_target_can_slice(s32 a0);

void zanmato_short_load_props_check_slice(void)
{
    s32 flag = 1;
    s32 cannot_slice = 0;
    s32 i;
    u8 *base;
    Scene9654 *m;

    effect_chr_load_start(0x3018);

    base = g_work_mem;
    m = (Scene9654 *)(base + 0x22FD00);
    g_scene = m;

    for (i = 0; i < g_targets.count; i++) {
        if (zanmato_target_can_slice(i) == 0) {
            flag = 0;
            cannot_slice = 1;
            break;
        }
    }
    m->mode = flag;
    MsEffectSetCameraBuf(0, cannot_slice);
}
