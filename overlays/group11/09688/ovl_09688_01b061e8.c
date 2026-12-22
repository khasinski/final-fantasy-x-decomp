#include "p8_motion.h"
#include "scene.h"

extern EffectScriptWord D_01B00AE8;
extern EffectScriptWord *D_01B00F18[];
extern void *D_01B01214;
extern EffectScript D_01B0DC28;
extern P8Motion D_01B0DC88;
extern void *D_01B0DCB4;

extern int MsRestartMagicCamera(s32);
extern void reels_overdrive_build_target_slots(void);
extern void reels_scene_cleanup_unpause(void);
extern s32 effect_target_get_chr_id(s32);
extern int effect_motion_seq_update(P8Motion *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

void reels_overdrive_script_task(P8Task *arg0) {
    Scene9688 *work = D_01B0DCA8;

    shape_draw_work_reset();
    D_01B01214 = D_01B0DCB4;

    switch (work->state) {
    case 0:
        effect_script_start(&D_01B0DC28, &D_01B00AE8);
        work->state = 1;
        break;
    case 1:
        effect_controller_poll_history();
        if (effect_script_run(&D_01B0DC28) == 1) {
            MsRestartMagicCamera(effect_target_get_chr_id(-1));
            reels_overdrive_build_target_slots();
            work->state = 2;
        }
        break;
    case 2: {
        SceneSlot *slot = &work->slots[work->slot_idx];
        work->cur_slot = slot;
        effect_script_start(&D_01B0DC28, D_01B00F18[slot->scriptIndex]);
        work->state = 3;
        work->slot_idx++;
    }
    case 3:
        if (effect_script_run(&D_01B0DC28) == 1) {
            if (work->slot_idx >= work->num_slots) {
                work->done = 1;
                reels_scene_cleanup_unpause();
                effect_task_free(arg0);
            } else {
                work->state = 2;
            }
        }
        break;
    }

    effect_motion_seq_update(&D_01B0DC88);
}
