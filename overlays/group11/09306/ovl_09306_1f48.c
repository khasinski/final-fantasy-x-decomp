#include "effect_character.h"
#include "ovl_resident.h"
#include "externs.h"
/* PAL 0x01B01F48: effect state machine (particle setup, fades, target messages). */

typedef struct Obj1F48 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} Obj1F48;

typedef struct Arg1F48 {
    void *p00;    /* 0x00 */
    Obj1F48 *p04; /* 0x04 */
} Arg1F48;

typedef struct Sub1340 {
    u8 pad00[0x30];
    u8 sub30[0x18]; /* 0x30 */
    float f48;      /* 0x48 */
    float f4C;      /* 0x4C */
    float f50;      /* 0x50 */
} Sub1340;

typedef struct Sub12E0 {
    u8 pad00[0x20];
    float f20; /* 0x20 */
    float f24; /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub12E0;

typedef struct Sub14F0 {
    u8 pad00[0x148];
    void *p148; /* 0x148 */
    u8 b14C;    /* 0x14C */
} Sub14F0;

typedef struct Sub0FF0 {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
    s32 w3C; /* 0x3C */
    s32 w40; /* 0x40 */
    s32 w44; /* 0x44 */
} Sub0FF0;

typedef struct Sub1040_09306_1f48 {
    u8 pad00[0x20];
    s32 w20; /* 0x20 */
    s32 w24; /* 0x24 */
    s32 w28; /* 0x28 */
} Sub1040_09306_1f48;

extern u8 D_01B005B8;
extern u8 D_01B00760[];
extern EgoChr D_01B009F0;
extern EgoChr D_01B009F0_b;
extern EgoChr D_01B009F0_c;
extern EgoChr D_01B009F0_d;
extern EgoChr D_01B009F0_e;
extern void *D_01B00F68;
extern u8 D_01B00FB0[];
extern Sub0FF0 D_01B00FF0;
extern Sub1040_09306_1f48 D_01B01040;
extern u8 D_01B01230[];
extern Sub12E0 D_01B012E0;
extern Sub1340 D_01B01340;
extern Sub14F0 D_01B014F0;

extern void MsSetBindToElem(s32 a0, s32 a1, s32 a2);
extern void MsEffectSetSpeed(s32 a0, s32 a1);

extern void EgoMoveVec_rebind(void *msg);
extern void EgoMoveVec_init(void *msg);
extern void EgoSpinAng_init(void *msg);
extern void EgoTgts_cleanup_simple(void *msg);
extern void EgoTgts_detach_all(void *msg);
extern void func_01B041A8(void *msg);
extern void func_01B04410(void *msg);
extern void func_01B04480(void *msg);
extern void func_01B044F0(void *msg);
extern void func_01B07648(void *msg);
extern void EgoOptpos_init(void *msg);
extern void func_01B0AA78(void *msg);
extern void EgoListItm_unlink(void *msg);

static __inline__ void init_particle_msg(void *data, void **q, float one, void *node)
{
    q[0] = node;
    /* DEBT(ORDER): Keep q live at this point to preserve instruction scheduling. */
    __asm__("" : : "r"(q));
}
/* DEBT(TYPE): pinned $3/$18 carry both pointers and integer constants/random shifts across cases. */
typedef union { void *p; u32 u; } Reg1F48_3;
typedef union { u8 *p; s32 i; } Reg1F48_18;

void ego_swallow_pull_task(Arg1F48 *a0)
{
    register Reg1F48_3 r_3_1 __asm__("$3"); /* DEBT(REG): keeps switch root constant 12 and D_01B009F0 temps in v1 */
    register Reg1F48_18 r18 __asm__("$18"); /* DEBT(REG): keeps D_01B00988 and shifted random value in s2 across case 11/20 */
    void *msg0[4]; /* sp+0x00 */
    void *msg1[6]; /* sp+0x10 */
    void *msg30;   /* sp+0x30 */
    void *msg34;   /* sp+0x34 */
    void *msg38;   /* sp+0x38 */
    void *msg3C;   /* sp+0x3C */
    Obj1F48 *fp = a0->p04;
    u32 st = fp->state;
    r_3_1.u = 12;

    if (st == r_3_1.u) {
        goto case_12; /* DEBT(GOTO): manual switch dispatch; switch likely original */
    } else if (st < 13) {
        if (st == 1)
            goto case_1; /* DEBT(GOTO): preserve ee-gcc CFG */
        if (st == 0)
            goto case_0; /* DEBT(GOTO): preserve ee-gcc CFG */
        if (st == 10)
            goto case_10; /* DEBT(GOTO): preserve ee-gcc CFG */
        if (st == 11)
            goto case_11; /* DEBT(GOTO): preserve ee-gcc CFG */
        goto done;
    } else {
        if (st == 21)
            goto case_21; /* DEBT(GOTO): preserve ee-gcc CFG */
        if (st < 22) {
            if (st == 13)
                goto case_13; /* DEBT(GOTO): preserve ee-gcc CFG */
            if (st == 20)
                goto case_20; /* DEBT(GOTO): preserve ee-gcc CFG */
            goto done;
        }
        if (st == 22)
            goto case_22; /* DEBT(GOTO): preserve ee-gcc CFG */
        if (st == 10000)
            goto case_10000; /* DEBT(GOTO): preserve ee-gcc CFG */
        goto done;
    }

    {
        u32 next;
    case_0:
        /* DEBT(ORDER): Keep st live at this point to preserve instruction scheduling. */
        __asm__("" : "+r"(st));
        next = st + 1;
        goto set_state_timer0; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_1:
        if (fp->timer >= 30) {
            fp->state = 10;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_10:
        fp->state = 11;
    case_11:
        if (fp->timer >= 45) {
            /* DEBT(REG): Keep s1 in $17 to match the original register allocation. */
            register Sub1340 *s1 __asm__("$17") = &D_01B01340;
            u8 *v0 = D_01B011E0;
            Sub14F0 *s3 = &D_01B014F0;
            Sub12E0 *s0 = &D_01B012E0;
            u8 *s4 = D_01B00FB0;
            r18.p = D_01B00988;
            /* DEBT(ORDER): Keep s3, s0 live at this point to preserve instruction scheduling. */
            __asm__("" : "+r"(s3) : "r"(s0));
            msg0[0] = s1;
            msg0[1] = r18.p;
            msg0[2] = v0;
            EgoMoveVec_init(msg0);

            {
                r_3_1.p = &D_01B009F0;
                msg0[1] = s1->sub30;
                msg0[0] = r_3_1.p;
                func_01B044F0(msg0);
            }

            s1->f4C = 0.0005f;
            msg0[0] = s0;
            msg0[1] = r18.p;
            func_01B07648(msg0);

            {
                float f0 = 0.001f;
                void *d760;
                /* DEBT(REG): Keep f1 in $f1 to match the original register allocation. */
                register float f1 __asm__("$f1");
                void **q;
                f1 = 1.0f;
                q = msg1;
                init_particle_msg(D_01B00760, msg1, 1.0f, s3);
                d760 = D_01B00760;
                s0->f28 = f0;
                {
                    void **a0m = q;
                    /* DEBT(ORDER): Keep a0m, f1 live at this point to preserve instruction scheduling. */
                    __asm__ volatile("" : "+f"(f1));
                    s0->f2C = f1;
                    /* DEBT(ORDER): Keep a0m, q live at this point to preserve instruction scheduling. */
                    __asm__("" : "+r"(a0m), "+r"(q));
                    q[2] = d760;
                    q[1] = r18.p;
                    msg1[4] = s4;
                    msg1[5] = s0;
                    /* DEBT(ORDER): Keep a0m, f0 live at this point to preserve instruction scheduling. */
                    __asm__("");
                    s0->f24 = f0;
                    s0->f20 = f0;
                    msg1[3] = s1;
                    func_01B0AA78(a0m);
                }
            }

            {
                u8 one = 1;
                void **a0m;
                msg0[1] = s3;
                s3->b14C = one;
                a0m = msg0;
                /* DEBT(ORDER): Keep a0m live at this point to preserve instruction scheduling. */
                __asm__ volatile("" : "+r"(a0m));
                msg0[0] = &D_01B009F0_b;
                func_01B041A8(a0m);
            }

            {
                r_3_1.p = &D_01B009F0_c;
                msg0[1] = (void *)0x51;
                msg0[0] = r_3_1.p;
                func_01B04480(msg0);
            }

            {
                EgoChr *p = &D_01B009F0_d;
                /* DEBT(ORDER): Keep p live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(p));
                MsEffectSetMotion(p->id, 0x51);
            }
            {
                EgoChr *p = &D_01B009F0_e;
                /* DEBT(ORDER): Keep p live at this point to preserve instruction scheduling. */
                __asm__("" : "+r"(p));
                MsEffectSetSpeed(p->id, 0x200);
            }
            s1->f50 = 0.000005f;
            fp->state++;
            fp->timer = 0;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_12:
        if (fp->timer >= 90) {
            EgoChr *p = &D_01B009F0;
            /* DEBT(ORDER): Keep p live at this point to preserve instruction scheduling. */
            __asm__("" : "+r"(p));
            MsEffectSetSpeed(p->id, 0x300);
            D_01B01340.f50 = 0.00008f;
            fp->state++;
            fp->timer = 0;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_13:
        D_01B012E0.f2C -= 1.0f / 60.0f;
        if (fp->timer >= 30) {
            fp->state = 20;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_20:
        {
            u8 *s4;
            u8 *s6;
            Sub1340 *s0;
            u8 *s3;
            Sub14F0 *s7;
            Sub0FF0 *s1;
            Sub1040_09306_1f48 *s5;
            s32 one;

            s4 = D_01B01230;
            s6 = D_01B00988;
            s0 = &D_01B01340;
            s3 = D_01B01270;
            s7 = &D_01B014F0;
            s1 = &D_01B00FF0;
            s5 = &D_01B01040;
            msg0[2] = D_01B00F68;
            msg0[3] = (void *)0xF;
            msg0[0] = s4;
            msg0[1] = s6;
            one = 1;
            EgoOptpos_init(msg0);

            sceVu0CopyVector(s0->sub30, s3 + 0x20);

            msg0[0] = s0;
            msg0[1] = s4;
            EgoMoveVec_rebind(msg0);

            {
                float z = 0.0f;
                void **a0m2 = msg0;
                s0->f50 = z;
                s0->f48 = 0.4f;
                s0->f4C = z;
                msg0[0] = s1;
                msg0[1] = s6;
                ((float *)msg0)[2] = 0.95f;
                EgoSpinAng_init(a0m2);
            }

            {
                s32 a = s5->w20;
                s32 b = s5->w24;
                s32 c = s5->w28;
                s1->w30 = a;
                s1->w34 = b;
                s1->w38 = c;
            }

            {
                s32 v0 = one - (MsRnd() & 2);
                s1->w3C = v0 << 16;
            }
            {
                s32 v0 = one - (MsRnd() & 2);
                s1->w40 = -(v0 << 15);
            }
            {
                s32 r = MsRnd() & 2;
                s7->p148 = s1;
                {
                    void *v0;
                    void *v1 = (void *)0x10;
                    void **a0m3;
                    r18.i = one - r;
                    /* DEBT(ORDER): Keep r18, v1 live at this point to preserve instruction scheduling. */
                    __asm__("" :  : "r"(v1));
                    v0 = &D_01B009F0;
                    r18.i <<= 14;
                    msg0[0] = v0;
                    a0m3 = msg0;
                    /* DEBT(ORDER): Keep a0m3 ordered after msg0[0] = v0 and shift before s1->w44 store. */
                    __asm__("" : "+r"(a0m3) : "r"(v0), "r"(r18.i) : "memory");
                    s1->w44 = r18.i;
                    msg0[1] = v1;
                    func_01B04480(a0m3);
                }
            }

            fp->state++;
            fp->timer = 0;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_21:
        D_01B012E0.f2C += 0.1f;
        if (D_01B012E0.f2C >= 1.0f) {
            D_01B012E0.f2C = 1.0f;
        }
        if (fp->timer >= 10) {
            next = 22;
            goto set_state_timer0; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

    case_22:
        if (fp->timer >= 50) {
            r_3_1.p = &D_01B009F0;
            msg30 = r_3_1.p;
            func_01B04410(&msg30);
            next = 10000;
        set_state_timer0:
            fp->timer = 0;
            /* DEBT(ORDER): Preserve the boundary between the preceding and following updates. */
            __asm__("");
            fp->state = next;
        }
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

case_10000:
    {
        u32 a;
        s32 b;
        /* DEBT(REG): Keep c in $6 to match the original register allocation. */
        register s32 c __asm__("$6");
        /* DEBT(REG): Keep p in $2 to match the original register allocation. */
        register u8 *p __asm__("$2");
        u8 *s0;
        s32 *src;
        src = &D_01B005A8;
        c = 15;
        a = D_01B005B8;
        /* DEBT(ORDER): Keep a live at this point to preserve instruction scheduling. */
        __asm__("" :  : "r"(a));
        p = (u8 *)&D_01B009F0;
        s0 = p - 0x20;
        b = *src;
        MsSetBindToElem(a, b, c);
        msg34 = s0;
        EgoTgts_detach_all(&msg34);
        msg38 = s0;
        EgoTgts_cleanup_simple(&msg38);
        msg3C = a0->p00;
        EgoListItm_unlink(&msg3C);
    }

done:
    fp->timer++;
}
