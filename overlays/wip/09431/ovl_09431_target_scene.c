/* Scene controller at 0x01B1DEE0. The sequence starts the child effects, waits for
 * their frame thresholds, emits an effect at the selected targets' mean position
 * and releases the scene when its final child reaches state 20000.
 * Unmatched. The setup and target-center blocks still differ in register allocation.
 */
#include "vector_ops.h"
typedef struct {
    void *task;
    u8 *work;
} Task;
typedef union {
    void *p[12];
    float v[3][4];
} Parameters;
extern u8 D_01B00B08[], D_01B00B28[], D_01B00B50[], D_01B00C10[], D_01B008E0[], D_01B00740[];
extern float D_01B00870[4];
extern void *D_01B00730, *D_01B00640;
extern int D_01B00734;
extern int MsEffectGetTargetFlag(int);
extern void MsGetChrBtlPos(int, float *);
extern void func_002DD0B0(float *, const float *);
extern void func_01B22798(void *), func_01B211E8(void *), func_01B1ECC0(void *), func_01B25538(void *),
    func_01B25668(void *), func_01B266C0(void *), func_01B2B428(void *), func_01B2B3F0(void *),
    func_01B25748(void *), func_01B1EF20(void *), func_01B1ED28(void *), func_01B213C8(void *),
    func_01B212F8(void *), func_01B22940(void *), func_01B22838(void *), func_01B2CCF0(void *);
extern void func_01B1A2D0(void *, void *), func_01B1AFD8(void *, void *, void *, void *),
    func_01B1C758(void *, void *, void *, void *), func_01B1CC08(void *, void *),
    func_01B1DC80(void *, void *, void *, void *, void *);
#define FIELD(type, p, off) (*(type *)((u8 *)(p) + (off)))
#define STATE FIELD(u32, w, 0x18)
#define FRAME FIELD(int, w, 0x1c)
#define TIMER FIELD(int, w, 0x20)
void func_01B1DEE0(Task *task)
{
    struct {
        float center[4];
        Parameters args;
    } frame;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6;
    /* DEBT(REG): Keep w in $23 for the assignment to u8 *motion. */
    register u8 *w __asm__("$23") = task->work;
    /* DEBT(ORDER): Keep w live across this point. */
    __asm__("" : "+r"(w));
loop:
    switch (STATE) {
    case 0: {
        /* DEBT(REG): Keep p in $18 for the assignment from parent. */
        register void **p __asm__("$18") = frame.args.p;
        /* DEBT(REG): Keep a in $20 for the assignment to frame.args.p[0]. */
        register u8 *a __asm__("$20") = D_01B00C10;
        /* DEBT(REG): Keep parent in $19 for the assignment to p[1]. */
        register u8 *parent __asm__("$19") = D_01B00B08;
        /* DEBT(REG): Keep sub in $17 for the assignment from D_01B00B28. */
        register u8 *sub __asm__("$17");
        /* DEBT(REG): Keep fade in $16 for the assignment from D_01B00B50. */
        register u8 *fade __asm__("$16");
        /* DEBT(REG): Keep object in $21 for the assignment to frame.args.p[4]. */
        register u8 *object __asm__("$21") = w + 0x30;
        u8 *motion = w + 0x570;
        /* DEBT(REG): Keep texture in $22 for the assignment to frame.args.p[0]. */
        register u8 *texture __asm__("$22") = w + 0x5e0;
        /* DEBT(REG): Keep p2 in $17 for the assignment from frame.args.p + 4. */
        register void **p2 __asm__("$17");
        /* DEBT(REG): The retail scene reuses the same scratch argument block across setup calls. */
        /* DEBT(ORDER): Keep parent live across this point. */
        __asm__("" : "+r"(parent));
        /* DEBT(ORDER): Keep p live across this point. */
        __asm__("" : "+r"(p));
        p[1] = parent;
        frame.args.p[0] = a;
        frame.args.p[2] = D_01B00730;
        FIELD(u8, &frame.args, 12) = 0;
        func_01B22798(p);
        p2 = frame.args.p + 4;
        /* DEBT(ORDER): Keep p2 live across this point with D_01B00730 available. */
        __asm__("" : "+r"(p2) : "r"(D_01B00730));
        p2[1] = parent;
        frame.args.p[4] = object;
        frame.args.p[6] = D_01B00730;
        frame.args.p[7] = 0;
        FIELD(u8, &frame.args, 32) = 0;
        func_01B211E8(p2);
        sub = D_01B00B28;
        frame.args.p[0] = motion;
        p[1] = sub;
        func_01B1ECC0(p);
        fade = D_01B00B50;
        p[1] = sub;
        frame.args.p[0] = fade;
        func_01B25538(p);
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x30). */
        FIELD(volatile float, fade, 0x30) = 0.5f;
        frame.args.p[0] = fade;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, p, 8). */
        FIELD(volatile float, p, 8) = 0.03f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x6c). */
        FIELD(volatile float, fade, 0x6c) = 0.5f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x68). */
        FIELD(volatile float, fade, 0x68) = 0.5f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x64). */
        FIELD(volatile float, fade, 0x64) = 0.5f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x60). */
        FIELD(volatile float, fade, 0x60) = 0.5f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x38). */
        FIELD(volatile float, fade, 0x38) = 0.5f;
        /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x34). */
        FIELD(volatile float, fade, 0x34) = 0.5f;
        frame.args.p[1] = 0;
        func_01B25668(p);
        {
            /* DEBT(REG): Keep arg in $4 for the func_01B266C0 operands. */
            register void **arg __asm__("$4") = p;
            frame.args.p[0] = texture;
            frame.args.p[2] = FIELD(void *, a, 0x58);
            *(void *volatile *)&p[3] = (void *)0x70;
            /* DEBT(ORDER): Keep arg live across this point. The memory clobber also constrains loads and stores. */
            __asm__("" : "+r"(arg) : : "memory");
            p[1] = parent;
            func_01B266C0(arg);
        }
        object = w + 0x5a4;
        p[1] = parent;
        p[2] = D_01B008E0;
        frame.args.p[3] = texture;
        frame.args.p[4] = D_01B00640;
        frame.args.p[0] = object;
        frame.args.p[5] = 0;
        func_01B2B428(p);
        frame.args.p[0] = object;
        frame.args.p[1] = 0;
        func_01B2B3F0(p);
        func_01B1A2D0(w + 0x630, a);
        STATE = 10;
        goto loop;
    }
    case 10:
        if (FRAME >= 40) {
            func_01B1AFD8(w + 0x670, D_01B00C10, w + 0x30, w + 0x5e0);
            STATE++;
        }
        break;
    case 11:
        if (FRAME >= 52) {
            STATE = 30;
            goto loop;
        }
        break;
    case 30:
        if (FRAME >= 102) {
            func_01B1C758(w + 0x7370, D_01B00C10, w + 0x30, w + 0x570);
            func_01B1CC08(w + 0xffe0, w + 0x30);
            STATE = 20;
            goto loop;
        }
        break;
    case 20:
        if (FRAME >= 298) {
            /* DEBT(REG): Keep base in $29 for the MsGetChrBtlPos operands. */
            register u8 *base __asm__("$29") = (u8 *)&frame;
            float r;
            /* DEBT(REG): Keep pos in $18 for the assignment from one. */
            /* DEBT(REG): Keep sum in $17 for the assignment from frame.args.v[1]. */
            register float *pos __asm__("$18") = (float *)(base + 16), *sum __asm__("$17");
            float *destination = frame.center;
            /* DEBT(REG): Keep cur in $19 for the test (cur < *(volatile int *)&D_01B00734). */
            register int cur __asm__("$19") = 0;
            /* DEBT(REG): Keep accepted in $22 for the assignment to r. */
            register int accepted __asm__("$22") = 0;
            float one;
            /* DEBT(ORDER): Keep pos live across this point. */
            __asm__("" : "+r"(pos));
            func_002DD0B0(frame.args.v[2], D_01B00870);
            /* DEBT(ORDER): Keep base live across this point. */
            __asm__("" : "+r"(base));
            one = 1.0f;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile float *)frame.args.v[1])[0]. */
            ((volatile float *)frame.args.v[1])[0] = 0;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile float *)frame.args.v[1])[1]. */
            ((volatile float *)frame.args.v[1])[1] = 0;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile float *)frame.args.v[1])[2]. */
            ((volatile float *)frame.args.v[1])[2] = 0;
            FIELD(float, pos, 28) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
            if (cur < *(volatile int *)&D_01B00734) {
                sum = frame.args.v[1];
                for (;;) {
                    /* DEBT(REG): Keep actors in $2 for the assignment to actor. */
                    register u8 *actors __asm__("$2") = D_01B00740;
                    u8 *actor;
                    /* DEBT(REG): Keep limit in $2 for the assignment from *(volatile int *)&D_01B00734. */
                    register int limit __asm__("$2");
                    actor = actors + cur;
                    /* DEBT(ORDER): Require actor at this point to constrain instruction scheduling. */
                    __asm__("" : : "r"(actor));
                    if (MsEffectGetTargetFlag(*actor)) {
                        MsGetChrBtlPos(*actor, (float *)(base + 16));
                        {
                            /* DEBT(REG): Keep right in $2 for the OVL_VEC3_OP operands. */
                            register float *right __asm__("$2") = (float *)(base + 48);
                            /* DEBT(ORDER): Keep right live across this point. */
                            __asm__("" : "+r"(right));
                            OVL_VEC3_OP("vsub", pos, pos, right);
                        }
                        OVL_VEC3_OP("vadd", sum, sum, pos);
                        accepted++;
                    }
                    ++cur;
                    /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to limit. */
                    limit = *(volatile int *)&D_01B00734;
                    if (cur >= limit)
                        break;
                }
            } else {
                sum = frame.args.v[1];
            }
            r = 1.0f / accepted;
            VU0_LQC2(31, 0, sum);
            VU0_LQC2(29, 0, pos);
            VU0_QMTC2(30, r);
            VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
            VU0_SQC2(29, 0, pos);
            {
                /* DEBT(REG): Keep out in $2 for the OVL_VEC3_OP operands. */
                register float *out __asm__("$2") = destination;
                /* DEBT(ORDER): Keep out live across this point. */
                __asm__("" : "+r"(out));
                /* DEBT(ORDER): Keep base live across this point. */
                __asm__("" : "+r"(base));
                OVL_VEC3_OP("vadd", out, (float *)(base + 48), pos);
                out[3] = 1;
            }
            func_01B1DC80(w + 0x10030, D_01B00C10, frame.center, w + 0x570, w + 0x30);
            TIMER = 40;
            STATE++;
        }
        break;
    case 21:
        if (TIMER <= 0) {
            u8 *fade;
            float one;
            float rate;
            /* DEBT(REG): Keep p in $3 for the update p = frame.args.p. */
            register void **p __asm__("$3");
            fade = D_01B00B50;
            rate = 0.02f;
            p = frame.args.p;
            one = 1.0f;
            frame.args.p[0] = fade;
            /* DEBT(ORDER): Require rate at this point to constrain instruction scheduling. */
            __asm__("" : : "f"(rate));
            /* DEBT(ORDER): Require p at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(p));
            /* DEBT(ORDER): Keep fade, p live across this point. */
            __asm__("" : "+r"(fade), "+r"(p));
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, p, 8). */
            FIELD(volatile float, p, 8) = rate;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, p, 12). */
            FIELD(volatile float, p, 12) = one;
            /* DEBT(ORDER): Keep one, rate live across this point. */
            __asm__("" : "+f"(one), "+f"(rate));
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x6c). */
            FIELD(volatile float, fade, 0x6c) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x68). */
            FIELD(volatile float, fade, 0x68) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x64). */
            FIELD(volatile float, fade, 0x64) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x60). */
            FIELD(volatile float, fade, 0x60) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x38). */
            FIELD(volatile float, fade, 0x38) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x34). */
            FIELD(volatile float, fade, 0x34) = one;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to FIELD(volatile float, fade, 0x30). */
            FIELD(volatile float, fade, 0x30) = one;
            frame.args.p[1] = 0;
            func_01B25748(p);
            STATE = 10000;
            goto loop;
        }
        break;
    case 10000:
        if (FIELD(u32, w, 0x648) == 20000) {
            release0 = w + 0x570;
            func_01B1EF20(&release0);
            release1 = w + 0x570;
            func_01B1ED28(&release1);
            release2 = w + 0x30;
            func_01B213C8(&release2);
            release3 = w + 0x30;
            func_01B212F8(&release3);
            release4 = D_01B00C10;
            func_01B22940(&release4);
            release5 = D_01B00C10;
            func_01B22838(&release5);
            release6 = task->task;
            func_01B2CCF0(&release6);
        }
        break;
    }
    FRAME++;
    TIMER--;
}
