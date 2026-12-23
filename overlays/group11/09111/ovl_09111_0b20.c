#include "p8_motion.h"
#include "task_transition.h"
#include "externs.h"

extern int g_57d8;
extern int g_67c;
extern P8Motion g_55c8;
extern P8Motion g_55e8;
extern const P8MotCmd g_518[];
extern int g_420[];
extern int g_440[];
extern P8PppMgr g_57e8;
extern P8PObj g_5830;
extern u8 g_5730[];
extern u8 g_460[];

extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
extern void bribe_attach_caster_bone_cb(P8PObj *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void ovl_0da0(void);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, void *);
extern void effect_task_terminate_after_delay(P8Task *);

void bribe_main_task(P8Task *task)
{
    int a;
    int b;

    if (g_57d4 > 0) {
        if (--g_57d4 == 0) {
            int idx;
            effect_motion_seq_init(-1, &g_55c8, g_518);
            idx = g_420[effect_get_caster_chr_id()];
            particle_mgr_start(&g_57e8, &g_5830, 0, idx, 0, 0, 0.02f);
            g_5830.rot.v.y = effect_target_get_yaw(-1);
            g_5830.on_tick = bribe_attach_caster_bone_cb;
            effect_sound_seq_init(g_5730, g_res_data, g_460);
            g_5830.attachment = g_5730;
            g_57d8 = g_440[effect_get_caster_chr_id()] + idx;
        }
    } else if (g_57d8 > 0) {
        if (--g_57d8 == 0) {
            if ((g_67c >> 8) & 1) {
                ovl_0da0();
            } else {
                effect_apply_damage(-5, 0);
                g_57e0 = 1;
            }
        }
    }

    a = effect_motion_seq_update(&g_55c8);
    effect_motion_seq_update(&g_55e8);
    b = particle_mgr_update(&g_57e8, g_5bc4);
    if (b == 1 && g_57e0 == 1 && a == 1) {
        SetTaskCountdown(task, 3, effect_task_terminate_after_delay);
    }
}
