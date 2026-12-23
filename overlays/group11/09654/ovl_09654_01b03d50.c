#include "paired_scene.h"
#include "ovl_resident.h"

typedef struct Tbl0AA8_3D50 {
    s32 w00;
    s32 count;
} Tbl0AA8_3D50;

extern u8 g_buf_cc40[];
extern Tbl0AA8_3D50 g_tbl_0aa8;
extern Scene9654 *g_ptr_db20;

extern void effect_chr_load_start(s32 a0);
extern s32 zanmato_target_can_slice(s32 a0);

void zanmato_short_load_props_check_slice(void)
{
    s32 flag = 1;
    s32 arg = 0;
    s32 i;
    u8 *base;
    Scene9654 *m;

    effect_chr_load_start(0x3018);

    base = g_buf_cc40;
    m = (Scene9654 *)(base + 0x22FD00);
    g_ptr_db20 = m;

    for (i = 0; i < g_tbl_0aa8.count; i++) {
        if (zanmato_target_can_slice(i) == 0) {
            flag = 0;
            arg = 1;
            break;
        }
    }
    m->mode = flag;
    MsEffectSetCameraBuf(0, arg);
}
