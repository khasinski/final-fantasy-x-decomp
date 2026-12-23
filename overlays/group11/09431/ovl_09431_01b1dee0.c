/* Scene controller at 0x01B1DEE0. The sequence starts the child effects, waits for
 * their frame thresholds, emits an effect at the selected targets' mean position
 * and releases the scene when its final child reaches state 20000.
 */
#include "vector_ops.h"
#include "ovl_resident.h"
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
} Task_09431_01b1dee0;

/* Fade target driven by EgoBgVal_start_fade (fade in) and EgoBgVal_start_fade_with_threshold (fade out). */
typedef struct {
    u8 pad00[0x30];
    float level30;
    float level34;
    float level38;
    u8 pad3C[0x24];
    float level60;
    float level64;
    float level68;
    float level6C;
} FadeTarget_09431_01b1dee0;

extern u8 D_01B00B08[], D_01B00B28[], D_01B00C10[], D_01B008E0[], D_01B00740[];
extern FadeTarget_09431_01b1dee0 D_01B00B50;
extern float D_01B00870[4];
extern int D_01B00730;
extern void *D_01B00640;
extern int D_01B00734;
extern s8 MsEffectGetTargetFlag(unsigned char);
extern int MsGetChrBtlPos(int, float *);
extern void func_01B22798(void *), EgoTgts_init(void *), EgoShake_init(void *), func_01B25538(void *),
    EgoBgVal_start_fade(void *), EgoBonePos_init(void *), func_01B2B428(void *), func_01B2B3F0(void *),
    EgoBgVal_start_fade_with_threshold(void *), func_01B1EF20(void *), effect_clear_screen_offset(void *), EgoRing_detach(void *),
    func_01B212F8(void *), func_01B22940(void *), func_01B22838(void *), EgoListItm_unlink(void *);
extern void total_annihilation_caster_motion_start(void *, void *), total_annihilation_bolt_volley_start(void *, void *, void *, void *),
    total_annihilation_barrage_start(void *, void *, void *, void *), total_annihilation_damage_seq_start(void *, void *),
    total_annihilation_dual_laser_start(void *, void *, void *, void *, void *);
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
} GroupInitMsg_09431_01b1dee0;

typedef struct {
    void *fade;
    void *parent;
    float rate;
    float end;
} FadeMsg_09431_01b1dee0;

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
    GroupInitMsg_09431_01b1dee0 m;
    m.parent = parent;
    m.object = object;
    m.targetSelector = D_01B00730;
    m.context = 0;
    m.flags = 0;
    EgoTgts_init(&m);
}

#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }

DEF_CALL2(EgoShake_init)
DEF_CALL2(func_01B2B3F0)
DEF_CALL1(func_01B1EF20)
DEF_CALL1(effect_clear_screen_offset)
DEF_CALL1(EgoRing_detach)
DEF_CALL1(func_01B212F8)
DEF_CALL1(func_01B22940)
DEF_CALL1(func_01B22838)
DEF_CALL1(EgoListItm_unlink)

static __inline__ void call_func_01B25538(void *a, void *b)
{
    void *m[2];
    m[1] = b;
    m[0] = a;
    func_01B25538(m);
}

static __inline__ void call_EgoBonePos_init(void *a, void *b, void *c, void *d)
{
    void *m[4];
    m[0] = a;
    m[2] = c;
    m[3] = d;
    m[1] = b;
    EgoBonePos_init(m);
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

static __inline__ void fade_in(FadeTarget_09431_01b1dee0 *fade, float rate, float value)
{
    FadeMsg_09431_01b1dee0 m;
    fade->level6C = value;
    fade->level68 = value;
    fade->level64 = value;
    fade->level60 = value;
    fade->level38 = value;
    fade->level34 = value;
    fade->level30 = value;
    m.fade = fade;
    m.rate = rate;
    m.parent = 0;
    EgoBgVal_start_fade(&m);
}

static __inline__ void fade_out(FadeTarget_09431_01b1dee0 *fade, float rate, float value)
{
    FadeMsg_09431_01b1dee0 m;
    fade->level6C = value;
    fade->level68 = value;
    fade->level64 = value;
    fade->level60 = value;
    fade->level38 = value;
    fade->level34 = value;
    fade->level30 = value;
    m.fade = fade;
    m.rate = rate;
    m.end = value;
    m.parent = 0;
    EgoBgVal_start_fade_with_threshold(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;

    n = 0;
    sceVu0CopyVector(origin, D_01B00870);
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (i = 0; i < D_01B00734; i++) {
        if (MsEffectGetTargetFlag(D_01B00740[i])) {
            MsGetChrBtlPos(D_01B00740[i], pos);
            OVL_VEC3_SUB(pos, pos, origin);
            OVL_VEC3_ADD(sum, sum, pos);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(pos, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, pos);
    dst[3] = 1.0f;
}

void total_annihilation_scene_task(Task_09431_01b1dee0 *task)
{
    float center[4];
    SceneController *w = task->work;
loop:
    switch (w->state) {
    case 0: {
        FadeTarget_09431_01b1dee0 *fade;
        start_scene(D_01B00C10, D_01B00B08);
        start_group(w->actor, D_01B00B08);
        call_EgoShake_init(w->motion, D_01B00B28);
        call_func_01B25538(&D_01B00B50, D_01B00B28);
        fade = &D_01B00B50;
        fade_in(fade, 0.03f, 0.5f);
        call_EgoBonePos_init(w->texture, D_01B00B08, FIELD(void *, D_01B00C10, 0x58), (void *)0x70);
        call_func_01B2B428(w->emitter, D_01B00B08, D_01B008E0, w->texture, D_01B00640, 0);
        call_func_01B2B3F0(w->emitter, 0);
        total_annihilation_caster_motion_start(&w->finalChild, D_01B00C10);
        w->state = 10;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    case 10:
        if (w->frame >= 40) {
            total_annihilation_bolt_volley_start(w->firstWave, D_01B00C10, w->actor, w->texture);
            w->state++;
        }
        break;
    case 11:
        if (w->frame >= 52) {
            w->state = 30;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 30:
        if (w->frame >= 102) {
            total_annihilation_barrage_start(w->secondWave, D_01B00C10, w->actor, w->motion);
            total_annihilation_damage_seq_start(w->trail, w->actor);
            w->state = 20;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 20:
        if (w->frame >= 298) {
            calc_center(center);
            total_annihilation_dual_laser_start(w->targetEffect, D_01B00C10, center, w->motion, w->actor);
            w->releaseDelay = 40;
            w->state++;
        }
        break;
    case 21:
        if (w->releaseDelay <= 0) {
            fade_out(&D_01B00B50, 0.02f, 1.0f);
            w->state = 10000;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        if (w->finalChild.state == 20000) {
            call_func_01B1EF20(w->motion);
            call_effect_clear_screen_offset(w->motion);
            call_EgoRing_detach(w->actor);
            call_func_01B212F8(w->actor);
            call_func_01B22940(D_01B00C10);
            call_func_01B22838(D_01B00C10);
            call_EgoListItm_unlink(task->task);
        }
        break;
    }
    w->frame++;
    w->releaseDelay--;
}
