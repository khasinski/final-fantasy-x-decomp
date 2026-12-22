/* EE Battle-Effect Overlay: group 0x11, file 09539 (shared by 41 P6 overlays)
 * .text: 0x01B031B8..0x01B03274 (1 function, 188B).
 */
#include "p6_overlay.h"
#include "ovl_resident.h"

extern int D_01B00044;
extern int D_01B00568;

extern int op_oef2_tex_clut_cue_check(int);
int ego_effect_wait_ready_immediate(void)
{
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
                MsEffectReady(D_01B00568, 0);
                D_01B00044 = 4;
            }
            return 0;
        default:
            return 0;
        }
    }
}
