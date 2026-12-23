#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x260];
    int w260;           /* 0x260 */
    float f264;         /* 0x264 */
    int w268;           /* 0x268 */
    int w26C;           /* 0x26C */
    u8 sub270[0x340];   /* 0x270 */
    int w5B0;           /* 0x5B0 */
    u8 pad5B4[0x1C];
    int w5D0;           /* 0x5D0 */
} Obj9716;

extern int D_01B07E4C;
extern EffectScript D_01B07E50;
extern P8Motion D_01B07EB0;
extern int D_01B07EC4;
extern Obj9716 *D_01B07ED0;

extern int effect_script_run(EffectScript *);
extern int effect_motion_seq_update(P8Motion *);
extern int particle_mgr_update(void *, int);
extern void boss_hsv_death_cleanup(void);
extern void MsEffectTerminate(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);

void boss_hsv_death_script_task(void *a0)
{
    Obj9716 *s1 = D_01B07ED0;
    int s0 = effect_script_run(&D_01B07E50);
    effect_motion_seq_update(&D_01B07EB0);
    if (s0 == 1) {
        s1->w5D0 = 1;
        effect_task_free(a0);
    }
}

void boss_hsv_death_particles_task(void)
{
    Obj9716 *s0 = D_01B07ED0;
    if (particle_mgr_update(D_01B07E08, D_01B07E4C) == 1 && s0->w5D0 == 1) {
        boss_hsv_death_cleanup();
        MsEffectTerminate(D_01B07E00);
    }
}

void boss_hsv_death_work_init(void)
{
    Obj9716 *s0 = D_01B07ED0;
    s0->w260 = 0;
    s0->f264 = effect_target_get_yaw(-1);
    s0->w268 = 0;
    s0->w26C = 0;
    effect_target_get_pos(-1, s0->sub270, 3);
    s0->w5B0 = 0;
    s0->w5D0 = 0;
    D_01B07EC4 = 1;
}
