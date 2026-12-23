#include "common.h"

#include "ovl_msg_types.h"
#include "externs.h"
extern void jecht_shot_impact_burst_task(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);


typedef struct {
    void *a;
    s32 b;
    float c;
    float d;
} Args4F;

void jecht_shot_impact_burst_start(u8 *a0, void *a1, void *a2) {
    union {
        Args6 p;
        Args4F pf;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s3 = a0 + 0x20;
    u8 *s2 = a0 + 0x80;
    float f20;

    arg.p.a = a0;
    arg.p.b = (void *)jecht_shot_impact_burst_task;
    arg.p.c = a0;
    EgoTask_init(&arg.p);

    f20 = 1.0f;
    arg.p.a = D_01B00B80;
    arg.p.b = a0;
    EgoTaskTag_push_back(&arg.p);

    {
        u8 *bb0 = D_01B00BB0;
        arg.p.a = s3;
        arg.p.b = bb0;
        func_01B10B58(&arg.p);

        {
            float f0 = 10.5f;
            Args6 *q = &arg.u.q;
            __asm__("" : "+f"(f20) : "f"(f0) : "$3"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)(a0 + 0x40) = f20;
            {
                register u8 *e __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(e), "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile float *)(a0 + 0x44) = f20;
                e += 0x940;
                *(volatile float *)(a0 + 0x48) = f20;
                __asm__("" : "+r"(q) : "m"(*(float *)(a0 + 0x48))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    Args6 *a0q = q;
                    __asm__("" : "+f"(f0), "+r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(volatile float *)(a0 + 0x4C) = f0;
                    q->b = bb0;
                    arg.u.q.c = a1;
                    arg.u.q.d = a2;
                    *(void * volatile *)&q->e = e;
                    arg.u.q.f = s3;
                    arg.u.q.a = s2;
                    func_01B12B10(a0q);
                }
            }
        }
    }

    arg.p.a = a0 + 0x320;
    arg.p.b = D_01B00BF0;
    arg.p.c = s2;
    arg.p.d = D_01B17EB4;
    arg.p.e = D_01B17E88;
    arg.p.f = (void *)5;
    func_01B15AE8(&arg.p);

    {
        u8 *v0 = D_01B00C60;
        *(void **)(v0 + 0x74) = s2;
        *(float *)(v0 + 0x3C) = 40.0f;
        *(s32 *)(v0 + 0x2C) = 0;
        *(float *)(v0 + 0x60) = 0.95f;
        *(float *)(v0 + 0x64) = 0.95f;
        *(void **)(v0 + 0x70) = D_01B008E0;
        arg.pf.a = v0;
        arg.pf.b = 0;
        arg.pf.c = 1.0f / 30.0f;
        arg.pf.d = f20;
        ego_color_scalar_fade_start(&arg.pf);
    }

    *(s32 *)(a0 + 0x1C) = 0;
}
