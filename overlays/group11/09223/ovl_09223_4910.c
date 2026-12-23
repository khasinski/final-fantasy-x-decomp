#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void seed_burst_volley_task(void *);
extern void func_01B0A5A0(void *);
extern void func_01B0A568(void *);

extern u8 D_01B00E18[];
extern u8 D_01B00610[];
extern u8 D_01B00B50[];
extern void *D_01B004D8;
extern float D_01B00BD4;

typedef struct {
    u8 pad00[0x18];
    float unk18;
    float unk1C;
    s16 unk20;
    u8 pad22[0x80E];
    u8 unk830[0x20];
    u8 unk850[0x10];
    u8 unk860[0x20];
    float unk880;
    float unk884;
    float unk888;
    float unk88C;
    u8 unk890[0x150];
    float unk9E0;
    float unk9E4;
} Sub4910;

void seed_burst_volley_start(Sub4910 *a0) {
    float vec[4];
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    Args6 *p = &arg.p;
    register u8 *s1 __asm__("$17") = a0->unk830; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *s4 = a0->unk860;

    p->b = (void *)seed_burst_volley_task;
    arg.p.a = a0;
    arg.p.c = a0;
    EgoTask_init(p);

    {
        float f20 = 1.0f;

        arg.p.a = D_01B008B0;
        arg.p.b = a0;
        EgoTaskTag_push_back(p);

        *(volatile s16 *)&a0->unk20 = 0;
        {
            u8 *s3 = D_01B008C8;
            *(volatile float *)&a0->unk18 = 0.0f;
            *(volatile float *)&a0->unk1C = 0.0f;

            *(void * volatile *)&arg.p.a = s1;
            p->b = s3;
            func_01B05C60(p);

        {
            float f0 = -7.5f;
            u8 *a1 = (u8 *)0x01B00000;
            float f1 = -10.0f;
            void *a0_;
            void *a2_;
            __asm__ volatile("" : "+r"(a1), "+f"(f0) : "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0_ = a0->unk850;
            vec[3] = f20;
            a2_ = vec;
            __asm__ volatile("" : "+r"(a2_)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            vec[1] = f0;
            a1 += 0xA80;
            vec[2] = f1;
            vec[0] = 0.0f;
            sceVu0ApplyMatrix(a0_, a1, a2_);
        }

        arg.p.a = s4;
        p->b = s3;
        func_01B05C60(p);

        {
            register void *t __asm__("$4") = a0->unk890; /* DEBT(REG): pin to match ee-gcc register allocation */
            float f0 = 0.35999998f;
            {
                u8 *c = (u8 *)0x01B00000;
                register Args6 *q __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__ volatile("" : "+r"(c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                arg.u.q.a = t;
                q = &arg.u.q;
                __asm__ volatile("" : "+r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                c += 0x6A0;
                __asm__ volatile("" : "+r"(c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile float *)&a0->unk888 = f20;
                {
                    void *e = D_01B00950;
                    *(volatile float *)&a0->unk880 = f20;
                    *(volatile float *)&a0->unk884 = f20;
                    {
                        Args6 *a0q = q;
                        *(volatile float *)&a0->unk88C = f0;
                        q->c = c;
                        arg.u.q.d = s1;
                        *(void * volatile *)&q->e = e;
                        *(void * volatile *)&arg.u.q.f = s4;
                        q->b = s3;
                        func_01B08CB0(a0q);
                    }
                }
            }
        }

        {
            void *e = D_01B004D8;
            void *c = D_01B00C00;
            __asm__ volatile("" : "+r"(c)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                void *d = D_01B00610;
                s1 = D_01B00E18;
                p->b = s3;
                p->c = c;
                p->d = d;
                arg.p.a = s1;
                arg.p.e = e;
                arg.p.f = 0;
                func_01B0A5A0(p);
            }
        }

        arg.p.a = s1;
        arg.p.b = 0;
        func_01B0A568(p);
        }
    }

    sceVu0CopyVector(&a0->unk9E0, D_01B00B50);
    a0->unk9E4 -= D_01B00BD4 * 10.0f;
}
