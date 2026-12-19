#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad000[0x20];
    u8 s020[0x20];       /* 0x020 */
    float f040;          /* 0x040 */
    float f044;          /* 0x044 */
    float f048;          /* 0x048 */
    float f04C;          /* 0x04C */
    u8 s050[0x20];       /* 0x050 */
    float f070;          /* 0x070 */
    float f074;          /* 0x074 */
    float f078;          /* 0x078 */
    float f07C;          /* 0x07C */
    u8 s080[0x20];       /* 0x080 */
    float f0A0;          /* 0x0A0 */
    float f0A4;          /* 0x0A4 */
    float f0A8;          /* 0x0A8 */
    float f0AC;          /* 0x0AC */
    u8 s0B0[0x20];       /* 0x0B0 */
    int w0D0;            /* 0x0D0 */
    int w0D4;            /* 0x0D4 */
    int w0D8;            /* 0x0D8 */
    u8 pad0DC[4];
    u8 s0E0[0x150];      /* 0x0E0 */
    u8 s230[0x150];      /* 0x230 */
    u8 s380[0x100];      /* 0x380 */
    int w480;            /* 0x480 */
    float f484;          /* 0x484 */
    float f488;          /* 0x488 */
    u8 pad48C[8];
    float f494;          /* 0x494 */
    u8 pad498[0x10];
    int w4A8;            /* 0x4A8 */
    int w4AC;            /* 0x4AC */
} Obj9247;

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 *f14;
} Param6_09247;

extern u8 D_01B009E0[];
extern u8 D_01B029E8[];

extern void func_01B0A598(void *);

void func_01B02CB8(Obj9247 *obj, void *a1, int a2, int a3, int a4)
{
    register u8 *p050 __asm__("$23") = obj->s050; /* DEBT(REG): pin to match ee-gcc register allocation */
    float f20;
    union {
        Param6_09247 p;
        struct {
            void *a[4];
            Param6_09247 q;
        } s;
    } u;

    u.p.f0 = (u8 *)obj;
    u.p.f4 = D_01B029E8;
    u.p.f8 = (u8 *)obj;
    func_01B0E360(&u.p);

    u.p.f0 = D_01B00C20;
    u.p.f4 = (u8 *)obj;
    func_01B0E768(&u.p);

    obj->w480 = a3;
    obj->w4A8 = a4;

    u.p.f0 = p050;
    u.p.f4 = D_01B00C38;
    func_01B0A0C8(&u.p);

    {
        u8 *p020 = obj->s020;
        u8 *p080;
        func_002DD0B0(&obj->f070, a1);
        f20 = 1.0f;
        p080 = obj->s080;
        obj->f070 += (func_001ACED8() - 1.49f) * 70.0f;
        obj->f074 -= 0.2f;
        obj->f078 += (func_001ACED8() - 1.49f) * 70.0f;
        obj->f07C = f20;

        u.p.f0 = obj->s0B0;
        u.p.f4 = D_01B00C38;
        func_01B0A598(&u.p);

        obj->w0D0 = 0;
        obj->w0D4 = a2 - 16384;
        {
            int r = func_001ACEA0() & 0x400;
            Param6_09247 *q;
            register u8 *pA10 __asm__("$5") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *p9B0 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+r"(pA10) : "r"(r)); /* DEBT(ORDER): keep 0x01B00A10 as lui+addiu */
            u.s.q.fc = p050;
            q = &u.s.q;
            __asm__("" : "+r"(q) : "m"(u.s.q.fc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.s.q.f0 = obj->s230;
            obj->w0D8 = r + 1308;
            q->f8 = pA10 + 0xA10;
            p9B0 = (u8 *)0x01B00000;
            __asm__("" : "+r"(p9B0), "+r"(q) : "m"(q->f8), "m"(obj->w0D8)); /* DEBT(ORDER): keep 0x01B009B0 as lui+addiu */
            u.s.q.f10 = obj->s0B0;
            q->f4 = D_01B00C38;
            q->f14 = p9B0 + 0x9B0;
            func_01B0B250(q);
        }

        u.p.f0 = p020;
        u.p.f4 = D_01B00C38;
        func_01B0A0C8(&u.p);

        obj->f484 = obj->f074;
        obj->f04C = f20;
        obj->f040 = 0.0f;
        obj->f048 = 0.0f;
        obj->f044 = -200.0f;

        obj->f488 = func_001ACED8() - 0.99f;

        u.p.f0 = p080;
        u.p.f4 = D_01B00C38;
        func_01B0A0C8(&u.p);

        obj->f0A0 = f20;
        obj->f0A4 = f20;
        obj->f0A8 = f20;
        obj->f0AC = obj->f488 * 1.5f + 0.5f;
        u.p.f0 = obj->s0E0;
        u.p.f4 = D_01B00C38;
        u.p.f8 = obj->s230;
        u.p.fc = p020;
        u.p.f10 = D_01B009E0;
        u.p.f14 = p080;
        func_01B0B250(&u.p);
    }

    obj->f494 = (f20 - obj->f488) * 3.0f + 3.0f;

    u.p.f0 = obj->s380;
    u.p.f4 = D_01B00C58;
    u.p.f8 = obj->s0E0;
    u.p.fc = D_01B0F77C;
    u.p.f10 = D_01B0F750;
    u.p.f14 = (void *)2;
    func_01B0D3B0(&u.p);

    obj->w4AC = 0;
}
