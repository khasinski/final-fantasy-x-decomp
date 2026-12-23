#include "p8_motion.h"
#include "common.h"
#include "externs.h"

typedef struct {
    int w00;
    int count;
} Info510_09310_1740;

extern Info510_09310_1740 D_01B00510;
extern int D_01B06C40;
extern P8Motion D_01B06C48;
extern u8 D_01B07170[];
extern void *D_01B072E4;

extern void MsEffectTerminate(int);
extern int blender_spin_targets_step(void);
extern void blender_draw_uv_overlay(void);
extern void effect_target_set_org_mtx(int, int);
extern int effect_motion_seq_update(P8Motion *);
extern int effect_sound_seq_update(void *);
extern void effect_vec_copy(void *, float *);
extern int particle_mgr_update(void *, void *);

void blender_main_task(void)
{
    float pos[4];
    int r0, r1, r2, r3;

    blender_draw_uv_overlay();
    effect_target_get_pos(-1, pos, 0);
    effect_vec_copy(D_01B07110, pos);
    r0 = effect_sound_seq_update(D_01B07110);
    r1 = blender_spin_targets_step();
    r2 = effect_motion_seq_update(&D_01B06C48);
    r3 = particle_mgr_update(D_01B07170, D_01B072E4);

    if (r3 == 1 && r1 == 1 && r2 == 1 && r0 == 1) {
        int i;
        effect_target_set_calc_norm(-1, 0);
        for (i = 0; i < D_01B00510.count; i++) {
            effect_target_set_org_mtx(i, 0);
        }
        MsEffectTerminate(D_01B06C40);
    }
}
