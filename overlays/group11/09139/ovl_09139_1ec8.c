#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjF30;

typedef struct {
    u8 pad00[0x20];
    u8 sub20[0x100];
    u8 sub120[0x100];
    u8 sub220[0x100];
    u8 sub320[0x20];
    Vec4 pos340;
    u8 sub350[0x20];
    Vec4 pos370;
    u8 sub380[0x20];
    Vec4 pos3A0;
    u8 sub3B0[0x20];
    Vec4 scale3D0;
    u8 sub3E0[0x20];
    Vec4 scale400;
    u8 sub410[0x20];
    Vec4 scale430;
    u8 sub440[0x150];
    u8 sub590[0x150];
    u8 sub6E0[0x150];
    float f830;
    u16 state;
} Work9139;

typedef struct {
    void *w00;
    Work9139 *work;
} Task9139;

extern void *D_01B007D0;
extern s32 D_01B007D8;
extern u8 D_01B007E8;
extern u8 D_01B00900[];
extern u8 D_01B00990[];
extern u8 D_01B00BA0[];
extern u8 D_01B00BB8[];
extern u8 D_01B00BD8[];
extern u8 D_01B00C40[];
extern u8 D_01B00E20[];
extern u8 D_01B00E90[];
extern ObjF30 D_01B00F30;
extern u8 D_01B0E2C0[];
extern void *D_01B0E2EC;

typedef struct {
    void *p0;
    void *p1;
    u32 w2;
    u8 b3;
} Msg3C00;


extern void func_01B03960(void *);
extern void func_01B03C00(void *);
extern void func_01B069A0(void *);
extern void EgoBgVal_start_fade(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B07658(void *);
extern void func_01B09DC8(void *);
extern void func_01B0B680(void *);
extern void func_01B0B6B8(void *);
extern void func_01B0BF28(void *);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

void thundaga_uw_task(Task9139 *a0)
{
    Work9139 *w = a0->work;
    float t;
    void *p[13];

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= 1.35f) {
            u8 *sub350 = w->sub350;
            u8 *sub3E0;

            p[0] = sub350;
            p[1] = D_01B00BB8;
            func_01B07658(p);

            sub3E0 = w->sub3E0;
            p[0] = D_01B00E90;
            p[1] = &w->pos370;
            p[2] = 0;
            func_01B03960(p);
            w->pos370.y += 10.0f;

            p[0] = sub3E0;
            p[1] = D_01B00BB8;
            func_01B07658(p);

            {
                float f0 = 1.0f;
                void *p990 = D_01B00990;
                register float f1 __asm__("$f1") = 0.8f; /* DEBT(REG): pin to match ee-gcc allocation */
                void **v0;
                __asm__("" : "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                v0 = &p[4];
                *(void *volatile *)&p[4] = w->sub590;
                *(volatile float *)&w->scale400.z = f0;
                {
                    register void *pc40 __asm__("$5") = D_01B00C40; /* DEBT(REG): pin to match ee-gcc allocation */
                    __asm__("" : "+r"(p990), "+f"(f1) : "r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(volatile float *)&w->scale400.w = f1;
                    *(void *volatile *)&v0[1] = D_01B00BB8;
                    v0[2] = p990;
                    p[7] = sub350;
                    v0[4] = pc40;
                }
                p[9] = sub3E0;
                w->scale400.y = f0;
                w->scale400.x = f0;
                func_01B09DC8(v0);
            }

            p[0] = w->sub120;
            p[1] = D_01B00BD8;
            p[2] = w->sub590;
            p[3] = D_01B0E2EC;
            p[4] = D_01B0E2C0;
            p[5] = 0;
            func_01B0BF28(p);

            MsSetDamage(D_01B007D8, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            p[0] = w->sub320;
            p[1] = D_01B00BB8;
            func_01B07658(p);

            p[0] = D_01B00E90;
            p[1] = &w->pos340;
            p[2] = 0;
            func_01B03960(p);
            w->pos340.y -= 50.0f;

            p[0] = w->sub410;
            p[1] = D_01B00BB8;
            func_01B07658(p);

            w->scale430.x = 1.0f;
            w->scale430.y = 1.0f;
            w->scale430.z = 1.0f;
            w->scale430.w = 0.8f;

            p[0] = w->sub6E0;
            p[1] = D_01B00BB8;
            p[2] = D_01B00990;
            p[3] = w->sub320;
            p[4] = D_01B00C40;
            p[5] = w->sub410;
            func_01B09DC8(p);

            p[0] = w->sub220;
            p[1] = D_01B00BD8;
            p[2] = w->sub6E0;
            p[3] = D_01B0E2EC;
            p[4] = D_01B0E2C0;
            p[5] = (void *)2;
            func_01B0BF28(p);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            D_01B00F30.f6C = 1.0f;
            D_01B00F30.f68 = 1.0f;
            D_01B00F30.f64 = 1.0f;
            D_01B00F30.f60 = 1.0f;
            D_01B00F30.f38 = 1.0f;
            D_01B00F30.f34 = 1.0f;
            D_01B00F30.f30 = 1.0f;

            p[0] = &D_01B00F30;
            p[1] = 0;
            *(float *)&p[2] = 0.05f;
            *(float *)&p[3] = 1.0f;
            EgoBgVal_start_fade_with_threshold(p);

            p[12] = a0->w00;
            EgoListItm_unlink(&p[12]);
        }
        break;
    }
}

void thundaga_uw_start(Work9139 *w)
{
    void *p[10];

    p[0] = w;
    p[1] = (void *)thundaga_uw_task;
    p[2] = w;
    EgoTask_init(p);

    p[0] = D_01B00BA0;
    p[1] = w;
    EgoTaskTag_push_back(p);

    w->f830 = 0.0f;
    w->state = 0;

    {
        Msg3C00 *m = (Msg3C00 *)p;
        m->p0 = D_01B00E90;
        m->p1 = D_01B00BB8;
        m->w2 = D_01B007E8;
        m->b3 = 0;
        func_01B03C00(m);
    }

    p[0] = w->sub380;
    p[1] = D_01B00BB8;
    func_01B07658(p);

    p[0] = D_01B00E90;
    p[1] = &w->pos3A0;
    p[2] = 0;
    func_01B03960(p);

    p[0] = w->sub3B0;
    p[1] = D_01B00BB8;
    func_01B07658(p);

    {
        float f0 = 1.0f;
        register float f1 __asm__("$f1") = 0.8f; /* DEBT(REG): pin to match ee-gcc allocation */
        register void **v0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
        void *p990 = D_01B00990;
        __asm__("" : "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0 = &p[4];
        *(void *volatile *)&p[4] = w->sub440;
        *(volatile float *)&w->scale3D0.z = f0;
        {
            void *pc40 = D_01B00C40;
            __asm__("" : "+r"(p990), "+f"(f1) : "r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)&w->scale3D0.w = f1;
            v0[2] = p990;
            *(void *volatile *)&p[7] = w->sub380;
            v0[4] = pc40;
        }
        p[9] = w->sub3B0;
        *(volatile float *)&w->scale3D0.x = f0;
        *(volatile float *)&w->scale3D0.y = f0;
        v0[1] = D_01B00BB8;
        func_01B09DC8(v0);
    }

    p[0] = w->sub20;
    p[1] = D_01B00BD8;
    p[2] = w->sub440;
    p[3] = D_01B0E2EC;
    p[4] = D_01B0E2C0;
    p[5] = (void *)1;
    func_01B0BF28(p);

    p[0] = D_01B00E20;
    p[1] = D_01B00BB8;
    p[2] = w->sub440;
    p[3] = D_01B00900;
    p[4] = D_01B007D0;
    p[5] = 0;
    func_01B0B6B8(p);

    p[0] = D_01B00E20;
    p[1] = 0;
    func_01B0B680(p);

    p[0] = D_01B00E20 + 0x38;
    p[1] = D_01B00BB8;
    p[2] = w->sub440;
    p[3] = D_01B00900;
    p[4] = D_01B007D0;
    p[5] = (void *)1;
    func_01B0B6B8(p);

    p[0] = D_01B00E20 + 0x38;
    p[1] = 0;
    func_01B0B680(p);

    p[0] = &D_01B00F30;
    p[1] = D_01B00BD8;
    func_01B069A0(p);

    D_01B00F30.f6C = 1.0f / 3.0f;
    D_01B00F30.f68 = 1.0f / 3.0f;
    D_01B00F30.f64 = 1.0f / 3.0f;
    D_01B00F30.f60 = 1.0f / 3.0f;
    D_01B00F30.f38 = 1.0f / 3.0f;
    D_01B00F30.f34 = 1.0f / 3.0f;
    D_01B00F30.f30 = 1.0f / 3.0f;

    p[0] = &D_01B00F30;
    p[1] = 0;
    *(float *)&p[2] = 0.1f;
    EgoBgVal_start_fade(p);
}
