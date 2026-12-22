#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int D_01B00044;
extern int D_01B007B8;

extern int op_oef2_tex_clut_cue_check(int);
extern void func_001CDC58(int, int);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} Msg9DB8;

int func_01B09DB8(void)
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
            func_001CDC58(D_01B007B8, 0);
            D_01B00044 = 4;
            break;
        }

        if (D_01B00044 < 4) {
            return 0;
        }

        func_002B37A0();
        D_01B00CE0++;
        m1[0] = D_01B00B98;
        func_01B16F40(m1);

        m0.node = D_01B00BD0;
        m0.tag = D_01B00CE0;
        func_01B0D000(&m0);

        return 0;
    }
}
