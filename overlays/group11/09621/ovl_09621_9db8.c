#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B00044;
extern int D_01B007B8;

extern int op_oef2_tex_clut_cue_check(int);
typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} Msg9DB8;

int jecht_shot_pre_update(void)
{
    Msg9DB8 m0;
    void *m1[4];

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
            MsEffectReady(D_01B007B8, 0);
            D_01B00044 = 4;
            break;
        }

        if (D_01B00044 < 4) {
            return 0;
        }

        func_002B37A0();
        D_01B00CE0++;
        m1[0] = D_01B00B98;
        EgoTaskTag_run_tasks(m1);

        m0.node = D_01B00BD0;
        m0.tag = D_01B00CE0;
        EgoCtrl_visit(&m0);

        return 0;
    }
}
