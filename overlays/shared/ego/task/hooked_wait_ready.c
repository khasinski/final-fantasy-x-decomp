#include "common.h"
#include "shared/battle/resident_api.h"

extern int g_start_state;
extern int g_effect_id;

extern int op_oef2_tex_clut_cue_check(int);

int ego_effect_wait_ready_hooked(void)
{
    for (;;) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) != 0) {
                return 0;
            case 1:
                if (op_oef2_tex_clut_cue_check(2) != 0) {
                    return 0;
                }
            }
            g_start_state++;
            continue;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_effect_id, 0);
            g_start_state = 4;
            break;
        }
        break;
    }
    func_002B37A0();
    return 0;
}
