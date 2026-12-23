#include "p8_motion.h"
#include "p8_effects.h"
#include "externs.h"

extern int D_01B001E8;
extern int D_01B00040[];
extern int D_01B00060[];
extern const P8MotCmd D_01B00088[];
extern P8Motion D_01B054A8;
extern P8SoundFollower D_01B054E0;
extern u8 D_01B0B5D0[];
extern u8 D_01B0B780[];

extern int effect_get_caster_chr_id(void);
extern void threaten_target_apply_tex_and_mdc(void);
extern void effect_sound_follower_start(P8SoundFollower *, void *, int *, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void voice_start_task(P8Task *);
extern void threaten_main_task(P8Task *);

int threaten_scene_init(void)
{
    int flag;
    int idx;
    int val;
    P8Task *t;

    D_01B05540 = D_01B0B780;
    flag = (D_01B001E8 >> 11) & 1;
    D_01B05550 = flag;
    idx = effect_get_caster_chr_id();
    D_01B05544 = 0;
    val = D_01B00040[idx];
    D_01B05548 = val;
    if (flag == 1) {
        effect_target_get_pos(0, D_01B054D0, 0);
        threaten_target_apply_tex_and_mdc();
        effect_target_set_draw_en_effect(0, 1);
        D_01B00060[1] = D_01B05548;
        effect_sound_follower_start(&D_01B054E0, D_01B0B5D0, D_01B00060, 1);
        D_01B054E0.target = 0;
    } else {
        D_01B05548 = val + 0xF;
    }
    D_01B0554C = 0;
    effect_motion_seq_init(-1, &D_01B054A8, D_01B00088);
    t = effect_task_alloc(voice_start_task);
    t->group = 1;
    effect_task_enqueue(t);
    effect_task_enqueue(effect_task_alloc(threaten_main_task));
    return 0;
}
