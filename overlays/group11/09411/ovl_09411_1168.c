/* 09411 bone/emitter dispatch (188 B, 09411 @ 0x01B01168). */

#include "common.h"

struct Chr;
extern struct Chr *effect_target_get_handle(int);
extern int Ch_MotionGetFrame(struct Chr *chr);
extern void effect_target_get_opt_pos(int, int, float *);
extern void func_01B00F10(float *);

void ovl_09411_1168(void)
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
        func_01B00F10(pos);
        effect_target_get_opt_pos(-1, 7, pos);
        func_01B00F10(pos);
        break;
    case 6:
        effect_target_get_opt_pos(-1, 4, pos);
        func_01B00F10(pos);
        effect_target_get_opt_pos(-1, 8, pos);
        func_01B00F10(pos);
        break;
    }
}
