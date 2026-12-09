/* Scene controller at 0x01B1DEE0. The sequence starts the child effects, waits for
 * their frame thresholds, emits an effect at the selected targets' mean position
 * and releases the scene when its final child reaches state 20000.
 * Unmatched. The setup and target-center blocks still differ in register allocation.
 */
#include "vector_ops.h"
typedef struct {
    u8 pad00[0x18];
    u32 state;
    s32 frame;
    s32 releaseDelay;
    u8 pad24[0x0c];
    u8 actor[0x540];
    u8 motion[0x34];
    u8 emitter[0x3c];
    u8 texture[0x50];
    struct {
        u8 pad00[0x18];
        u32 state;
        u8 tail[0x24];
    } finalChild;
    u8 firstWave[0x6d00];
    u8 secondWave[0x8c70];
    u8 trail[0x50];
    u8 targetEffect[0];
} SceneController;

typedef struct {
    void *task;
    SceneController *work;
} Task;
typedef struct {
    float targetPosition[4];
    float offsetSum[4];
    float origin[4];
} TargetParameters;
typedef union {
    void *p[12];
    TargetParameters targets;
    struct {
        void *fade;
        void *parent;
        float rate;
        float end;
    } fade;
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
void func_01B1DEE0(Task *task)
{
    struct {
        float center[4];
        Parameters args;
    } frame;
    void *release0, *release1, *release2, *release3, *release4, *release5, *release6;
    SceneController *w = task->work;
loop:
    switch (w->state) {
    case 0: {
        void **p = frame.args.p;
        u8 *a = D_01B00C10;
        u8 *parent = D_01B00B08;
        u8 *sub;
        u8 *fade;
        /* DEBT(REG): Keep object in $21 for the assignment to frame.args.p[4]. */
        register u8 *object __asm__("$21") = w->actor;
        u8 *motion = w->motion;
        u8 *texture = w->texture;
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
        FIELD(float, fade, 0x30) = 0.5f;
        frame.args.p[0] = fade;
        ((Parameters *)p)->fade.rate = 0.03f;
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
            void **arg = p;
            frame.args.p[0] = texture;
            frame.args.p[2] = FIELD(void *, a, 0x58);
            *(void *volatile *)&p[3] = (void *)0x70;
            /* DEBT(ORDER): Keep arg live across this point. The memory clobber also constrains loads and stores. */
            __asm__("" : "+r"(arg) : : "memory");
            p[1] = parent;
            func_01B266C0(arg);
        }
        object = w->emitter;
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
        func_01B1A2D0(&w->finalChild, a);
        w->state = 10;
        goto loop;
    }
    case 10:
        if (w->frame >= 40) {
            func_01B1AFD8(w->firstWave, D_01B00C10, w->actor, w->texture);
            w->state++;
        }
        break;
    case 11:
        if (w->frame >= 52) {
            w->state = 30;
            goto loop;
        }
        break;
    case 30:
        if (w->frame >= 102) {
            func_01B1C758(w->secondWave, D_01B00C10, w->actor, w->motion);
            func_01B1CC08(w->trail, w->actor);
            w->state = 20;
            goto loop;
        }
        break;
    case 20:
        if (w->frame >= 298) {
            /* DEBT(FAKE): This stack binding reproduces the original sp-relative
             * addressing of the three target vectors. */
            /* DEBT(REG): Hold the frame base in sp for the position query. */
            register u8 *base __asm__("$29") = (u8 *)&frame;
            float r;
            /* DEBT(REG): Keep the target position in s2 across the query and VU operations. */
            register float *pos __asm__("$18") = (float *)(base + 16);
            /* DEBT(REG): Keep the accumulated offset in s1 across target queries. */
            register float *sum __asm__("$17");
            float *destination = frame.center;
            int cur = 0;
            /* DEBT(REG): Keep accepted in $22 for the assignment to r. */
            register int accepted __asm__("$22") = 0;
            float one;
            /* DEBT(ORDER): Keep pos live across this point. */
            __asm__("" : "+r"(pos));
            func_002DD0B0(frame.args.targets.origin, D_01B00870);
            /* DEBT(ORDER): Keep base live across this point. */
            __asm__("" : "+r"(base));
            one = 1.0f;
            frame.args.targets.offsetSum[0] = 0;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile float *)frame.args.targets.offsetSum)[1]. */
            ((volatile float *)frame.args.targets.offsetSum)[1] = 0;
            /* DEBT(ORDER): Preserve the compiler-visible volatile access in the assignment to ((volatile float *)frame.args.targets.offsetSum)[2]. */
            ((volatile float *)frame.args.targets.offsetSum)[2] = 0;
            ((TargetParameters *)pos)->offsetSum[3] = one;
            if (cur < D_01B00734) {
                sum = frame.args.targets.offsetSum;
                for (;;) {
                    /* DEBT(REG): Keep actors in $2 for the assignment to actor. */
                    register u8 *actors __asm__("$2") = D_01B00740;
                    u8 *actor;
                    int limit;
                    actor = actors + cur;
                    if (MsEffectGetTargetFlag(*actor)) {
                        MsGetChrBtlPos(*actor, (float *)(base + 16));
                        {
                            float *right = (float *)(base + 48);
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
                sum = frame.args.targets.offsetSum;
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
                /* DEBT(ORDER): Keep base live across this point. */
                __asm__("" : "+r"(base));
                OVL_VEC3_OP("vadd", out, (float *)(base + 48), pos);
                out[3] = 1;
            }
            func_01B1DC80(w->targetEffect, D_01B00C10, frame.center, w->motion, w->actor);
            w->releaseDelay = 40;
            w->state++;
        }
        break;
    case 21:
        if (w->releaseDelay <= 0) {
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
            /* DEBT(ORDER): Keep fade, p live across this point. */
            __asm__("" : "+r"(fade), "+r"(p));
            ((Parameters *)p)->fade.rate = rate;
            ((Parameters *)p)->fade.end = one;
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
            w->state = 10000;
            goto loop;
        }
        break;
    case 10000:
        if (w->finalChild.state == 20000) {
            release0 = w->motion;
            func_01B1EF20(&release0);
            release1 = w->motion;
            func_01B1ED28(&release1);
            release2 = w->actor;
            func_01B213C8(&release2);
            release3 = w->actor;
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
    w->frame = (s32)((u32)w->frame + 1U);
    w->releaseDelay = (s32)((u32)w->releaseDelay - 1U);
}
