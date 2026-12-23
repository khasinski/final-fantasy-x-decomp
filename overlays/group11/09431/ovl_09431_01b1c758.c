#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x58];
    void *p58;              /* 0x58 */
} SubC758_S6;

typedef struct {
    u8 pad00[0x74];
    s32 w74;                /* 0x74 */
    u8 pad78[0x28];
} ElemC758_S5;

typedef struct {
    ElemC758_S5 elems[8];   /* 0x000..0x4FF */
    u8 pad500[0x20];
    s32 count;              /* 0x520 */
} SubC758_S5;

typedef struct {
    u8 pad00[0x78];
    s32 w78;                /* 0x78 */
    u8 pad7C[0x824];
} ElemC758;                 /* size 0x8A0 */


typedef struct {
    u8 pad00[0x18];
    s32 w18;                /* 0x0018 */
    s32 w1C;                /* 0x001C */
    u32 pad20;
    s32 w24;                /* 0x0024 */
    s32 w28;                /* 0x0028 */
    s32 w2C[3];             /* 0x002C */
    float f38[3];           /* 0x0038 */
    void *p44;              /* 0x0044 */
    void *p48;              /* 0x0048 */
    void *p4C;              /* 0x004C */
    float v50[4];           /* 0x0050 */
    u8 pad60[0x8A00];
    u8 sub8A60[0x20];       /* 0x8A60 */
    u8 sub8A80[0x10];       /* 0x8A80 */
    u8 sub8A90[0x50];       /* 0x8A90 */
    u8 sub8AE0[0x10];       /* 0x8AE0 */
} ObjC758;

extern u8 total_annihilation_barrage_task[];
extern u8 g_sym_0af0[];
extern u8 g_sym_0b08[];

extern void EgoTask_init(void *m);
extern void EgoTaskTag_push_back(void *m);
extern void EgoBonePos_init(void *m);
extern void func_01B27870(void *m);
extern int func_01B22728(void *m);
extern void func_01B28CC0(void *m);

void total_annihilation_barrage_start(ObjC758 *s3, SubC758_S6 *s6, SubC758_S5 *s5, void *s7)
{
    void *m[10];            /* sp+0x00, sp+0x10 */
    void **p1;
    s32 dummy;              /* sp+0x30 */
    s32 i;

    m[0] = s3;
    m[1] = total_annihilation_barrage_task;
    m[2] = s3;
    EgoTask_init(m);

    m[0] = g_sym_0af0;
    m[1] = s3;
    EgoTaskTag_push_back(m);

    {
        u8 *sub8a90 = s3->sub8A90;
        u8 *sub8a60;
        u8 *s0b08 = g_sym_0b08;

        m[0] = sub8a90;
        m[1] = s0b08;
        m[2] = s6->p58;
        m[3] = (void *)0x70;
        EgoBonePos_init(m);

        sub8a60 = s3->sub8A60;
        m[0] = sub8a60;
        m[1] = s0b08;
        func_01B27870(m);

        m[0] = s6;
        m[1] = s3->sub8A80;
        func_01B22728(m);

        {
            void **p1r = m + 4;
            u8 *sub8ae0 = s3->sub8AE0;
            register u8 *s8e0 __asm__("$5") = g_sym_08e0; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *s880 __asm__("$6") = g_sym_0880; /* DEBT(REG): pin to match ee-gcc register allocation */
            *(void * volatile *)&m[4] = sub8ae0;
            *(void * volatile *)&m[7] = sub8a90;
            p1r[1] = s0b08;
            p1r[2] = s8e0;
            m[8] = sub8a60;
            p1r[5] = s880;
            func_01B28CC0(p1r);
        }
    }

    s3->v50[1] = 20.0f;
    s3->v50[2] = 30.0f;
    s3->v50[3] = 1.0f;
    s3->v50[0] = 0.0f;

    for (i = 15; i >= 0; i--) {
        ((ElemC758 *)s3)[i].w78 = 0x2000;
    }

    s3->w28 = 0;
    for (i = 0; i < s5->count; i++) {
        s3->w2C[i] = MsGetDamageInfo(g_ptr_0730, *(s32 *)((u8 *)s5 + i * 0xA0 + 0x74), &dummy, &dummy, &dummy) - 2;
        s3->w28 += s3->w2C[i];
    }

    {
        float total = (float)s3->w28;
        for (i = 0; i < s5->count; i++) {
            s3->f38[i] = (float)s3->w2C[i] / total;
        }
    }

    s3->p4C = s7;
    s3->p48 = s5;
    s3->p44 = s6;
    s3->w1C = 20;
    s3->w24 = 0;
    s3->w18 = 0;
}
