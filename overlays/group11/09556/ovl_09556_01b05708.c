#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;              /* 0x018 */
    s32 w1C;                /* 0x01C */
    u8 pad20[0x10];
    u8 sub30[0x150];        /* 0x030 */
    u8 sub180[0x150];       /* 0x180 */
    u8 sub2D0[0x20];        /* 0x2D0 */
    float v2F0[4];          /* 0x2F0 */
    u8 sub300[0x20];        /* 0x300 */
    float v320[4];          /* 0x320 */
    u8 sub330[0x20];        /* 0x330 */
    float v350[4];          /* 0x350 */
    u8 sub360[0x20];        /* 0x360 */
    float v380[4];          /* 0x380 */
    u8 sub390[0x20];        /* 0x390 */
    u8 sub3B0[0x10];        /* 0x3B0 */
} Obj5708;

extern u8 razzia_target_hit_task[];

extern void EgoTask_init(void *m);
extern void EgoTaskTag_push_back(void *m);
extern void func_01B0B7B0(void *m);
extern void func_01B0BC80(void *m);
extern void func_01B07498(void *m);
extern void func_01B0C938(void *m);

void razzia_target_hit_start(Obj5708 *s0, void *s3, void *s2, u32 a3)
{
    u8 *s6c0;
    u8 *sub2d0 = s0->sub2D0;
    union {
        void *m[10];
        u32 u[10];
        float f[10];
    } u;                    /* sp+0x00, sp+0x10 */

    u.m[0] = s0;
    u.m[1] = razzia_target_hit_task;
    u.m[2] = s0;
    EgoTask_init(u.m);

    u.m[0] = g_sym_08d0;
    u.m[1] = s0;
    EgoTaskTag_push_back(u.m);

    u.m[0] = sub2d0;
    u.m[1] = g_sym_08e8;
    func_01B0B7B0(u.m);

    {
        u32 ta3 = a3;
        u32 cmp = (ta3 < 1);
        u.m[0] = s3;
        u.m[1] = s0->v2F0;
        u.u[2] = cmp;
        func_01B07AB8(u.m);
    }

    s0->v2F0[3] = 1.0f;
    s0->v2F0[1] -= 0.2f;

    u.m[0] = s0->sub390;
    u.m[1] = g_sym_08e8;
    func_01B0BC80(u.m);

    u.m[0] = s2;
    u.m[1] = s0->sub3B0;
    func_01B07CE8(u.m);

    u.m[0] = s0->sub300;
    u.m[1] = g_sym_08e8;
    func_01B0B7B0(u.m);

    u.m[0] = s3;
    u.m[1] = s0->v320;
    u.f[2] = 10.0f;
    u.f[3] = 18.0f;
    func_01B07498(u.m);

    {
        float f = s0->v320[3];
        void **p1r;
        *(void **)&u.m[4] = s0->sub30;

        s6c0 = g_sym_06c0;
        f *= 0.08400001f;
        *(void **)&u.m[7] = sub2d0;
        u.m[9] = s0->sub300;

        p1r = u.m + 4;
        *(volatile float *)&s0->v320[3] = f;
        {
            void **a0r = p1r;
            p1r[1] = g_sym_08e8;
            *(void * volatile *)&p1r[2] = s6c0;
            u.m[8] = s0->sub390;
            func_01B0C938(a0r);
        }
    }

    u.m[0] = s0->sub330;
    u.m[1] = g_sym_08e8;
    func_01B0B7B0(u.m);

    u.m[0] = s3;
    u.m[1] = s0->v350;
    u.m[2] = (void *)1;
    func_01B07AB8(u.m);

    s0->v350[3] = 1.0f;
    s0->v350[1] -= 0.2f;

    u.m[0] = s0->sub360;
    u.m[1] = g_sym_08e8;
    func_01B0B7B0(u.m);

    u.m[0] = s3;
    u.m[1] = s0->v380;
    u.f[2] = 10.0f;
    u.f[3] = 18.0f;
    func_01B07498(u.m);

    s0->v380[3] *= 0.08400001f;

    u.m[0] = s0->sub180;
    u.m[1] = g_sym_08e8;
    u.m[2] = s6c0;
    u.m[3] = s0->sub330;
    u.m[4] = s0->sub390;
    u.m[5] = s0->sub360;
    func_01B0C938(u.m);

    s0->state = 0;
    s0->w1C = a3;
}
