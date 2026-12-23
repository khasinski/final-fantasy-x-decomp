#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *node;
    u8 dirty;
    u8 tick;
    u8 pad[10];
} Ctx9FA8;

extern s32 g_state_0044;
extern void *g_sym_0048;
extern void *g_sym_004c;
extern u8 g_tick_0738;
extern s32 g_sym_073c;
extern u8 g_sym_0b00[];
extern u8 g_sym_0b50[];
extern u8 g_sym_0b90[];
extern u8 g_sym_96f0[];
extern void *g_PppCurrentHeapMgr;

extern s32 op_oef2_tex_clut_cue_check(s32);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(Ctx9FA8 *);

s32 ego_effect_wait_ready_and_step(void) {
    Ctx9FA8 ctx;
    void *m1[1];

    while (1) {
        switch (g_state_0044) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_state_0044++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) != 0) {
                return 0;
            }
            g_state_0044++;
            continue;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_sym_073c, 0);
            g_state_0044 = 4;
            break;
        }
        break;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = g_sym_96f0;
    g_sym_0048 = g_sym_004c;
    g_tick_0738++;

    m1[0] = g_sym_0b00;
    EgoTaskTag_run_tasks(m1);

    ctx.node = g_sym_0b50;
    ctx.tick = g_tick_0738;
    EgoCtrl_visit(&ctx);

    ctx.node = g_sym_0b90;
    ctx.tick = g_tick_0738;
    EgoCtrl_visit(&ctx);

    return 0;
}
