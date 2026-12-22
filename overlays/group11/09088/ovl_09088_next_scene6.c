#include "scene.h"

extern u8 D_01B02DC0[], D_01B02DD0[];
void Ch_SetMotionSpeed(struct Chr *, int);
void MsEffectEndMotion(int, int);
void yiGetColorScale(void *);
void yiGetColorOffsetInt(void *);
void yiSetColorScale(void *);
void yiSetColorOffset(void *);

void func_01B01A08(MotionSequence *t, int speed)
{
    Ch_SetMotionSpeed(func_01B01BF0(t->chr), speed);
}

void func_01B01A38(MotionSequence *t, int mode)
{
    MsEffectEndMotion(t->chr, mode);
    t->finished = 1;
}

void func_01B01A68(void)
{
    yiGetColorScale(D_01B02DC0);
    yiGetColorOffsetInt(D_01B02DD0);
}

void func_01B01A90(void)
{
    yiSetColorScale(D_01B02DC0);
    yiSetColorOffset(D_01B02DD0);
}
