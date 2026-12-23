#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
extern void EgoMovMat_set_target_scale(void *);
extern void EgoMovMat_visit(void *);
extern void func_01B05CD8(void *);

extern u8 D_01B00B14;

typedef struct {
    void *p00;
    u8 *p04;
} Ctx3310;

typedef struct {
    void *a;
    void *b;
    float c;
} Args3F;

#include "../../types/Args2B.h"
#include "externs.h"

void triumphant_grasp_grab_task(Ctx3310 *a0) {
    float vec[4];
    union {
        Args6 p;
        Args3F pf;
        Args2B pb;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp0;
    void *tmp1;
    u8 *s = a0->p04;
    register void *r2 __asm__("$2");

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0:
            *(s32 *)(s + 0x20) = 0x1B;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x20) <= 0) {
                *(u32 *)(s + 0x18) = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10: {
            void *b = *(void **)(s + 0x38);
            void *a = s + 0x120;
            Args3F *pf = &arg.pf;
            r2 = s + 0x120;
            arg.pf.a = r2;
            arg.pf.b = b;
            pf->c = 0.25f;
            EgoMovMat_set_target_scale(pf);

            *(s32 *)(s + 0x110) -= 0x1800;
            *(s32 *)(s + 0x20) = 0x11A;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        }
        case 11:
            if (*(s32 *)(s + 0x20) <= 0) {
                *(u32 *)(s + 0x18) = 20;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 20: {
            Args3F *pf = &arg.pf;
            u8 *s1;
            pf->b = D_01B008F0;
            s1 = s + 0x120;
            pf->c = 1.0f;
            arg.pf.a = s1;
            EgoMovMat_set_target_scale(pf);

            arg.pb.a = s1;
            arg.pb.b = D_01B00B14;
            EgoMovMat_visit(&arg.pb);

            sceVu0CopyVector(s + 0x40, s + 0x2C0);

            arg.p.a = *(void **)(s + 0x30);
            arg.p.b = vec;
            func_01B05CD8(&arg.p);

            sceVu0SubVector(s + 0x50, vec, s + 0x40);
            *(s32 *)(s + 0x20) = 4;
            *(float *)(s + 0x2C) = 0.0f;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        }
        case 21:
            *(float *)(s + 0x2C) += 0.2f;
            sceVu0ScaleVector(vec, s + 0x50, *(float *)(s + 0x2C));
            sceVu0AddVector(s + 0x2C0, s + 0x40, vec);
            *(float *)(s + 0x2CC) = 1.0f;
            if (*(s32 *)(s + 0x20) == 0) {
                MsEffectSetMotion(*(int *)(*(u8 **)(s + 0x30) + 0x54), 0x49);
            }
            if (*(float *)(s + 0x2C) >= 1.0f) {
                sceVu0AddVector(s + 0x2C0, s + 0x40, s + 0x50);
                *(float *)(s + 0x2CC) = 1.0f;
                *(u32 *)(s + 0x18) = 30;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 30: {
            Args6 *p;
            u8 *s3 = s + 0x90;
            u8 *s4 = s + 0xC0;
            u8 *s5 = s + 0x2E0;
            u8 *s6 = s + 0x530;
            tmp0 = *(void **)(s + 0x30);
            func_01B05A70(&tmp0);

            p = &arg.p;
            arg.p.a = s3;
            p->b = D_01B00B18;
            func_01B08CA8(p);

            sceVu0CopyVector(s + 0xB0, s + 0x2C0);

            {
                float y = *(float *)(s + 0xB4);
                arg.p.a = s4;
                y -= 0.2f;
                p->b = D_01B00B18;
                *(float *)(s + 0xB4) = y;
                func_01B08CA8(p);
            }

            {
                void *c8f0;
                {
                    float f0 = 1.0f;
                    {
                        register void *e __asm__("$2") = D_01B008C0; /* DEBT(REG): pin to match ee-gcc register allocation */
                        float f1 = 0.8f;
                        {
                            register Args6 *q __asm__("$3") = &arg.u.q; /* DEBT(REG): pin to match ee-gcc register allocation */
                            __asm__("" : "+r"(q) : "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            arg.u.q.a = s5;
                            *(float *)(s + 0xE8) = f0;
                            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                            c8f0 = D_01B008F0;
                            *(float *)(s + 0xEC) = f1;
                            q->e = r2;
                            {
                                Args6 *a0q = q;
                                __asm__ volatile("" : "+r"(a0q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                arg.u.q.f = s4;
                                *(volatile float *)(s + 0xE0) = f0;
                                *(volatile float *)(s + 0xE4) = f0;
                                *(void * volatile *)&q->b = D_01B00B18;
                                *(void * volatile *)&q->c = c8f0;
                                arg.u.q.d = s3;
                                func_01B0AA58(a0q);
                            }
                        }
                    }
                }

                {
                    void *d = D_01B0FDFC;
                    void *b = D_01B00B38;
                    void *a = s + 0x430;
                    __asm__("" :  : "r"(a)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        void *e = D_01B0FDD0;
                        arg.p.a = a;
                        __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p->b = b;
                        {
                            register void *f __asm__("$6") = (void *)2; /* DEBT(REG): pin to match ee-gcc register allocation */
                            arg.p.c = s5;
                            {
                                Args6 *a0p = p;
                                arg.p.d = d;
                                p->e = e;
                                p->f = f;
                                func_01B0DA30(a0p);
                            }
                        }
                    }
                }

                {
                    void *e = D_01B00708;
                    void *f = (void *)1;
                    {
                        Args6 *a0p = p;
                        __asm__ volatile("" : "+r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        p->b = D_01B00B18;
                        p->c = c8f0;
                        arg.p.d = s3;
                        arg.p.e = e;
                        p->f = f;
                        arg.p.a = s6;
                        func_01B0D1C0(a0p);
                    }
                }
            }

            arg.p.a = s6;
            arg.p.b = 0;
            func_01B0D188(p);

            MsSetDamage(D_01B0073C, D_01B00748, 2);
            {
                u8 *v1 = *(u8 **)(s + 0x30);
                MsEffectEndMotion(*(s32 *)(v1 + 0x54), 5);
            }
            *(u32 *)(s + 0x18) = 10000;
            break;
        }
        case 10000:
            tmp1 = a0->p00;
            EgoListItm_unlink(&tmp1);
            *(u32 *)(s + 0x18) = 20000;
            break;
    }
    (*(s32 *)(s + 0x20))--;
}
