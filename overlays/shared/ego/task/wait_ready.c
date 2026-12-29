#include "shared/battle/resident_api.h"
#include "shared/ego/packet_globals.h"

extern int op_oef2_tex_clut_cue_check(int);

int ego_effect_wait_ready(void) {
    for (;;) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_start_state += 1;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_start_state += 1;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_effect_id, 1);
            g_start_state += 1;
            continue;
        case 3:
            if (MsEffectMotionLevel(g_effect_id) > 0) {
                g_start_state += 1;
            }
            break;
        }
        return 0;
    }
}
