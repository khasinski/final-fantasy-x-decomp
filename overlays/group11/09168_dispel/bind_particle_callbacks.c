#include "part_bindings.h"

typedef struct {
    unsigned char pad[0xB4];
    PartPointers *bindings;
} BoundParticle;

extern PartCallback g_part_callbacks[10];
extern PartBinding g_part_bindings[];

void opus_ovl_part_bind_callbacks(BoundParticle *obj, struct PppMngFull *owner, int key, int callbackIndex)
{
    int i;
    PartBinding *p;

    for (i = 0; i < 10; i++) {
        g_part_callbacks[i] = 0;
    }

    p = g_part_bindings;
    if (p->key != 0xFFFF) {
        do {
            if (p->callbackIndex == callbackIndex) {
                if (p->key == key) {
                    g_part_callbacks[callbackIndex] = opus_ovl_part_bind_data;
                    break;
                }
            }
            p++;
        } while (p->key != 0xFFFF);
    }

    g_part_pointers.owner = owner;
    obj->bindings = &g_part_pointers;
    pppCallObjectCallbacks(owner, g_part_callbacks, p);
}
