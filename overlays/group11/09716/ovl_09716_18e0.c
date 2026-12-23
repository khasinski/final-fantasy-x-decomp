#include "common.h"

struct Chr;
struct T6_PackBuf;
extern struct T6_PackBuf *D_01B07ED8;
extern void *effect_target_get_handle(int);
extern void Ch_ClutCreate(void *);
extern void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);

void boss_hsv_death_init_hsv(void)
{
    void *s0 = effect_target_get_handle(-1);
    Ch_ClutCreate(s0);
    op_chara_hsv_make(s0, D_01B07ED8);
}
