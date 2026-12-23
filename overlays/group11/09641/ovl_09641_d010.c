#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B00044;
extern int D_01B00048;
extern int D_01B0004C;
extern int D_01B00B80;
extern u8 D_01B1A040[];
extern int D_01B1B0C0;
extern int D_01B1B0C4;
extern int D_01B0ACA0;

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} MsgD010;

int aerospark_uw_pre_update(void)
{
    MsgD010 m0;
    void *m1[4];

    /* Loading steps: go on to the next step in the same frame as soon as the present one is done. */
    for (;;) {
        switch (D_01B00044) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                D_01B00044++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                D_01B00044++;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) == 0) {
                MsEffectReady(D_01B00B80, 1);
                D_01B00044++;
                continue;
            }
            return 0;
        case 3:
            if (MsEffectMotionLevel(D_01B00B80) <= 0) {
                return 0;
            }
            D_01B00044++;
            break;
        }
        break;
    }

    if (D_01B00044 < 4) {
        return 0;
    }

    func_002B37A0();
    {
        int v4c = D_01B0004C;
        int vfbd0 = D_01B1B0C0;
        u32 t = D_01B00F6C;
        g_PppCurrentHeapMgr = D_01B1A040;
        D_01B00048 = v4c;
        D_01B00F6C = t + 1;
        D_01B0ACA0 = 0;
        D_01B1B0C4 = vfbd0;
    }
    m1[0] = D_01B00F40;
    EgoTaskTag_run_tasks(m1);
    m0.node = D_01B00F90;
    m0.tag = D_01B00F6C;
    EgoCtrl_visit(&m0);
    m0.node = D_01B00FD0;
    m0.tag = D_01B00F6C;
    EgoCtrl_visit(&m0);
    return 0;
}
