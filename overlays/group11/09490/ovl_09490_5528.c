#include "common.h"

extern s32 func_01B048D0(s32);
extern void Ch_ClothReset(s32);

void func_01B05528(s32 arg0) {
    Ch_ClothReset(func_01B048D0(arg0));
}
