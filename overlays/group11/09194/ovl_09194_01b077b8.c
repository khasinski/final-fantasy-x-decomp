#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int g_state_0044;
extern int g_sym_0048;
extern int g_sym_004c;
extern u8 g_tick_0a74;
extern int g_sym_067c;
extern u8 g_sym_0a98[];
extern u8 g_sym_0ad8[];

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} Msg77B8;

int ego_effect_wait_ready_and_step(void)
{
    Msg77B8 m0;
    void *m1[4];

    for (;;) {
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
            MsEffectReady(g_sym_067c, 0);
            g_state_0044 = 4;
            break;
        }
        break;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = g_sym_7b58;
    g_sym_0048 = g_sym_004c;
    g_tick_0a74++;
    m1[0] = g_sym_0a48;
    EgoTaskTag_run_tasks(m1);
    m0.node = g_sym_0a98;
    m0.tag = g_tick_0a74;
    EgoCtrl_visit(&m0);
    m0.node = g_sym_0ad8;
    m0.tag = g_tick_0a74;
    EgoCtrl_visit(&m0);
    return 0;
}
