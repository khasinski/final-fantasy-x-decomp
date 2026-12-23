#include "common.h"
#include "externs.h"

extern void EgoVec_detach_thunk(void *);
extern void EgoVec_free(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoStdMat_free_thunk(void *);

typedef struct {
    void *unk00;
    u8 *unk04;
} Arg8488;

void ego_death_burst_wait_task(Arg8488 *a0) {
    u8 *s3 = a0->unk04;
    void *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7;

    if (*(s32 *)(s3 + 0x18) == 0 && (*(s32 *)(s3 + 0x2B8) & 4)) {
        u8 *s0 = s3 + 0x170;
        u8 *s1 = s3 + 0x1A0;
        u8 *s2 = s3 + 0x20;

        p0 = s0;
        EgoVec_detach_thunk(&p0);
        p1 = s0;
        EgoVec_free(&p1);
        p2 = s1;
        EgoVec_detach_thunk(&p2);
        p3 = s1;
        EgoVec_free(&p3);
        p4 = s2;
        EgoStdMat_detach_thunk(&p4);
        p5 = s2;
        EgoStdMat_free_thunk(&p5);
        p6 = a0->unk00;
        EgoListItm_unlink(&p6);
        p7 = a0->unk00;
        func_01B11980(&p7);
        *(s32 *)(s3 + 0x18) = 20000;
    }
}
