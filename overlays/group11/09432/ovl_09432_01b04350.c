#include "common.h"
#include "externs.h"

extern void EgoVec_detach_thunk(void *);
extern void EgoVec_free(void *);
extern void EgoStdMat_detach_thunk(void *);
extern void EgoStdMat_free_thunk(void *);

void ego_spark_cleanup_task(void **s4)
{
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
    void *a6;
    void *a7;
    u8 *s3 = (u8 *)s4[1];

    if (*(int *)(s3 + 0x18) != 0) {
        return;
    }
    if ((*(u32 *)(s3 + 0x2B8) & 4) != 0) {
        u8 *s0 = s3 + 0x170;
        u8 *s1 = s3 + 0x1A0;
        u8 *s2 = s3 + 0x20;
        a0 = s0;
        EgoVec_detach_thunk(&a0);
        a1 = s0;
        EgoVec_free(&a1);
        a2 = s1;
        EgoVec_detach_thunk(&a2);
        a3 = s1;
        EgoVec_free(&a3);
        a4 = s2;
        EgoStdMat_detach_thunk(&a4);
        a5 = s2;
        EgoStdMat_free_thunk(&a5);
        a6 = s4[0];
        EgoListItm_unlink(&a6);
        a7 = s4[0];
        EgoTask_free(&a7);
        *(int *)(s3 + 0x18) = 0x4E20;
    }
}
