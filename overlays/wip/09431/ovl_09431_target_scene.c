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
    struct {
        void *object;
        void *parent;
        int targetSelector;
        u8 flags;
    } sceneInit;
    struct {
        void *prefix[4];
        void *object, *parent;
        int targetSelector;
        void *context;
        u8 flags;
    } groupInit;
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
extern int D_01B00730;
extern void *D_01B00640;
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

typedef struct {
    void *object;
    void *parent;
    int targetSelector;
    u8 flags;
} SceneInitMsg;

typedef struct {
    void *object;
    void *parent;
    int targetSelector;
    void *context;
    u8 flags;
} GroupInitMsg;

typedef struct {
    void *fade;
    void *parent;
    float rate;
    float end;
} FadeMsg;

static __inline__ void start_scene(void *object, void *parent)
{
    SceneInitMsg m;
    m.parent = parent;
    m.object = object;
    m.targetSelector = D_01B00730;
    m.flags = 0;
    func_01B22798(&m);
}

static __inline__ void start_group(void *object, void *parent)
{
    GroupInitMsg m;
    m.parent = parent;
    m.object = object;
    m.targetSelector = D_01B00730;
    m.context = 0;
    m.flags = 0;
    func_01B211E8(&m);
}

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }

DEF_CALL2(func_01B1ECC0)
DEF_CALL2(func_01B2B3F0)
DEF_CALL1(func_01B1EF20)
DEF_CALL1(func_01B1ED28)
DEF_CALL1(func_01B213C8)
DEF_CALL1(func_01B212F8)
DEF_CALL1(func_01B22940)
DEF_CALL1(func_01B22838)
DEF_CALL1(func_01B2CCF0)

static __inline__ void call_func_01B25538(void *a, void *b)
{
    void *m[2];
    m[1] = b;
    m[0] = a;
    func_01B25538(m);
}

static __inline__ void call_func_01B266C0(void *a, void *b, void *c, void *d)
{
    void *m[4];
    m[0] = a;
    m[2] = c;
    m[3] = d;
    m[1] = b;
    func_01B266C0(m);
}

static __inline__ void call_func_01B2B428(void *a, void *b, void *c, void *d, void *e, void *f)
{
    void *m[6];
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[4] = e;
    m[0] = a;
    m[5] = f;
    func_01B2B428(m);
}

static __inline__ void fade_in(u8 *fade, float rate, float value)
{
    FadeMsg m;
    FIELD(float, fade, 0x6c) = value;
    FIELD(float, fade, 0x68) = value;
    FIELD(float, fade, 0x64) = value;
    FIELD(float, fade, 0x60) = value;
    FIELD(float, fade, 0x38) = value;
    FIELD(float, fade, 0x34) = value;
    FIELD(float, fade, 0x30) = value;
    m.fade = fade;
    m.rate = rate;
    m.parent = 0;
    func_01B25668(&m);
}

static __inline__ void fade_out(u8 *fade, float rate, float value)
{
    FadeMsg m;
    FIELD(float, fade, 0x6c) = value;
    FIELD(float, fade, 0x68) = value;
    FIELD(float, fade, 0x64) = value;
    FIELD(float, fade, 0x60) = value;
    FIELD(float, fade, 0x38) = value;
    FIELD(float, fade, 0x34) = value;
    FIELD(float, fade, 0x30) = value;
    m.fade = fade;
    m.rate = rate;
    m.end = value;
    m.parent = 0;
    func_01B25748(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    func_002DD0B0(origin, D_01B00870);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00734; i++) {
        if (MsEffectGetTargetFlag(D_01B00740[i])) {
            MsGetChrBtlPos(D_01B00740[i], pos);
            OVL_VEC3_OP("vsub", pos, pos, origin);
            OVL_VEC3_OP("vadd", sum, sum, pos);
            n++;
        }
    }
    {
        union { float f; int i; } inv;
        inv.f = 1.0f / n;
        VU0_LQC2(31, 0, sum);
        VU0_LQC2(29, 0, pos);
        VU0_QMTC2(30, inv.i);
        VU0_OP("vmulx.xyz $vf29, $vf31, $vf30x");
        VU0_SQC2(29, 0, pos);
    }
    OVL_VEC3_OP("vadd", dst, origin, pos);
    dst[3] = 1.0f;
}

void func_01B1DEE0(Task *task)
{
    float center[4];
    SceneController *w = task->work;
loop:
    switch (w->state) {
    case 0: {
        u8 *fade;
        start_scene(D_01B00C10, D_01B00B08);
        start_group(w->actor, D_01B00B08);
        call_func_01B1ECC0(w->motion, D_01B00B28);
        call_func_01B25538(D_01B00B50, D_01B00B28);
        fade = D_01B00B50;
        fade_in(fade, 0.03f, 0.5f);
        call_func_01B266C0(w->texture, D_01B00B08, FIELD(void *, D_01B00C10, 0x58), (void *)0x70);
        call_func_01B2B428(w->emitter, D_01B00B08, D_01B008E0, w->texture, D_01B00640, 0);
        call_func_01B2B3F0(w->emitter, 0);
        func_01B1A2D0(&w->finalChild, D_01B00C10);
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
            calc_center(center);
            func_01B1DC80(w->targetEffect, D_01B00C10, center, w->motion, w->actor);
            w->releaseDelay = 40;
            w->state++;
        }
        break;
    case 21:
        if (w->releaseDelay <= 0) {
            fade_out(D_01B00B50, 0.02f, 1.0f);
            w->state = 10000;
            goto loop;
        }
        break;
    case 10000:
        if (w->finalChild.state == 20000) {
            call_func_01B1EF20(w->motion);
            call_func_01B1ED28(w->motion);
            call_func_01B213C8(w->actor);
            call_func_01B212F8(w->actor);
            call_func_01B22940(D_01B00C10);
            call_func_01B22838(D_01B00C10);
            call_func_01B2CCF0(task->task);
        }
        break;
    }
    w->frame++;
    w->releaseDelay--;
}
