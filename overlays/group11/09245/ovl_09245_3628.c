#include "common.h"
#include "externs.h"

typedef struct Ovl09245Actor {
    u8 pad00[0x54];
    s32 w54;
    u8 pad58[0x48];
} Ovl09245Actor;

typedef struct Ovl09245Table {
    u8 pad00[0x20];
    Ovl09245Actor entries[8];
    s32 count;
} Ovl09245Table;

typedef struct Ovl09245Ctx3628 {
    u8 pad00[0x18];
    u32 state;
    Ovl09245Actor *p1C;
    u8 pad20[0x10];
    s32 timer;
    u8 pad34[0x0C];
    u8 sub40[0x20];
    u8 sub60[0x10];
    u8 sub70[0x10];
} Ovl09245Ctx3628;

typedef struct Ovl09245Arg3628 {
    void *p00;
    Ovl09245Ctx3628 *ctx;
} Ovl09245Arg3628;

typedef struct Ovl09245VecObj {
    u8 pad00[0x20];
    float v20[4];
} Ovl09245VecObj;

typedef struct Ovl09245PairObj {
    Ovl09245VecObj a;
    Ovl09245VecObj b;
} Ovl09245PairObj;

typedef struct Ovl09245Node {
    u8 pad00[0x14C];
    u8 b14C;
} Ovl09245Node;

extern void *D_01B00668;
extern u8 D_01B00680;
extern u8 D_01B00820_2[];
extern Ovl09245Table D_01B00A90;
extern Ovl09245VecObj D_01B01090;
extern Ovl09245VecObj D_01B010F0;
extern u8 D_01B01120[];
extern Ovl09245PairObj D_01B01320;
extern Ovl09245PairObj D_01B01380;
extern Ovl09245VecObj D_01B013E0;
extern Ovl09245PairObj D_01B01410;
extern Ovl09245Node D_01B01860;
extern Ovl09245Node D_01B019B0;
extern Ovl09245Node D_01B01B00;
extern u8 D_01B01C50[];
extern u8 D_01B01D50[];
extern u8 D_01B02078[];
extern u8 D_01B020E8[];

void MsSetChrShadow(u8, s32);
int MsCheckChrDisableJump(s32);
int MsSetDamage(int a, int v, int z);

void heave_build_ground_omd(void *, void *, void *);
void heave_launch_start(void *, void *, void *, void *);
void EgoShake_start(void *);
void EgoShake_init(void *);
void effect_clear_screen_offset(void *);
void EgoNode_detach(void *);
void EgoChrs_init(void *);
void func_01B05A08(void *);
void func_01B05AE8(void *);
void func_01B05C38(void *);
void func_01B05D18(void *);
void func_01B05DC0(void *);
void func_01B05DF8(void *);
void func_01B05E30(void *);
void func_01B05E68(void *);
void func_01B05ED8(void *);
void func_01B05F48(void *);
void func_01B05FE8(void *);
void func_01B060F0(void *);
void func_01B08CE8(void *);
void func_01B091B8(void *);
void func_01B09E70(void *);
void func_01B0B728(void *);
void func_01B0B760(void *);
void func_01B0BFD0(void *);
void EgoListItm_unlink(void *);

static __inline__ void call_4778(void *p) { void *m = p; EgoNode_detach(&m); }
static __inline__ void call_4598(void *p) { void *m = p; effect_clear_screen_offset(&m); }
static __inline__ void call_60f0(void *p) { void *m = p; func_01B060F0(&m); }
static __inline__ void call_5fe8(void *p) { void *m = p; func_01B05FE8(&m); }
static __inline__ void call_d028(void *p) { void *m = p; EgoListItm_unlink(&m); }

typedef struct {
    void *a;
    void *b;
    s32 c;
    u8 d;
    u8 pad[3];
} Msg5F48;

typedef struct {
    void *a;
    void *b;
    s32 c;
    void *d;
} Msg4930;

typedef struct {
    void *a;
    s32 b;
    void *c;
    float d;
    s32 e;
} Msg5E30;

typedef struct {
    void *a;
    s32 ret;
} Msg5A08;

typedef struct {
    void *a;
    s32 b;
    float c;
    float d;
    float e;
    float f;
    s32 g;
} Msg44D0;

typedef union {
    void *p[5];
    Msg4930 m4930;
    Msg5F48 m5f48;
    Msg5E30 m5e30;
    Msg5A08 m50;
    struct {
        u8 pad00[0x10];
        union {
            void *p[6];
            Msg44D0 m44d0;
            Msg5A08 m22;
        } u10;
    } s10;
    struct {
        u8 pad00[0x20];
        float vec[4];
        union {
            void *p[4];
            Msg5A08 m31;
        } u30;
        union {
            void *p[2];
            Msg5A08 m32;
        } u40;
    } s20;
} StackFrame3628;

/* DEBT(TYPE): pinned $6 holds BFD0 flag (s32) and pA90 table pointer across case 51 and case 21. */
typedef union {
    s32 i;
    Ovl09245Table *p;
} Reg3628Flag;

void heave_scene_task(Ovl09245Arg3628 *arg)
{
    register void *r2_7_1 __asm__("$7"); /* DEBT(REG): keep D_01B0E3BC / arg3 in $a3 in case 21 BFD0 and heave_launch_start */
    register Reg3628Flag flag __asm__("$6"); /* DEBT(REG): keep BFD0 flag / arg2 in $a2 in case 51 and case 21 */
    register u8 *a68 __asm__("$3"); /* DEBT(REG): keep D_01B00A68 in $v1 in case 51 and case 21 BFD0 */
    register u8 *r_17_1 __asm__("$17"); /* DEBT(REG): keep D_01B00A48 (case 0) and D_01B02078 (case 51) in $s1 */
    StackFrame3628 st;
    Ovl09245Ctx3628 *ctx = arg->ctx;
    Ovl09245Table *pA90 = &D_01B00A90;
    s32 i;

retry:
    {
    u32 state = ctx->state;
    switch (state) {
    case 0:
        {
            s32 count;
            {
                st.m4930.b = D_01B00A48;
                st.m4930.c = D_01B00670;
                st.m4930.d = (void *)0x10;
                st.m4930.a = pA90;
                EgoChrs_init(&st.m4930);
            }
            count = pA90->count;
            for (i = 0; i < count; i++) {
                if (pA90->entries[i].w54 == D_01B00680) {
                    ctx->p1C = &pA90->entries[i];
                    break;
                }
            }
            {
                Ovl09245Node *p1B00;
                r_17_1 = D_01B00A48;
                st.m5f48.b = r_17_1;
                st.m5f48.c = D_01B00670;
                st.m5f48.a = D_01B01120;
                st.m5f48.d = 0;
                func_01B05F48(&st.m5f48);
                p1B00 = &D_01B01B00;

                st.p[0] = &D_01B01410.a;
                st.p[1] = r_17_1;
                func_01B08CE8(st.p);

                {
                    Ovl09245Actor *act = ctx->p1C;
                    st.p[1] = D_01B01410.a.v20;
                    st.p[0] = act;
                    func_01B05DC0(st.p);
                }
                D_01B01410.a.v20[3] = 1.0f;

                st.p[0] = ctx->sub40;
                st.p[1] = r_17_1;
                func_01B091B8(st.p);

                st.p[0] = D_01B01120;
                st.p[1] = ctx->sub60;
                func_01B05ED8(st.p);

                st.p[0] = &D_01B01410.b;
                st.p[1] = r_17_1;
                func_01B08CE8(st.p);

                {
                    Ovl09245VecObj *pB = &D_01B01410.b;
                    void **cmd5 = st.s10.u10.p;
                    u8 *p820 = D_01B00820;
                    float f14;
                    cmd5[1] = r_17_1;
                    f14 = 1.4f;
                    {
                        void **a0 = cmd5;
                        __asm__("" : "+r"(a0) : "f"(f14)); /* DEBT(ORDER): keep lwc1 $f0 (1.4f) before move a0,s5 in case 0 9E70 */
                        __asm__("" : "+r"(a0)); /* DEBT(ORDER): keep move a0,s5 before sw v1,16(sp) in case 0 9E70 */
                        __asm__("" : "+r"(cmd5) : "r"(a0)); /* DEBT(ORDER): keep sw v0,8(s5) after move a0,s5 in case 0 9E70 */
                        *(void *volatile *)&st.s10.u10.p[0] = p1B00;
                        *(float volatile *)&pB->v20[2] = 1.0f;
                        *(float volatile *)&pB->v20[3] = f14;
                        *(void *volatile *)&cmd5[2] = p820;
                        *(void *volatile *)&st.s10.u10.p[5] = pB;
                        *(float volatile *)&pB->v20[0] = 1.0f;
                        *(float volatile *)&pB->v20[1] = 1.0f;
                        st.s10.u10.p[3] = &D_01B01410.a;
                        st.s10.u10.p[4] = ctx->sub40;
                        func_01B09E70(a0);
                    }
                }

                p1B00->b14C = 1;
                heave_build_ground_omd(ctx->sub70, &D_01B01410.a, ctx->sub40);

                st.p[0] = D_01B00FC0;
                st.p[1] = D_01B00A68;
                EgoShake_init(st.p);
                ctx->state = 10;
            }
        }
        break;

    case 10:
        {
            u8 *p1120 = D_01B01120;
            Ovl09245VecObj *p13E0 = &D_01B013E0;
            st.p[0] = p13E0;
            st.p[1] = D_01B00A48;
            func_01B08CE8(st.p);
            st.p[0] = ctx->p1C;
            st.p[1] = p13E0->v20;
            func_01B05D18(st.p);
            p13E0->v20[1] -= 0.1f;
            st.p[0] = p1120;
            st.p[1] = p13E0->v20;
            func_01B05E68(st.p);
            ctx->state++;
        }
        break;

    case 11:
        {
            float f44 = 44.0f;
            Ovl09245VecObj *p13E0;
            s32 c186;
            u8 *p1120;
            float *p13E0_v20;
            p13E0 = &D_01B013E0;
            c186 = 186;
            p1120 = D_01B01120;
            p13E0_v20 = p13E0->v20;
            st.m5e30.b = c186;
            st.m5e30.a = p1120;
            st.m5e30.c = p13E0_v20;
            st.m5e30.d = f44;
            st.m5e30.e = 11;
            func_01B05E30(&st.m5e30);
            ctx->state = 50;
        }
        break;

    case 50:
        st.m50.a = D_01B01120;
        func_01B05A08(&st.m50);
        if (st.m50.ret == 0) {
            break;
        }
        {
            void **p = st.s10.u10.p;
            u8 *c187 = (u8 *)187;
            __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
            st.s10.u10.p[0] = D_01B01120;
            p[1] = c187;
            func_01B05AE8(p);
        }
        ctx->timer = 0;
        ctx->state++;
        /* fallthrough */

    case 51:
        if (ctx->timer < 2) {
            break;
        }
        {
            register Ovl09245VecObj *p10F0 __asm__("$21") = &D_01B010F0; /* DEBT(REG): pin p10F0 to $s5 so ctx stays in $s8 across function */
            u8 *pA48 = D_01B00A48;
            void **cmd = st.s10.u10.p;
            register Ovl09245Node *p19B0 __asm__("$22"); /* DEBT(REG): pin p19B0 to $s6 to prevent s-reg shift into ctx ($s8) */
            Ovl09245VecObj *p13B0;
            register u8 *p1D50 __asm__("$23"); /* DEBT(REG): pin p1D50 to $s7 to prevent ctx shifting from $s8 to $s7 */
            u8 *p1120;
            Ovl09245VecObj *p1380;
            float f1;
            __asm__("" : "+r"(cmd)); /* DEBT(ORDER): keep addiu s0,sp,16 before case 51 address setups */

            st.s10.u10.p[0] = p10F0;
            __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
            p19B0 = &D_01B019B0;
            p13B0 = &D_01B01380.b;
            p1D50 = D_01B01D50;
            p1120 = D_01B01120;
            __asm__("" : "+r"(pA48) : "r"(p13B0), "r"(p19B0), "r"(p1120), "r"(p1D50)); /* DEBT(ORDER): keep pA48 in $s3 and order lui/addiu s2/s6/s1/s7 */
            __asm__("" : "+r"(p10F0) : "r"(p13B0)); /* DEBT(ORDER): keep sw s5,16(sp) before addiu s2,5040 */
            cmd[1] = pA48;
            __asm__("" : "+r"(cmd) : "r"(p13B0), "r"(p19B0), "r"(p1120)); /* DEBT(ORDER): keep move a0,s0 after s2/s6/s1 setups in case 51 */
            func_01B091B8(cmd);
            __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */

            f1 = 1.0f;
            __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
            st.s10.u10.p[0] = p1120;
            st.s10.u10.p[1] = p10F0->v20;
            func_01B05ED8(cmd);

            p1380 = &D_01B01380.a;
            st.s10.u10.p[0] = p13B0;
            cmd[1] = pA48;
            func_01B08CE8(cmd);

            {
                Ovl09245Actor *act = ctx->p1C;
                st.s10.u10.p[1] = p13B0->v20;
                st.s10.u10.p[0] = act;
                func_01B05C38(cmd);
            }

            p13B0->v20[3] = f1;
            __asm__("" : "+r"(p1380) :  : "memory"); /* DEBT(ORDER): keep p13B0->v20[3]=1.0f before sw s1,16(sp) */
            st.s10.u10.p[0] = p1380;
            cmd[1] = pA48;
            func_01B08CE8(cmd);

            {
                float f22 = 2.2f;
                u8 *p820;
                void **a0;
                __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                p820 = D_01B00820;
                st.s10.u10.p[0] = p19B0;
                p1380->v20[2] = f1;
                a0 = cmd;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,s0 at exact retail slot before msg stores */
                *(float volatile *)&p1380->v20[3] = f22;
                *(void *volatile *)&st.s10.u10.p[5] = p1380;
                *(void *volatile *)&st.s10.u10.p[4] = p10F0;
                *(float volatile *)&p1380->v20[0] = f1;
                *(float volatile *)&p1380->v20[1] = f1;
                *(void *volatile *)&cmd[1] = pA48;
                *(void *volatile *)&cmd[2] = p820;
                st.s10.u10.p[3] = p13B0;
                func_01B09E70(a0);
            }

            {
                void *e3bc = D_01B0E3BC;
                s32 one;
                u8 *e390;
                void **a0;
                a68 = D_01B00A68;
                __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                one = 1;
                p19B0->b14C = one;
                e390 = D_01B0E390;
                st.s10.u10.p[0] = p1D50;
                __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                flag.i = 1;
                cmd[1] = a68;
                a0 = cmd;
                __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,s0 at exact retail slot before msg stores */
                st.s10.u10.p[2] = p19B0;
                st.s10.u10.p[3] = e3bc;
                cmd[4] = e390;
                ((s32 *)cmd)[5] = flag.i;
                func_01B0BFD0(a0);
            }

            {
                void *p668 = D_01B00668;
                void **a0;
                r_17_1 = D_01B02078;
                __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                cmd[1] = pA48;
                a0 = cmd;
                cmd[2] = D_01B00820_2;
                st.s10.u10.p[3] = p13B0;
                st.s10.u10.p[4] = p668;
                st.s10.u10.p[0] = r_17_1;
                st.s10.u10.p[5] = 0;
                func_01B0B760(a0);
            }

            st.s10.u10.p[0] = r_17_1;
            st.s10.u10.p[1] = 0;
            func_01B0B728(cmd);

            cmd[1] = (void *)56;
            st.s10.u10.p[0] = ctx->p1C;
            func_01B05AE8(cmd);
            ctx->state = 20;
        }
        break;

    case 20:
        ctx->state = 21;
        break;

    case 21:
        if (ctx->timer < 17) {
            break;
        }
        {
            Ovl09245VecObj *p1320 = &D_01B01320.a;
            Ovl09245Node *p1860 = &D_01B01860;
            u8 *p1C50 = D_01B01C50;
            Ovl09245VecObj *p1350 = &D_01B01320.b;
            Ovl09245VecObj *p1090 = &D_01B01090;
            u8 *p1120 = D_01B01120;
            if (MsCheckChrDisableJump(ctx->p1C->w54) == 0) {
                void **cmd = st.s10.u10.p;
                u8 *pA48 = D_01B00A48;
                st.s10.u10.p[0] = p1320;
                cmd[1] = pA48;
                func_01B08CE8(cmd);

                {
                    float f1;
                    f1 = 1.0f;
                    {
                        Ovl09245Actor *act = ctx->p1C;
                        st.s10.u10.p[1] = p1320->v20;
                        st.s10.u10.p[0] = act;
                        func_01B05DC0(cmd);
                    }

                    {
                        float y;
                        *(float volatile *)&p1320->v20[3] = f1;
                        y = p1320->v20[1] - 0.1f;
                        st.s10.u10.p[0] = p1090;
                        *(void *volatile *)&cmd[1] = pA48;
                        p1320->v20[1] = y;
                        func_01B091B8(cmd);
                    }

                    st.s10.u10.p[0] = p1120;
                    st.s10.u10.p[1] = p1090->v20;
                    func_01B05ED8(cmd);

                    st.s10.u10.p[0] = p1350;
                    cmd[1] = pA48;
                    func_01B08CE8(cmd);

                    {
                        float f3 = 3.0f;
                        u8 *p820 = D_01B00820;
                        void **a0;
                        st.s10.u10.p[0] = p1860;
                        *(float volatile *)&p1350->v20[3] = f3;
                        cmd[1] = pA48;
                        a0 = cmd;
                        cmd[2] = p820;
                        *(void *volatile *)&st.s10.u10.p[3] = p1320;
                        *(void *volatile *)&st.s10.u10.p[4] = p1090;
                        *(void *volatile *)&st.s10.u10.p[5] = p1350;
                        *(float volatile *)&p1350->v20[0] = f1;
                        p1350->v20[2] = f1;
                        *(float volatile *)&p1350->v20[1] = f1;
                        func_01B09E70(a0);
                    }

                    {
                        s32 one;
                        u8 *e390;
                        void **a0;
                        r2_7_1 = D_01B0E3BC;
                        a68 = D_01B00A68;
                        __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                        one = 1;
                        p1860->b14C = one;
                        e390 = D_01B0E390;
                        st.s10.u10.p[0] = p1C50;
                        __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
                        flag.i = 2;
                        cmd[1] = a68;
                        a0 = cmd;
                        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,s0 at exact retail slot before msg stores */
                        st.s10.u10.p[2] = p1860;
                        st.s10.u10.p[3] = r2_7_1;
                        cmd[4] = e390;
                        ((s32 *)cmd)[5] = flag.i;
                        func_01B0BFD0(a0);
                    }

                    {
                        Msg44D0 *m44 = (Msg44D0 *)cmd;
                        u8 *pfc0 = D_01B00FC0;
                        float f10 = 10.0f;
                        float f03 = 0.3f;
                        register void **a0 __asm__("$4"); /* DEBT(REG): pin a0=$4 so move a0,s0 precedes sw v0,16(sp) in 44D0 */
                        __asm__("" : "+f"(f03) : "f"(f10)); /* DEBT(ORDER): keep lwc1 $f1 (10.0f) before lwc1 $f0 (0.3f) in 44D0 */
                        st.s10.u10.m44d0.b = 0;
                        a0 = cmd;
                        __asm__ volatile("" : "+r"(a0)); /* DEBT(ORDER): place move a0,s0 at exact retail slot before msg stores */
                        st.s10.u10.m44d0.a = pfc0;
                        m44->e = f10;
                        m44->d = f03;
                        m44->f = f10;
                        m44->c = f1;
                        st.s10.u10.m44d0.g = 0;
                        EgoShake_start(a0);
                    }
                }
                {
                    __asm__("" : "=r"(r2_7_1) : "0"(p1120)); /* DEBT(ORDER): keep move a3,s6 before addiu a0,8424 for heave_launch_start */
                    flag.p = pA90;
                    heave_launch_start(D_01B020E8, ctx->p1C, flag.p, r2_7_1);
                }
                MsSetChrShadow(D_01B00680, 0);
            } else {
                MsSetDamage(D_01B00670, -5, 0);
                call_4778(D_01B00FC0);
                call_4598(D_01B00FC0);
            }
            ctx->state++;
        }
        break;

    case 22:
        st.s10.u10.m22.a = D_01B01120;
        func_01B05A08(&st.s10.u10.m22);
        if (st.s10.u10.m22.ret != 0) {
            ctx->state = 30;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;

    case 30:
        {
            void **p30 = st.s20.u30.p;
            float *vec = st.s20.vec;
            st.s20.u30.p[0] = D_01B01120;
            p30[1] = vec;
            func_01B05D18(p30);
            st.s20.u30.p[0] = D_01B01120;
            p30[1] = (void *)188;
            p30[2] = vec;
            st.s20.u30.p[3] = 0;
            func_01B05DF8(p30);
            ctx->state++;
        }
        break;

    case 31:
        st.s20.u30.m31.a = D_01B01120;
        func_01B05A08(&st.s20.u30.m31);
        if (st.s20.u30.m31.ret != 0) {
            void **p40 = st.s20.u40.p;
            u8 *c189 = (u8 *)189;
            __asm__(""); /* DEBT(ORDER): preserve retail instruction schedule across adjacent setup/stores */
            st.s20.u40.p[0] = D_01B01120;
            p40[1] = c189;
            func_01B05AE8(p40);
            ctx->state++;
        }
        break;

    case 32:
        st.s20.u40.m32.a = D_01B01120;
        func_01B05A08(&st.s20.u40.m32);
        if (st.s20.u40.m32.ret != 0) {
            ctx->state = 10000;
            goto retry; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;

    case 10000:
        call_60f0(D_01B01120);
        call_5fe8(D_01B01120);
        call_d028(arg->p00);
        break;
    }
    }

    ctx->timer++;
}
