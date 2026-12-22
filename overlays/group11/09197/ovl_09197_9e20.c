#include "common.h"
#include "ovl_resident.h"

extern int D_01B00044;
extern int D_01B006E4;

extern void func_001CDC58(int, int);
extern int op_oef2_tex_clut_cue_check(int);

int func_01B09E20(void)
{
    for (;;) {
        switch (D_01B00044) {
        case 0:
            if (op_et_cue_busy_check(2) != 0) {
                return 0;
            case 1:
                if (op_oef2_tex_clut_cue_check(2) != 0) {
                    return 0;
                }
            }
            D_01B00044++;
            continue;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            func_001CDC58(D_01B006E4, 0);
            D_01B00044 = 4;
            break;
        }
        break;
    }
    func_002B37A0();
    return 0;
}
