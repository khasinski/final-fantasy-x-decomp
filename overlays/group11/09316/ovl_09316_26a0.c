/* PAL 0x01B026A0, container 09316. Effect state dispatcher. */
#include "ego.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x54];
    s32 actor;
    u8 pad58[0x48];
} Entry0950;

typedef struct {
    u8 pad00[0x20];
    Entry0950 entries[8];
    s32 count;
} Obj0950;

typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x0C];
    s32 counter28;
    s32 counter2C;
    Entry0950 *node;
    u8 pad34[0x0C];
    u8 sub40[0x40];
} State_09316_26a0;

typedef struct {
    void *node, *parent, *p8, *pC, *p10, *p14, *p18, *p1C, *p20, *p24, *p28, *p2C;
} Args;

extern int D_01B00530;
extern u8 D_01B00540[];
extern u8 D_01B006B0[];
extern u8 D_01B00904[];
extern Obj0950 D_01B00950;
extern u8 D_01B00E80[];
extern u8 D_01B00EA8[];
extern u8 D_01B01420[];
typedef struct { u8 pad00[0x34]; s32 w34; u8 pad38[0x0C]; u8 b44; } Obj1460;
extern Obj1460 D_01B01460;
extern u8 D_01B014B0[];
extern u8 D_01B01510[];
extern u8 D_01B01540[];
extern u8 D_01B01690[];
extern u8 D_01B017E0[];
extern u8 D_01B018E0[];
extern u8 D_01B0E130[];
extern void *D_01B0E15C;
extern int D_01B018C8;

extern void ego_build_ground_omd_256(void *, void *, void *);
extern void EgoChrs_init(void *);
extern void EgoChrDraw_mark_done(void *);
extern void EgoChrDraw_init(void *);
extern void func_01B04258(void *);
extern void func_01B07CA8(void *);
extern void func_01B07D30(void *);
extern void EgoChrAng_init(void *);
extern void func_01B0B4F0(void *);
extern void func_01B0B528(void *);
extern void func_01B0BD98(void *);

extern void MsSetMove(int, int, int, int, int, int, float, float, float, float, float);
extern void MsEffectEndMotion(int, int);

/* DEBT(TYPE): pinned $4 holds D_01B00530 (u32) in case 0 init and split overlay pointers later; separate local reorders lui D_01B01460/D_01B00908 and moves $17=0 into jal delay slot. */
typedef union {
    u8 *p;
    u32 u;
} Reg26A0;

void leaping_swing_scene_task(EgoTaskCall *arg0)
{
    register u8 *r_3_1 __asm__("$3");
    register Reg26A0 r_4_1 __asm__("$4");
    Args args;
    void *detach;
    EgoListItm *release;
    State_09316_26a0 *st = arg0->context;
    Obj0950 *p950 = &D_01B00950;

again:
    switch (st->state) {
    case 0: {
        s32 i;
        Obj1460 *p1460;
        {
            void *p908 = D_01B00908;
            Args *a0;
            void *p10;
            r_4_1.u = (u32)(D_01B00530);
            *(void *volatile *)&args.node = p950;
            *(u32 volatile *)&args.p8 = r_4_1.u;
            p1460 = &D_01B01460;
            __asm__("" : "+r"(p908) : "r"(p1460)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0 = &args;
            p10 = (void *)0x10;
            args.parent = p908;
            args.pC = p10;
            EgoChrs_init(a0);
        }
        for (i = 0; i < p950->count; i++) {
            if (p950->entries[i].actor == *D_01B00540) {
                st->node = &p950->entries[i];
                break;
            }
        }
        for (i = 0; i < p950->count; i++) {
            args.node = &p950->entries[i];
            ((u8 *)&args)[4] = 255;
            func_01B04258(&args);
        }
        {
            void *pE80 = D_01B00E80;
            void *p928 = D_01B00928;
            register void *pff __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            Args *a0;
            void *p908_s0;
            args.node = pE80;
            pff = (void *)0xFF;
            p908_s0 = D_01B00908;
            args.parent = p928;
            a0 = &args;
            __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            args.pC = pff;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            args.p8 = p950;
            EgoChrDraw_init(a0);
            args.p8 = st->node;
            args.node = p1460;
            args.parent = p908_s0;
            func_01B07CA8(&args);
            {
                u8 v = (*D_01B00904 + 2) & 0xFF;
                p1460->b44 = 0;
                p1460->w34 = 0;
                args.node = p1460;
                ((u8 *)&args)[5] = v;
            }
            func_01B07D30(&args);
            {
                r_4_1.p = (u8 *)0x01B00000;
                __asm__("" : "+r"(r_4_1.p));
                r_4_1.p += 0x1420;
                args.parent = p908_s0;
                args.node = r_4_1.p;
                EgoChrAng_init(&args);
            }
            {
                u32 b530;
                u8 *pea8;
                register void *d528 __asm__("$6");
                b530 = *(u8 *)&D_01B00530;
                r_4_1.p = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(r_4_1.p));
                pea8 = r_4_1.p + 0xEA8;
                r_3_1 = (u8 *)0x01B00000;
                r_4_1.p = (u8 *)0x01B00000;
                __asm__("" : "+r"(r_4_1.p) : "r"(r_3_1));
                d528 = *(void **)(r_3_1 + 0x528);
                r_3_1 = r_4_1.p + 0x6E0;
                r_4_1.p = (u8 *)0x01B00000;
                __asm__("" : "+r"(r_4_1.p));
                r_4_1.p += 0x1420;
                *(u8 *)(r_4_1.p + 0x34) = b530;
                __asm__ volatile("" : : "m"(*(u8 *)(r_4_1.p + 0x34)));
                {
                    Args *p10 = (Args *)&args.p10;
                    Args *a0;
                    p10->parent = p908_s0;
                    a0 = p10;
                    args.p10 = pea8;
                    p10->p8 = r_3_1;
                    args.p20 = d528;
                    __asm__("" : "+r"(a0) : "m"(args.p20));
                    args.p1C = p1460;
                    args.p24 = 0;
                    func_01B0B528(a0);
                }
            }
        }
        {
            u8 *p1420;
            r_4_1.p = st->sub40;
            p1420 = (u8 *)0x01B00000;
            __asm__ volatile("" : "+r"(p1420)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p1420 += 0x1420;
            __asm__("" :  : "r"(p1420));
            ego_build_ground_omd_256(r_4_1.p, p1460, p1420);
            __asm__("" :  : "r"(st->sub40), "r"(st->sub40), "r"(&args.p10));
        }
        st->state = 10;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 10:
        MsEffectSetMotion(D_01B00530, 0xB8);
        args.parent = 0;
        args.node = D_01B00EA8;
        func_01B0B4F0(&args);
        st->state++;
        break;

    case 11:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            u8 *p1690 = D_01B01690;
            u8 *p1510 = D_01B01510;
            u8 *p18e0 = D_01B018E0;
            u8 *p14e0;
            u8 *p908;
            int r = MsEffectSetMotion(D_01B00530, 0xB9);
            float f1 = 1.0f;
            MsSetMove(D_01B00530, 2, st->node->actor,
                          r, 0, 0, 0.0f, 0.0f, f1, 0.0f, 0.0f);
            p14e0 = p1510 - 0x30;
            p908 = D_01B00908;
            args.node = p1510;
            args.parent = p908;
            func_01B077D8(&args);
            MsGetChrBtlPos(D_01B00530, (float *)(p1510 + 0x20));
            *(float *)(p1510 + 0x2C) = f1;
            args.node = p14e0;
            args.parent = p908;
            func_01B077D8(&args);
            *(float *)(p14e0 + 0x20) = f1;
            *(float *)(p14e0 + 0x24) = f1;
            *(float *)(p14e0 + 0x28) = f1;
            *(float *)(p14e0 + 0x2C) = f1;
            args.node = p1690;
            args.parent = p908;
            args.p8 = D_01B006E0;
            args.pC = p1510;
            args.p10 = D_01B006B0;
            args.p14 = p14e0;
            func_01B09C38(&args);
            *(u8 *)(p1690 + 0x14C) = 1;
            args.node = p18e0;
            args.parent = D_01B00928;
            args.p8 = p1690;
            args.pC = D_01B0E15C;
            args.p10 = D_01B0E130;
            args.p14 = (void *)1;
            func_01B0BD98(&args);
            st->state++;
        }
        break;

    case 12:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            st->state = 20;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 20:
        MsEffectSetMotion(D_01B00530, 0xBA);
        st->counter2C = 0;
        st->state++;
        break;

    case 21:
        if (st->counter2C >= 5) {
            u8 *p14b0 = D_01B014B0;
            u8 *p908 = D_01B00908;
            u8 *p1540 = D_01B01540;
            Obj1460 *p1460 = &D_01B01460;
            u8 *p17e0 = D_01B017E0;
            u8 *p1420 = D_01B01420;
            args.node = p14b0;
            args.parent = p908;
            func_01B077D8(&args);
            {
                float f1 = 1.0f;
                *(float *)(p14b0 + 0x20) = f1;
                *(float *)(p14b0 + 0x24) = f1;
                *(float *)(p14b0 + 0x28) = f1;
                *(float *)(p14b0 + 0x2C) = 0.08f;
                args.node = p1540;
                args.parent = p908;
                args.p8 = D_01B006E0;
                args.pC = p1460;
                args.p10 = p1420;
                args.p14 = p14b0;
                func_01B09C38(&args);
            }
            *(u8 *)(p1540 + 0x14C) = 1;
            args.node = p17e0;
            args.parent = D_01B00928;
            args.p8 = p1540;
            args.pC = D_01B0E15C;
            args.p10 = D_01B0E130;
            args.p14 = 0;
            func_01B0BD98(&args);
            MsSetDamage(D_01B00530, -5, 0);
            st->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            st->state = 30;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 30:
        {
            int r = MsEffectSetMotion(D_01B00530, 0xBB);
            MsSetMove(D_01B00530, 1, st->node->actor,
                          r, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        }
        st->state++;
        break;

    case 31:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            MsEffectSetMotion(D_01B00530, 0xBC);
            st->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00530) != 0) {
            MsEffectEndMotion(D_01B00530, 0);
            st->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (D_01B018C8 & 4) {
            detach = D_01B00E80;
            EgoChrDraw_mark_done(&detach);
            MsEffectEndMotion(D_01B00530, 0);
            release = &arg0->task->link;
            EgoListItm_unlink(&release);
        }
        break;
    }

    st->counter2C++;
}
