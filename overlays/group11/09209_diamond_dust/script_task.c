#include "vu0.h"
#include "shared/motion/motion_sequence.h"
#include "shared/script/effect_script.h"
#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"
#include "shared/script/scene_scripts.h"

extern DiamondDustScene *g_scene_work;
extern P8Motion g_caster_motion_seq;

extern void diamond_dust_scene_cleanup(void);

void diamond_dust_script_task(P8Task *a0)
{
    DiamondDustScene *scene = g_scene_work;
    int r;

    r = run_scene_scripts();
    if (r == 0) {
        MMI_COPY_VEC_A3(scene->casterMtx[3], scene->casterPos);
        effect_motion_seq_update(&g_caster_motion_seq);
        effect_camera_update_all();
    } else {
        scene->done = 1;
        diamond_dust_scene_cleanup();
        effect_task_free(a0);
    }
}
