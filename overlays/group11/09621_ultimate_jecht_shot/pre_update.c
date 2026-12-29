#include "shot_work.h"
#include "shared/battle/resident_api.h"

extern int g_start_state;                  /* state of the loading, 4: ready */
extern int g_effect_id;                  /* the command */
extern EgoTaskTag g_precam_task_tag;

extern int op_oef2_tex_clut_cue_check(int);

int jecht_shot_pre_update(void)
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
            if (op_oef2_tex_clut_cue_check(2) != 0) {
                return 0;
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

        if (g_start_state < 4) {
            return 0;
        }

        func_002B37A0();
        g_ego_visit_mark++;
        ego_task_tag_run_tasks(&g_precam_task_tag);
        ego_ctrl_visit(&g_precam_scene_root, g_ego_visit_mark);
        return 0;
    }
}
