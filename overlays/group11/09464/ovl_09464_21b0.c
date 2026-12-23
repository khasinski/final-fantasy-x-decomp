/* PAL 0x01B021B0, container 09464 (1,040 B). */
#include "effect.h"

#include "ovl_resident.h"
#include "../../types/Param.h"
#include "externs.h"

extern void *D_01B00410;
extern u8 D_01B007F8_c[];
extern u8 D_01B007F8_d[];
extern void func_01B03B70(void *);
extern u8 D_01B00A80[];

extern float Ch_GetJimen(void *);

extern void func_01B08370(void *);
extern void func_01B09CA0(void *);
extern void func_01B0C3F0(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);

/* DEBT(FAKE): This C reconstruction reproduces the original high/low address
 * sequences and overlapping argument blocks with explicit scheduling hints. */
void ronso_seed_cannon_shot_start(Work09464 *work)
{
    register u8 *r_2 __asm__("$2");
    register u8 *r_4 __asm__("$4");
    register u8 *r_5 __asm__("$5");
    register u8 *r_3 __asm__("$3");
    union {
        float v0[4];
        struct {
            u32 pad[4];
            Param u10;
        } s10;
        struct {
            u32 pad[8];
            Param u20;
        } s20;
    } u;
    Param *p = &u.s10.u10;
    u8 *d5d0;
    u8 *d818;
    u8 *de18;
    u8 *d540;
    float fval;
    float f20;
    u8 *position = work->position.node;
    u8 *primaryModel;
    /* DEBT(REG): Keep the position node live across both model setups. */
    register u8 *secondaryPosition __asm__("$22");
    /* DEBT(REG): Preserve the scale node through the rotation setup. */
    register u8 *secondaryScale __asm__("$20");
    u8 *scale;
    u8 *rotationInput;
    void *res;
    u8 *effect;
    u8 *reference;
    u8 *link;

    {
        Param *a0m = p;
        position = work->position.node;
        primaryModel = work->primaryModel;
        secondaryPosition = work->secondaryPosition.node;
        secondaryScale = work->secondaryScale.node;
        scale = work->scale.node;
        rotationInput = work->rotationInput.node;
        p->p[1] = D_01B007F8;
        u.s10.u10.p[0] = position;
        func_01B06E18(a0m);
    }

    {
        f20 = 1.0f;
        u.s10.u10.p[0] = D_01B00CA0;
        p->w[1] = 11;
        u.s10.u10.p[2] = &work->position.value;
        func_01B03B70(p);
    }

    {
        Param *a0m;
        work->position.value.f[3] = f20;
        r_3 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_3 separate from the following address calculation. */
        u.s10.u10.p[0] = scale;
        __asm__ volatile("" : "+r"(r_3));
        r_3 = (void *)(r_3 + 0x07F8);
        a0m = p;
        p->p[1] = r_3;
        func_01B06E18(a0m);
    }

    {
        u8 *hv1;
        void *v1;
        float f0;
        u8 *hs2;
        u.s20.u20.p[0] = primaryModel;
        r_5 = work->secondaryModel;
        work->scale.value.f[0] = f20;
        hv1 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_5, hv1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(r_5), "+r"(hv1));
        effect = r_5;
        r_2 = (u8 *)&u.s20.u20;
        work->scale.value.f[1] = f20;
        r_5 = (u8 *)&work->reference;
        /* DEBT(ORDER): Keep r_5 live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(r_5));
        reference = r_5;
        v1 = hv1 + 0x0880;
        work->scale.value.f[2] = f20;
        r_5 = work->link;
        f0 = 0.6f;
        hs2 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_5, f0, hs2 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(r_5), "+r"(hs2) : "f"(f0));
        link = r_5;
        d5d0 = hs2 + 0x05D0;
        work->scale.value.f[3] = f0;
        {
            r_4 = r_2;
            u.s20.u20.p[3] = position;
            __asm__ volatile("" : "+r"(r_2));
            ((Param *)r_2)->p[4] = v1;
            u.s20.u20.p[5] = scale;
            r_3 = D_01B007F8_c;
            ((Param *)r_2)->p[2] = d5d0;
            ((Param *)r_2)->p[1] = r_3;
            func_01B0AB38(r_4);
        }
    }

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F7A4;
    p->p[4] = D_01B0F778;
    p->w[5] = 1;
    u.s10.u10.p[0] = work->primary;
    p->p[1] = d818;
    u.s10.u10.p[2] = primaryModel;
    func_01B0D3C0(p);

    {
        s32 a2v;
        void *a0p;
        s32 a1v;
        r_5 = (u8 *)0x01B00000;
        a2v = 0;
        /* DEBT(ORDER): Keep a2v live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a2v));
        a0p = *(void **)(r_5 + 0x0410);
        a1v = 5;
        TkSetVibrateStream(7, 0, op_oef2_a_get(a0p, a1v, a2v));
    }

    {
        void *v0 = D_01B007F8_d;
        u.s10.u10.p[0] = secondaryPosition;
        p->p[1] = v0;
        func_01B06E18(p);
    }

    {
        u_long128 q = work->position.value.quad;
        Param *a0m;
        r_3 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_3 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(r_3));
        u.s10.u10.p[0] = secondaryScale;
        r_3 = (void *)(r_3 + 0x07F8);
        a0m = p;
        /* DEBT(ORDER): Keep r_3, a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a0m) : "r"(r_3));
        work->secondaryPosition.value.quad = q;
        p->p[1] = r_3;
        func_01B06E18(a0m);
    }

    {
        float f0 = 0.0015f;
        u8 *ha1;
        Param *a0m;
        ha1 = (u8 *)0x01B00000;
        work->secondaryScale.value.f[2] = f20;
        /* DEBT(ORDER): Keep ha1 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(ha1));
        r_5 = ha1 + 0x07F8;
        work->secondaryScale.value.f[0] = f20;
        a0m = p;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(a0m));
        work->secondaryScale.value.f[1] = f20;
        /* DEBT(ORDER): Keep f0 live across the adjacent argument stores. */
        __asm__("");
        work->secondaryScale.value.f[3] = f0;
        u.s10.u10.p[0] = rotationInput;
        /* DEBT(ORDER): Keep a1 live across the adjacent argument stores. */
        __asm__("");
        p->p[1] = r_5;
        func_01B08E80(a0m);
    }

    work->rotationInput.value.halves[0] = 0;
    work->rotationInput.value.halves[1] = 0;

    {
        u.s10.u10.p[1] = rotationInput;
        r_2 = work->rotation.node;
        u.s10.u10.p[0] = r_2;
        func_01B09CA0(p);
    }

    {
        u8 *v0e = effect;
        s32 v1c;
        Param *a0m;
        s32 v0c;
        v1c = 0x1000;
        a0m = p;
        u.s10.u10.p[0] = v0e;
        work->rotation.value.angles[1] = v1c;
        v0c = 0x2000;
        p->p[2] = d5d0;
        r_3 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_3, a0m separate from the following address calculation. */
        __asm__ volatile("" : "+r"(r_3), "+r"(a0m));
        work->rotation.value.halves[1] = 0;
        r_3 = (void *)(r_3 + 0x07F8);
        /* DEBT(ORDER): Keep v0c live across the adjacent argument stores. */
        __asm__ volatile("" : "+r"(v0c));
        work->rotation.value.angles[0] = v0c;
        u.s10.u10.p[4] = rotationInput;
        u.s10.u10.p[5] = secondaryScale;
        /* DEBT(ORDER): Keep r_3 live across the adjacent argument stores. */
        __asm__("" :  : "r"(r_3));
        p->p[1] = r_3;
        u.s10.u10.p[3] = secondaryPosition;
        func_01B0AB38(a0m);
    }

    sceVu0CopyVector(reference, D_01B00A80);

    fval = Ch_GetJimen(MsGetChrHandle(D_01B00428));

    {
        u8 *v0p;
        float f2;
        u8 *v1p;
        float f1;
        Param *a0m;
        r_5 = reference;
        v0p = (u8 *)&work->motion;
        f2 = 0.63f;
        v1p = work->callbackData;
        /* DEBT(ORDER): Keep v0p, v1p live across the adjacent argument stores. */
        __asm__("" :  : "r"(v1p), "r"(v0p));
        f1 = 3.0f;
        a0m = p;
        u.s10.u10.p[1] = secondaryPosition;
        u.s10.u10.f[3] = fval;
        u.s10.u10.p[0] = v0p;
        u.s10.u10.p[2] = r_5;
        p->f[4] = f2;
        p->f[6] = f1;
        u.s10.u10.p[7] = v1p;
        u.s10.u10.w[5] = 0;
        func_01B08370(a0m);
    }

    {
        float f0 = 0.5f;
        work->motion.factors[0] = f0;
        work->motion.factors[1] = f0;
        res = op_oef2_a_get(D_01B00410, 4, 0);
    }

    {
        u8 *v1p;
        Param *a0m;
        u8 *v1e;
        p->p[1] = d818;
        v1p = work->sprite;
        u.s10.u10.p[0] = v1p;
        a0m = p;
        v1e = effect;
        u.s10.u10.p[3] = res;
        u.s10.u10.p[2] = v1e;
        func_01B0C3F0(a0m);
    }

    {
        Param *a0m;
        r_4 = link;
        r_2 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_2 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(r_2));
        u.s10.u10.p[2] = work->primary;
        r_2 = (void *)(r_2 + 0x1F00);
        /* DEBT(ORDER): Keep r_2 live across the adjacent argument stores. */
        __asm__("" :  : "r"(r_2));
        u.s10.u10.p[0] = r_4;
        p->p[1] = r_2;
        a0m = p;
        EgoTask_init(a0m);
    }

    {
        void *v0p;
        Param *a0m;
        r_5 = link;
        /* DEBT(ORDER): Keep r_5 live across the adjacent argument stores. */
        __asm__("" :  : "r"(r_5));
        v0p = D_01B007E0;
        /* DEBT(ORDER): Keep v0p live across the adjacent argument stores. */
        __asm__("");
        a0m = p;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__("" : "+r"(a0m));
        u.s10.u10.p[1] = r_5;
        /* DEBT(ORDER): Keep a0m live across the adjacent argument stores. */
        __asm__("" :  : "r"(a0m));
        u.s10.u10.p[0] = v0p;
        EgoTaskTag_push_back(a0m);
    }

    {
        /* DEBT(REG): Build the overlay base in the register used by the following lookup. */
        /* DEBT(REG): Preserve the base for the paired effect descriptors. */
        register u8 *hs2 __asm__("$18");
        void *v1p;
        u8 *hs3;
        Param *a0m;
        u8 *hv1;
        /* DEBT(REG): Keep the table address separate from the descriptor cursor. */
        /* DEBT(REG): Preserve the second descriptor through initialization of the first. */
        register u8 *dde0_r __asm__("$21");
        r_2 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep r_2 separate from the following address calculation. */
        __asm__("");
        hs2 = (u8 *)0x01B00000;
        /* DEBT(ORDER): Keep hs2 separate from the following address calculation. */
        __asm__ volatile("" : "+r"(hs2));
        v1p = *(void **)(r_2 + 0x0410);
        de18 = hs2 + 0x0E18;
        work->phase = 0;
        r_2 = D_01B00B20;
        hs3 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(hs3));
        p->p[2] = r_2;
        d540 = hs3 + 0x0540;
        u.s10.u10.p[4] = v1p;
        a0m = p;
        hv1 = (u8 *)0x01B00000;
        u.s10.u10.p[0] = de18;
        __asm__ volatile("" : "+r"(a0m), "+r"(hv1), "+r"(de18));
        r_3 = hv1 + 0x07F8;
        p->p[3] = d540;
        p->p[1] = r_3;
        dde0_r = de18 - 0x38;
        u.s10.u10.w[5] = 0;
        func_01B0CB50(a0m);

        u.s10.u10.p[0] = de18;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);

        {
            void *a1f;
            s32 v1c;
            r_4 = (u8 *)0x01B00000;
            r_5 = (u8 *)0x01B00000;
            /* DEBT(ORDER): Keep r_5 separate from the following address calculation. */
            __asm__ volatile("" : "+r"(r_5));
            r_2 = *(u8 **)(r_4 + 0x0410);
            a1f = (void *)(r_5 + 0x07F8);
            p->p[1] = a1f;
            v1c = 2;
            u.s10.u10.p[2] = primaryModel;
            a0m = p;
            p->p[3] = d540;
            u.s10.u10.p[4] = r_2;
            p->w[5] = v1c;
            u.s10.u10.p[0] = dde0_r;
            func_01B0CB50(a0m);
        }

        u.s10.u10.p[0] = dde0_r;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);
    }

    work->elapsed = 0.0f;
}
