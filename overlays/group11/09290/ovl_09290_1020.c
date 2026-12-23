#include "common.h"

typedef struct {
    u8 pad00[0x130];
} Ovl09290Ctx_1020;

extern Ovl09290Ctx_1020 D_01B05150[];
extern s8 D_01B05F90[12];

Ovl09290Ctx_1020 *toxic_spray_puddle_alloc(void)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (D_01B05F90[i] == 0) {
            D_01B05F90[i] = 1;
            return &D_01B05150[i];
        }
    }
    return 0;
}
