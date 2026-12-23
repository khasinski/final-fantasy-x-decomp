#include "p8_motion.h"
#include "p8_effects.h"
#include "externs.h"

extern int D_01B00060[];
extern const P8MotCmd D_01B00088[];
extern P8Motion D_01B053E8;
extern u8 D_01B05410[];
extern P8SoundFollower D_01B05420;
extern void *D_01B05480;
extern u8 D_01B0B510[];
extern u8 D_01B0B6C0[];

extern void effect_target_get_pos(int, void *, int);
extern void threaten_target_apply_tex_and_mdc(void);
extern void effect_sound_follower_start(P8SoundFollower *, void *, int *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void threaten_uw_main_task(P8Task *);

int threaten_uw_scene_init(void)
{
    int flag;
    int idx;
    int val;

    D_01B05480 = D_01B0B6C0;
    flag = (D_01B001E8 >> 11) & 1;
    D_01B0548C = flag;
    idx = effect_get_caster_chr_id();
    D_01B05484 = 0;
    val = D_01B00040[idx];
    D_01B05488 = val;
    if (flag == 1) {
        effect_target_get_pos(0, D_01B05410, 0);
        threaten_target_apply_tex_and_mdc();
        effect_target_set_draw_en_effect(0, 1);
        D_01B00060[1] = D_01B05488;
        effect_sound_follower_start(&D_01B05420, D_01B0B510, D_01B00060, 1);
        D_01B05420.target = 0;
    } else {
        D_01B05488 = val + 0xF;
    }
    effect_motion_seq_init(-1, &D_01B053E8, D_01B00088);
    effect_task_enqueue(effect_task_alloc(threaten_uw_main_task));
    return 0;
}
