#include "ovl_resident.h"
#include "externs.h"
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad00[0x18];
    unsigned int state;
    u8 pad1C[0x10];
    int frame;
    u8 s030[0x30];
    u8 s060[0x30];
    u8 s090[0x30];
    u8 s0C0[0x100];
    u8 s1C0[0x150];
    u8 s310[0xC60];
    u8 sF70[0x50];
    u8 sFC0[0x60];
} Ovl1ee8State;

typedef struct {
    int w00;
    void *p04;
} OvlTask_09190_1ee8;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    void *p14;
    void *p18;
} OvlArgs28;

extern u8 D_01B00600[];
extern u8 D_01B00650[];
extern int D_01B006A0;
extern int D_01B006A8[4];
extern u8 D_01B00AB8[];

extern void func_01B090B0(void *);
extern void EgoThTgt_init_with_aux(void *);
extern void EgoThCst_init(void *);
extern void EgoThCst_get_flag_2000(void *);
extern void KeVu0CopyVecXYZ(void *, void *);
extern void MsEffectEndMotion(int, int);

void holy_bolt_task(OvlTask_09190_1ee8 *task)
{
    void *sp00[4];
    OvlArgs28 args;
    int sp30;
    Ovl1ee8State *st = (Ovl1ee8State *)task->p04;
    unsigned int state = st->state;

    switch (state) {
    case 0:
        {
            u8 *s310 = st->s310;
            u8 *p600 = D_01B00600;
            u8 *p1020 = D_01B01020;

            KeThResHd_Init(s310, 1, 64);

            {
                u8 *s030 = st->s030;
                u8 *pa98 = D_01B00A98;
                u8 *sF70 = st->sF70;
                u8 *sFC0 = st->sFC0;
                OvlArgs28 *a;

                sp00[0] = s030;
                sp00[1] = pa98;
                func_01B090B0(sp00);

                *(int *)(s030 + 0x20) = (u16)MsRnd();
                *(int *)(s030 + 0x24) = (u16)MsRnd();
                *(int *)(s030 + 0x28) = (u16)MsRnd();

                sp00[0] = sF70;
                sp00[1] = pa98;
                sp00[2] = D_01B01180;
                sp00[3] = 0;
                EgoThTgt_init_with_aux(sp00);

                *(int *)(sF70 + 0x34) = 0;
                *(int *)(sF70 + 0x38) = 0;
                *(float *)(sF70 + 0x30) = 50.0f;

                a = &args;
                *(volatile void **)&a->p04 = pa98;
                args.p08 = sF70;
                args.p0C = p1020;
                args.p10 = s310;
                args.p14 = p600;
                args.p18 = s030;
                args.p00 = sFC0;
                EgoThCst_init(a);

                sFC0[0x34] |= 0x2C;
                sFC0[0x54] |= 1;
                st->frame = 0;
                st->state++;
            }
        }
        break;
    case 1:
        {
            register u8 *sFC0 __asm__("$18") = st->sFC0; /* DEBT(REG): pin to match ee-gcc register allocation */
            __asm__("" : "+r"(sFC0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            sp00[0] = sFC0;
            EgoThCst_get_flag_2000(sp00);
            if (sp00[1] != 0) {
                u8 *p = *(u8 **)((u8 *)sp00[0] + 0x30);
                u8 *s060 = st->s060;
                u8 *pa98 = D_01B00A98;
                OvlArgs28 *a = &args;

                *(void **)(sFC0 + 0x40) = D_01B00650;

                args.p00 = s060;
                *(volatile void **)&a->p04 = pa98;
                func_01B08510(a);

                {
                    u8 *s090 = st->s090;
                    u8 *s1C0 = st->s1C0;
                    u8 *s0C0 = st->s0C0;

                    KeVu0CopyVecXYZ(&st->s060[0x20], p + (p[0x36] * 0x30 + 0x40));
                    *(float *)(s060 + 0x20) += 25.0f - (frnd() - 0.99f) * 50.0f;
                    {
                        float r = frnd();
                        *(float *)(s060 + 0x2C) = 1.0f;
                        args.p00 = s090;
                        *(volatile void **)&a->p04 = pa98;
                        *(float *)(s060 + 0x28) += 25.0f - (r - 0.99f) * 50.0f;
                        func_01B08510(a);
                    }

                    *(float *)(s090 + 0x20) = 1.0f;
                    *(float *)(s090 + 0x24) = 1.0f;
                    *(float *)(s090 + 0x28) = 1.0f;
                    {
                        float r = frnd();
                        args.p00 = s1C0;
                        a->p04 = pa98;
                        a->p08 = D_01B00870;
                        args.p0C = s060;
                        a->p10 = D_01B00840;
                        args.p14 = s090;
                        *(float *)(s090 + 0x2C) = (r - 0.99f) * 0.2f + 1.0f;
                        func_01B09D68(a);
                    }

                    s1C0[0x14C] = 1;

                    args.p00 = s0C0;
                    *(volatile void **)&a->p04 = D_01B00AB8;
                    args.p08 = s1C0;
                    args.p0C = D_01B0E2AC;
                    *(volatile void **)&a->p10 = D_01B0E280;
                    *(volatile void **)&a->p14 = (void *)2;
                    func_01B0BEC8(a);

                    if (++D_01B006A0 >= 8) {
                        MsEffectEndMotion(D_01B006C8, 0);
                        MsSetDamage(D_01B006B8, D_01B006C8, 0);
                    } else {
                        MsDamageSetMotion(D_01B006C8, D_01B006A8[MsRnd() & 3], 1);
                    }
                    st->state = 10000;
                }
            }
        }
        break;
    case 10000:
        sp30 = task->w00;
        EgoListItm_unlink(&sp30);
        break;
    }

    st->frame++;
}
