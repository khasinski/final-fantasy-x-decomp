#include "common.h"

extern int D_01B07ED8;
extern void *func_01B020D8(int);
extern void Ch_ClutCreate(void *);
struct Chr;
struct T6_PackBuf;
extern void op_chara_hsv_make(struct Chr *chr, struct T6_PackBuf *buf);

void func_01B018E0(void)
{
    void *s0 = func_01B020D8(-1);
    Ch_ClutCreate(s0);
    op_chara_hsv_make(s0, (struct T6_PackBuf *)D_01B07ED8);
}
