#include "ovl_resident.h"
extern void *D_01B0069C;
extern void *D_01B00764;
int ovl_09473_0888(void) {
    /* DEBT(ORDER): load a1 before a0 to match v1/v0 register order */
    void *a1 = D_01B00764;
    void *a0 = D_01B0069C;
    MsSetDamage((int)a0, (int)a1, 0);
    return 1;
}
