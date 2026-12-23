#include "p8_motion.h"
#include "effect_script.h"
#include "three_pass_mesh_state.h"

#include "vector_ops.h"
extern u8 *D_01B00F94;
extern EffectScript D_01B0C748;
extern EffectScript D_01B0C7A8;
extern P8Motion D_01B0C808;
extern P8Motion D_01B0C828;
extern P8Motion D_01B0C848;
extern P8Motion D_01B0C868;
extern MeshEffect09206 *D_01B0C888;
extern u8 *D_01B0C88C;

extern int effect_motion_seq_update(P8Motion *);
extern void effect_task_free(P8Task *);
extern void shape_draw_work_reset(void);
extern void effect_camera_update_all(void);
extern s32 effect_script_run(EffectScript *);

void shiva_summon_script_task(P8Task *a0)
{
    MeshEffect09206 *s1 = D_01B0C888;
    s32 s0;

    shape_draw_work_reset();
    D_01B00F94 = D_01B0C88C;
    s0 = effect_script_run(&D_01B0C748);
    effect_script_run(&D_01B0C7A8);
    if (s0 == 0) {
        copy_vec(s1->transforms[0].r[3].f, s1->poses[0].position.f);
        copy_vec(s1->transforms[1].r[3].f, s1->poses[1].position.f);
        copy_vec(s1->transforms[2].r[3].f, s1->poses[2].position.f);
        copy_vec(s1->transforms[3].r[3].f, s1->poses[3].position.f);
        effect_motion_seq_update(&D_01B0C808);
        effect_motion_seq_update(&D_01B0C828);
        effect_motion_seq_update(&D_01B0C848);
        effect_motion_seq_update(&D_01B0C868);
        effect_camera_update_all();
    } else {
        s1->finished = 1;
        effect_task_free(a0);
    }
}
