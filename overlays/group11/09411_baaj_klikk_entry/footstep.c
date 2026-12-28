/* 09411 bone/emitter dispatch (188 B, 09411 @ 0x01B01168). */

#include "common.h"

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern int Ch_MotionGetFrame(struct Chr *chr);
extern void effect_target_get_opt_pos(int, int, float *);
extern void klikk_appear_emit_droplets(float *);

void klikk_appear_footstep_check(void)
{
    float pos[4];
    int v = Ch_MotionGetFrame(effect_target_get_handle(-1)) >> 8;

    v -= 2;
    if (v < 0) {
        v = 10;
    }

    switch (v) {
    case 0:
        effect_target_get_opt_pos(-1, 5, pos);
        klikk_appear_emit_droplets(pos);
        effect_target_get_opt_pos(-1, 7, pos);
        klikk_appear_emit_droplets(pos);
        break;
    case 6:
        effect_target_get_opt_pos(-1, 4, pos);
        klikk_appear_emit_droplets(pos);
        effect_target_get_opt_pos(-1, 8, pos);
        klikk_appear_emit_droplets(pos);
        break;
    }
}
