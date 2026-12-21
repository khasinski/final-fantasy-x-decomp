#include "scene.h"

#include "ovl_resident.h"
#include "externs.h"
extern int func_001B5D38(int, float, int);
/* DEBT(TYPE): This overlay tail call supplies five arguments. The
 * resident MsSetChrDirTarget also reads t1, left untouched here. */
extern int func_001B7178(int, int, int, int, int);


void func_01B012C8(int a0, int a1, float f)
{
    func_001B5D38(func_01B00BE0(a0), f, a1);
}

void func_01B01308(int a0, void *a1)
{
    float buf[4];
    struct Chr *s2 = func_01B00C08(a0);

    if (a1 != 0) {
        func_00107378(s2, a1);
    } else if (D_01B0062C == 0) {
        int s0 = func_01B00BE0(a0);
        func_001B6790(s0, buf);
        func_001B6BB0(s0, buf);
    }
    Ch_SetOrgMatrix(s2, a1);
}

void func_01B013A0(int a0, int a1, int a2)
{
    int p = func_01B00BE0(a0);
    func_001B7178(D_01B00620.caster, 2, p, a1, a2);
}
