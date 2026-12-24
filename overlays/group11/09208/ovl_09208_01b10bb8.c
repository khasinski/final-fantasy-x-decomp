#include "common.h"
#include "externs.h"

typedef struct {
    u8 *obj;
} Arg0BB8;


void EgoTgts_detach_children(Arg0BB8 *a)
{
    void *m[2];
    u8 *obj = a->obj;
    u8 *p = obj + 0xC0;
    s32 i;

    for (i = 0; i < *(s32 *)(obj + 0x1720); i++) {
        m[0] = p;
        EgoChr_detach_thunk(&m[0]);
        m[1] = p + 0xA0;
        EgoStdMat_detach_thunk(&m[1]);
        p += 0x290;
    }
}
