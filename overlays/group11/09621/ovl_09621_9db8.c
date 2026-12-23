#include "jecht_shot.h"
#include "ovl_resident.h"

extern int D_01B00044;                  /* state of the loading, 4: ready */
extern int D_01B007B8;                  /* the command */
extern EgoTaskTag D_01B00B98;

extern int op_oef2_tex_clut_cue_check(int);

int jecht_shot_pre_update(void)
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
        ego_task_tag_run_tasks(&D_01B00B98);
        ego_ctrl_visit(&D_01B00BD0, D_01B00CE0);
        return 0;
    }
}
