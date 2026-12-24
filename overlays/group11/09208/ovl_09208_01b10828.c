#include "common.h"
#include "externs.h"

typedef struct {
    u8 *obj;
} Arg0828;

extern void EgoChr_restore_thunk(void *);
extern void EgoStdMat_free_thunk(void *);

void EgoTgts_cleanup(Arg0828 *a)
{
    void *m[4];
    u8 *obj = a->obj;
    u8 *p = obj + 0xC0;
    s32 i;

    for (i = 0; i < *(s32 *)(obj + 0x1720); i++) {
        u8 *sub;
        m[0] = p;
        EgoChr_detach_thunk(&m[0]);
        sub = p + 0xA0;
        m[1] = p;
        EgoChr_restore_thunk(&m[1]);
        m[2] = sub;
        EgoStdMat_detach_thunk(&m[2]);
        p += 0x290;
        m[3] = sub;
        EgoStdMat_free_thunk(&m[3]);
    }
}
