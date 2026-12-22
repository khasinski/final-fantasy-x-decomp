#include "common.h"
#include "externs.h"


extern int func_01B07728(void *, void *);
extern void MsEffectTerminate(int);
void func_01B02140(void)
{
    u8 *st = D_01B0BD58;

    if (func_01B07728(D_01B0BC30, D_01B0BC74) == 1 && *(int *)(st + 0x62B0) == 1) {
        MsEffectTerminate(D_01B0BC28);
    }
}
