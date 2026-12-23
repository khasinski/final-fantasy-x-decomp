#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int g_state_0044;
extern int g_sym_0048;
extern int g_sym_004c;
extern u8 g_tick_0964;
extern int g_sym_0b80;
extern u8 g_sym_eb50[];
extern int g_sym_fbd0;
extern int g_sym_fbd4;
extern int g_sym_aca0;

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} MsgF678;

int ego_effect_wait_motion_and_step(void)
{
    MsgF678 m0;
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
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_state_0044++;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_sym_0b80, 1);
            g_state_0044++;
            continue;
        case 3:
            if (MsEffectMotionLevel(g_sym_0b80) <= 0) {
                return 0;
            }
            g_state_0044++;
            break;
        }
        break;
    }

    func_002B37A0();
    {
        int v4c = g_sym_004c;
        int vfbd0 = g_sym_fbd0;
        u32 t = g_tick_0964;
        g_PppCurrentHeapMgr = g_sym_eb50;
        g_sym_0048 = v4c;
        g_tick_0964 = t + 1;
        g_sym_aca0 = 0;
        g_sym_fbd4 = vfbd0;
    }
    m1[0] = g_sym_0f40;
    EgoTaskTag_run_tasks(m1);
    m0.node = g_sym_0f90;
    m0.tag = g_tick_0964;
    EgoCtrl_visit(&m0);
    m0.node = g_sym_0fd0;
    m0.tag = g_tick_0964;
    EgoCtrl_visit(&m0);
    return 0;
}
