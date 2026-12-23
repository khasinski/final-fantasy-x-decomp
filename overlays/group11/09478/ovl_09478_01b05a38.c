#include "paired_scene.h"
#include "ovl_resident.h"

typedef struct Tbl0EE8_5A38 {
    s32 w00;
    s32 count;
} Tbl0EE8_5A38;

extern u8 g_buf_06c0[];
extern Tbl0EE8_5A38 g_tbl_0ee8;
extern Scene9478 *g_ptr_102f0;

extern s32 effect_target_get_model_id(s32 a0);
extern void effect_chr_load_start(s32 a0);
extern s32 zanmato_target_can_slice(s32 a0);

void zanmato_load_props_check_slice(void)
{
    s32 id = 0x110D;
    s32 flag = 1;
    s32 arg = 0;
    s32 i;
    u8 *base;
    Scene9478 *m;

    if (effect_target_get_model_id(-1) == 0x3008) {
        id = 0x3018;
    }
    effect_chr_load_start(id);

    base = g_buf_06c0;
    m = (Scene9478 *)(base + 0x22FD00);
    g_ptr_102f0 = m;

    for (i = 0; i < g_tbl_0ee8.count; i++) {
        if (zanmato_target_can_slice(i) == 0) {
            flag = 0;
            arg = 1;
            break;
        }
    }
    m->mode = flag;
    MsEffectSetCameraBuf(0, arg);
    m->resourceId = id;
}
