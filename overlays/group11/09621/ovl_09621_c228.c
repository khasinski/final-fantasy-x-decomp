#include "common.h"
#include "../../types/Arg1120.h"
void EgoCam_set_flag(Arg1120 *a) {
    u8 *obj = a->obj;
    if (a->set != 0) {
        *(u32 *)(obj + 0x130) |= (1 << a->shift);
    } else {
        *(u32 *)(obj + 0x130) &= ~(1 << a->shift);
    }
}
