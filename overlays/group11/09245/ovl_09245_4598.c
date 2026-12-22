#include "common.h"

extern void MsScreenOffset(float, float);

void func_01B04598(void) {
    MsScreenOffset(0.0f, 0.0f);
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
}
