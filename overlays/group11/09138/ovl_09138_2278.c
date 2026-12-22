/* 09138 effect init (828 B). */

#include "common.h"

#include "ovl_vec.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x20];
    u8 sub20[0x360];
    u8 sub380[0x20];
    Vec4 pos3A0;
    u8 sub3B0[0x20];
    Vec4 scale3D0;
    u8 pad3E0[0x60];
    u8 sub440[0x3F0];
    s32 w830;
    float f834;
    s16 h838;
} Work9138_09138_2278;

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
} ObjF80_09138_2278;

extern void *D_01B00820;
extern u8 D_01B00950[];
extern u8 D_01B00BF0[];
extern u8 D_01B00E70[];
extern u8 D_01B00EE0[];
extern ObjF80_09138_2278 D_01B00F80;
extern void *D_01B0E3FC;

extern void func_01B01F18(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void func_01B03D08(void *);
extern void func_01B0B7C0(void *);
extern void func_01B0B788(void *);
extern s32 ego_chr_is_flying(u32);
extern void func_01B03A68(void *);
extern void func_01B06AA8(void *);
extern void EgoBgVal_start_fade(void *);

void ovl_09138_2278(Work9138_09138_2278 *w)
{
    union {
        void *p[10];
        struct {
            void *p0;
            void *p1;
            u32 w2;
            u8 b3;
        } m3d08;
        struct {
            void *p0;
            void *p1;
            float f2;
        } m6bd8;
    } u;
    u8 *sub380 = w->sub380;
    u8 *sub3B0 = w->sub3B0;
    u8 *sub440 = w->sub440;
    u8 *pc08;
    u8 *pee0;
    u8 *pe70;
    u8 *pe70_38;
    ObjF80_09138_2278 *pf80;
    float f1 = 1.0f;

    u.p[0] = w;
    u.p[1] = (void *)func_01B01F18;
    u.p[2] = w;
    EgoTask_init(u.p);

    u.p[0] = D_01B00BF0;
    u.p[1] = w;
    EgoTaskTag_push_back(u.p);

    w->w830 = 0;
    w->h838 = 0;

    pee0 = D_01B00EE0;
    pc08 = D_01B00C08;
    u.m3d08.p0 = pee0;
    u.m3d08.p1 = pc08;
    u.m3d08.w2 = D_01B00838;
    u.m3d08.b3 = 0;
    func_01B03D08(&u.m3d08);

    u.p[0] = sub380;
    u.p[1] = pc08;
    func_01B07760(u.p);

    u.p[0] = sub3B0;
    u.p[1] = pc08;
    func_01B07760(u.p);

    {
        void *p9e0 = D_01B009E0;
        register void **v0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u.p[4] = sub440;
        v0 = &u.p[4];
        __asm__("" : "+f"(f1) : "r"(v0) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        w->scale3D0.x = f1;
        __asm__("" : "+r"(p9e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+r"(p9e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+f"(f1) : "r"(p9e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            void *pc90 = D_01B00C90;
            w->scale3D0.y = f1;
            __asm__("" : "+r"(v0) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            w->scale3D0.z = f1;
            {
                void **a0_ = v0;
                v0[2] = p9e0;
                u.p[7] = sub380;
                v0[4] = pc90;
                u.p[9] = sub3B0;
                v0[1] = pc08;
                func_01B09ED0(a0_);
            }
        }
    }

    pe70 = D_01B00E70;
    pe70_38 = pe70 + 0x38;
    u.p[0] = pe70;
    u.p[1] = pc08;
    u.p[2] = sub440;
    u.p[3] = D_01B00950;
    u.p[4] = D_01B00820;
    u.p[5] = 0;
    func_01B0B7C0(u.p);

    u.p[0] = pe70;
    u.p[1] = 0;
    func_01B0B788(u.p);

    u.p[0] = pe70_38;
    u.p[1] = pc08;
    u.p[2] = sub440;
    u.p[3] = D_01B00950;
    u.p[4] = D_01B00820;
    u.p[5] = (void *)1;
    func_01B0B7C0(u.p);

    u.p[0] = pe70_38;
    u.p[1] = 0;
    func_01B0B788(u.p);

    if (ego_chr_is_flying(D_01B00838) != 0) {
        u.p[0] = pee0;
        u.p[1] = &w->pos3A0;
        u.p[2] = 0;
        func_01B03A68(u.p);

        w->scale3D0.w = 0.96000004f;
        w->f834 = 1.3f;

        u.p[0] = w->sub20;
        u.p[1] = D_01B00C28;
        u.p[2] = sub440;
        u.p[3] = D_01B0E3FC;
        u.p[4] = D_01B0E3D0;
        u.p[5] = (void *)3;
        func_01B0C030(u.p);
    } else {
        u.p[0] = pee0;
        u.p[1] = &w->pos3A0;
        u.p[2] = (void *)1;
        func_01B03A68(u.p);

        w->pos3A0.y -= 0.2f;
        w->f834 = f1;
        w->scale3D0.w = 0.24000001f;

        u.p[0] = w->sub20;
        u.p[1] = D_01B00C28;
        u.p[2] = sub440;
        u.p[3] = D_01B0E3FC;
        u.p[4] = D_01B0E3D0;
        u.p[5] = 0;
        func_01B0C030(u.p);
    }

    pf80 = &D_01B00F80;
    u.p[0] = pf80;
    u.p[1] = D_01B00C28;
    func_01B06AA8(u.p);

    {
        float third = 1.0f / 3.0f;
        pf80->f6C = third;
        pf80->f68 = third;
        pf80->f64 = third;
        pf80->f60 = third;
        pf80->f38 = third;
        pf80->f34 = third;
        pf80->f30 = third;
        u.m6bd8.p0 = pf80;
        u.m6bd8.f2 = 0.1f;
        u.m6bd8.p1 = 0;
        EgoBgVal_start_fade(&u.m6bd8);
    }
}
