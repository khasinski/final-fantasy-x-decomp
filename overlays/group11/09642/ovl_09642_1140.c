#include "scene.h"

extern int D_01B08FD8;
extern P8PppMgr D_01B08FE0;
extern void *D_01B09024;
extern Scene9642 *D_01B09148;

extern void MsEffectTerminate(int);
extern int func_01B04AD8(void *, void *);

void func_01B01140(P8Task *task)
{
    Scene9642 *w = D_01B09148;

    if (func_01B04AD8(&D_01B08FE0, D_01B09024) == 1 && w->finished == 1) {
        MsEffectTerminate(D_01B08FD8);
    }
}
