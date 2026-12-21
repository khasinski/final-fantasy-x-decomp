#include "common.h"
#include "ffx/chr_shade.h"

extern struct Chr *func_01B06880(void);
extern void func_01B06A18(void);

void func_01B071E0(void) {
    func_01B06A18();
    Ch_SetTransparent(func_01B06880(), 1.0f, 10);
}
