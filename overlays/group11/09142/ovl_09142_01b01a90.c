#include "ovl_resident.h"
extern int D_01B0069C;
extern int D_01B00764;
int effect_apply_stored_damage(void) {
    MsSetDamage(D_01B0069C, D_01B00764, 0);
    return 1;
}
