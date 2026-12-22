#include "common.h"

typedef struct {
    int w0;
    int count;
} List9435_09435_3970;

extern List9435_09435_3970 D_01B00718;
extern void effect_target_set_visible(int, int);

void func_01B03970(int visible)
{
    int i;

    for (i = 0; i < D_01B00718.count; i++) {
        effect_target_set_visible(i, visible);
    }
}
