#include "part_bindings.h"

typedef struct {
    unsigned char pad[0xB4];
    PartPointers *bindings;
} Obj09168;

extern PartCallback D_01B003F8[10];
extern PartBinding D_01B00420[];

void opus_ovl_part_bind_callbacks(Obj09168 *obj, struct PppMngFull *owner, int key, int callbackIndex)
{
    int i;
    PartBinding *p;

    for (i = 0; i < 10; i++) {
        D_01B003F8[i] = 0;
    }

    p = D_01B00420;
    if (p->key != 0xFFFF) {
        do {
            if (p->callbackIndex == callbackIndex) {
                if (p->key == key) {
                    D_01B003F8[callbackIndex] = opus_ovl_part_bind_data;
                    break;
                }
            }
            p++;
        } while (p->key != 0xFFFF);
    }

    D_01B00520.owner = owner;
    obj->bindings = &D_01B00520;
    pppCallObjectCallbacks(owner, D_01B003F8, p);
}
