#include "common.h"
#include "externs.h"

typedef struct {
    u8 *obj;
} ArgE9A0;


void EgoTgts_detach_children(ArgE9A0 *a)
{
    void *m[2];
    u8 *obj = a->obj;
    u8 *p = obj + 0xB0;
    s32 i;

    for (i = 0; i < *(s32 *)(obj + 0x1710); i++) {
        m[0] = p;
        EgoChr_detach_thunk(&m[0]);
        m[1] = p + 0xA0;
        EgoStdMat_detach_thunk(&m[1]);
        p += 0x290;
    }
}
