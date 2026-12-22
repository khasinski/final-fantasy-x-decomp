#include "p8_motion.h"
#include "scene.h"
#include "externs.h"

extern EffectScriptWord D_01B00B10;
extern EffectScriptWord *D_01B00F58[];
extern s32 D_01B0104C;
extern void *D_01B01254;
extern int D_01B0DEA8;
extern EffectScript D_01B0DEF8;
extern P8Motion D_01B0DF58;

extern void MsEffectTerminate(int);
extern int MsRestartMagicCamera(s32);
extern u8 *MsGetTargetListWakka(int, s32 *, s32, s32 *);
extern void reels_scene_cleanup_unpause(void);
extern int effect_motion_seq_update(P8Motion *);
extern s32 particle_mgr_update(void *, void *);
extern void effect_controller_poll_history(void);
extern void shape_draw_work_reset(void);
extern void effect_script_start(EffectScript *, EffectScriptWord *);
extern s32 effect_script_run(EffectScript *);

void reels_overdrive_build_target_slots(void);

void reels_overdrive_script_task(P8Task *arg0) {
    FlightScene *work = D_01B0DF78;

    shape_draw_work_reset();
    D_01B01254 = D_01B0DF84;

    switch (work->state) {
    case 0:
        effect_script_start(&D_01B0DEF8, &D_01B00B10);
        work->state = 1;
        break;
    case 1:
        effect_controller_poll_history();
        if (effect_script_run(&D_01B0DEF8) == 1) {
            MsRestartMagicCamera(effect_target_get_chr_id(-1));
            reels_overdrive_build_target_slots();
            work->state = 2;
        }
        break;
    case 2: {
        FlightSlot *slot = &work->slots[work->next];
        work->current = slot;
        effect_script_start(&D_01B0DEF8, D_01B00F58[slot->scriptIndex]);
        work->state = 3;
        work->next++;
    }
    case 3:
        if (effect_script_run(&D_01B0DEF8) == 1) {
            if (work->next >= work->count) {
                work->done = 1;
                reels_scene_cleanup_unpause();
                effect_task_free(arg0);
            } else {
                work->state = 2;
            }
        }
        break;
    }

    effect_motion_seq_update(&D_01B0DF58);
}

void reels_overdrive_particles_task(void) {
    FlightScene *work = D_01B0DF78;

    if (particle_mgr_update(&D_01B0DEB0, D_01B0DEF4) == 1) {
        if (work->done == 1) {
            effect_caster_weapon_show();
            MsEffectTerminate(D_01B0DEA8);
        }
    }
}

void reels_overdrive_build_target_slots(void) {
    s32 cnt;
    s32 id;
    FlightScene *work = D_01B0DF78;
    FlightSlot *slot = work->slots;
    s32 n = D_01B0104C;
    s32 total = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *arr = MsGetTargetListWakka(D_01B0DEA8, &cnt, i, &id);
        if (id != 0) {
            s32 j;
            slot->scriptIndex = id;
            slot->count = cnt;
            for (j = 0; j < cnt; j++) {
                s32 k;
                for (k = 0; k < n; k++) {
                    if (arr[j] == effect_target_get_chr_id(k)) {
                        slot->targets[j] = k;
                        break;
                    }
                }
            }
            total++;
            slot++;
        }
    }
    work->count = total;
}
