#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B00048;
extern u8 D_01B00A98[];

extern int op_oef2_tex_clut_cue_check(int);
int energy_ray_short_pre_update(void)
{
    CtxTick ctx;
    void *m[4];

    for (;;) {
        switch (D_01B00044) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                D_01B00044++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) != 0) {
                return 0;
            }
            D_01B00044++;
            continue;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(D_01B00678, 0);
            D_01B00044 = 4;
            break;
        }
        break;
    }

    g_PppCurrentHeapMgr = D_01B17448;
    D_01B00048 = D_01B0004C;
    D_01B00A74++;

    m[0] = D_01B00A48;
    EgoTaskTag_run_tasks(m);

    ctx.node = D_01B00A98;
    ctx.tick = D_01B00A74;
    EgoCtrl_visit(&ctx);

    ctx.node = D_01B00AD8;
    ctx.tick = D_01B00A74;
    EgoCtrl_visit(&ctx);

    return 0;
}
