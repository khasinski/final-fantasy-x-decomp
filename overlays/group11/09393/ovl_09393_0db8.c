#include "p8_motion.h"
/* EE Battle-Effect Overlay: group 0x11, file 09393 (shared 0x01B00DB8..0x01B00EB4, also in 09635)
 * Load base: 0x01B00000, .text: 0x01B00DB8..0x01B00EB4 (1 function)
 */
#include "effect_script.h"
#include "scene.h"
#include "vu0.h"

extern EffectScript g_scene_script;
extern P8Motion g_caster_motion_seq;
extern P8Motion g_head_motion_seqs[3];
extern HellbiterWork *g_scene_work;

int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
void hellbiter_dispose_head_chrs(void);
void effect_task_free(P8Task *a0);

static __inline__ void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3_SRC_FIRST(dst, src);
}

void hellbiter_script_task(P8Task *a0)
{
    int r1;
    int r2;
    HellbiterWork *w = g_scene_work;
    int i;

    r1 = effect_script_run(&g_scene_script);
    r2 = effect_motion_seq_update(&g_caster_motion_seq);
    for (i = 0; i < 3; i++) {
        effect_motion_seq_update(&g_head_motion_seqs[i]);
    }
    for (i = 0; i < 3; i++) {
        copy_vec(&w->headMtx[i].r[3], &w->headPos[i]);
    }
    if (r1 == 1 && r2 == 1) {
        w->finished = 1;
        hellbiter_dispose_head_chrs();
        effect_task_free(a0);
    }
}
