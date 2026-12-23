#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 *obj;
    void *dst;
} ArgE040;


void EgoTgts_get_center(ArgE040 *a)
{
    u8 pad[0x30];
    (void)pad;
    sceVu0CopyVector(a->dst, a->obj + 0x16A0);
}
