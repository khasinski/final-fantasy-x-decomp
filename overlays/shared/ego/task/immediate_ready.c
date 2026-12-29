/* EE Battle-Effect Overlay: group 0x11, file 09539 (shared by 41 P6 overlays)
 * .text: 0x01B031B8..0x01B03274 (1 function, 188B).
 */
#include "shared/ego/effect_scheduler.h"
#include "shared/battle/resident_api.h"

extern int g_start_state;
extern int g_effect_id;

extern int op_oef2_tex_clut_cue_check(int);
int ego_effect_wait_ready_immediate(void)
{
    for (;;) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) == 0) {
                MsEffectReady(g_effect_id, 0);
                g_start_state = 4;
            }
            return 0;
        default:
            return 0;
        }
    }
}
