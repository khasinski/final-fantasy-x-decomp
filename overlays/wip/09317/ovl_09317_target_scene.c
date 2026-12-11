/* Target scene callback registered by func_01B04440. Unmatched. */
#include "common.h"
#include "../../vector_ops.h"
typedef struct {
    u8 bytes[0x54];
    s32 id;
    u8 rest[0x48];
} __attribute__((aligned(16))) Actor;
typedef struct {
    u8 hdr[32];
    Actor actors[8];
    s32 count;
} Collection;
typedef struct {
    u8 pad[24];
    u32 state;
    u8 rest[16];
    u32 frame;
    int count;
    u8 align[12];
    u8 children[3][0xa0];
    Actor *selected[16];
    u8 follow[1];
} Scene;
typedef struct {
    void *node;
    Scene *scene;
} Task;
typedef struct {
    u8 hdr[32];
    float v[4];
} Transform;
typedef struct {
    u8 hdr[0x14c];
    u8 active;
} Emitter;
extern Collection D_01B009F0;
extern Transform D_01B011E0[4];
extern Emitter D_01B01420[2];
extern int D_01B005D0, D_01B005D4;
extern float D_01B005D8, D_01B00710[4];
extern u8 D_01B005E0[];
extern void *D_01B0EE9C, *D_01B005C8;
extern u8 D_01B009A8[], D_01B009C8[], D_01B010A0[], D_01B00F78[], D_01B00F20[], D_01B00F48[], D_01B00FB0[],
    D_01B00FD0[], D_01B02238[], D_01B01D00[], D_01B01C00[], D_01B02200[], D_01B00780[], D_01B0EE70[];
extern u8 *MsGetTargetList(int, int *);
extern int MsEffectGetTargetFlag(int);
extern void MsGetChrBtlPos(int, float *), func_002DD0B0(float *, float *);
extern void func_01B02F70(void *, void *, void *), func_01B039E0(void *, void *, int),
    func_01B03268(void *, void *, int);
extern void func_01B04B18(void *), func_01B06268(void *), func_01B06A48(void *), func_01B05430(void *),
    func_01B047C0(void *), func_01B04E48(void *), func_01B097E8(void *), func_01B09CB8(void *),
    func_01B069D8(void *), func_01B065E8(void *), func_01B06968(void *), func_01B06508(void *),
    func_01B068F8(void *), func_01B068C0(void *), func_01B0A970(void *), func_01B0CAD0(void *),
    func_01B0C260(void *), func_01B0C228(void *), func_01B04DC8(void *), func_01B06658(void *),
    func_01B06310(void *), func_01B053D0(void *), func_01B06818(void *), func_01B06BF0(void *),
    func_01B06AE8(void *), func_01B0DB28(void *);

/* Each message is built in the frame of an inline helper, so the frames of consecutive calls share
   stack; the replies that are read back after the call are block locals of their case. */
#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2I(name) static __inline__ void call_##name(void *a, int b) { struct { void *a; int b; } m; m.a = a; m.b = b; name(&m); }
#define DEF_CALL6(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d, void *e, void *f) { void *m[6]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; name(m); }
DEF_CALL1(func_01B06BF0)
DEF_CALL1(func_01B06AE8)
DEF_CALL1(func_01B0DB28)
DEF_CALL2(func_01B05430)
DEF_CALL2(func_01B04E48)
DEF_CALL2(func_01B097E8)
DEF_CALL2(func_01B09CB8)
DEF_CALL2(func_01B069D8)
DEF_CALL2(func_01B06968)
DEF_CALL2(func_01B068C0)
DEF_CALL2(func_01B0C228)
DEF_CALL2(func_01B06818)
DEF_CALL2I(func_01B065E8)
DEF_CALL6(func_01B0A970)

typedef union {
    void *p;
    int i;
    float f;
} Word;

static __inline__ void start_collection(void *c, void *parent, int target, int flags)
{
    Word m[4];
    m[0].p = c;
    m[1].p = parent;
    m[2].i = target;
    m[3].i = flags;
    func_01B04B18(m);
}

static __inline__ void show_actor(void *actor, u8 alpha)
{
    struct {
        void *actor;
        u8 alpha;
    } m;
    m.actor = actor;
    m.alpha = alpha;
    func_01B06268(&m);
}

static __inline__ void start_camera(void *camera, void *parent, int kind, u8 flags)
{
    struct {
        void *camera, *parent;
        int kind;
        u8 flags;
    } m;
    /* DEBT(REG): retail builds the camera address in v1; unpinned, local-alloc gives it v0 and the
       reloaded parent upper half moves to v1. */
    register void *c asm("$3") = camera;
    m.camera = c;
    m.parent = parent;
    m.kind = kind;
    m.flags = flags;
    func_01B06A48(&m);
}

static __inline__ void start_group(void *group, void *parent, void *collection, int alpha)
{
    Word m[4];
    m[0].p = group;
    m[1].p = parent;
    m[2].p = collection;
    m[3].i = alpha;
    func_01B047C0(m);
}

static __inline__ void aim_camera(void *camera, int motion, void *target, float speed)
{
    struct {
        void *f0;
        int f1;
        void *f2;
        float f3;
    } m;
    m.f1 = motion; m.f2 = target; m.f3 = speed; m.f0 = camera;
    func_01B068F8(&m);
}

static __inline__ void move_camera(void *camera, int motion, void *target, float speed)
{
    Word m[4];
    m[0].p = camera;
    m[1].i = motion;
    m[2].p = target;
    m[3].f = speed;
    func_01B068F8(m);
}

static __inline__ void start_effect(void *effect, void *parent, void *emitter, void *a, void *b, int c)
{
    Word m[6];
    m[0].p = effect;
    m[3].p = a;
    m[2].p = emitter;
    m[1].p = parent;
    m[4].p = b;
    m[5].i = c;
    func_01B0CAD0(m);
}

static __inline__ void start_light(void *light, void *parent, void *a, void *b, void *c, int d)
{
    Word m[6];
    m[0].p = light;
    m[1].p = parent;
    m[2].p = a;
    m[4].p = c;
    m[3].p = b;
    m[5].i = d;
    func_01B0C260(m);
}

static __inline__ void flash(void *group, u8 alpha, float scale, u16 in, u16 hold, u16 out, u8 mode)
{
    struct {
        void *group;
        u8 alpha;
        float scale;
        u16 in, hold, out;
        u8 mode;
    } m;
    m.group = group;
    m.alpha = alpha;
    m.scale = scale;
    m.in = in;
    m.hold = hold;
    m.out = out;
    m.mode = mode;
    func_01B04DC8(&m);
}

static __inline__ void set_motion(void *actor, int first, int second)
{
    struct {
        void *f0;
        int f1;
        int f2;
    } m;
    m.f1 = first;
    m.f0 = actor;
    m.f2 = second;
    func_01B06658(&m);
}

static __inline__ void shake(void *actor, float a, float b, float c, u8 mode, float d)
{
    struct {
        void *actor;
        float a, b, c;
        u8 mode;
        float d;
    } m;
    m.actor = actor;
    m.a = a;
    m.b = b;
    m.c = c;
    m.mode = mode;
    m.d = d;
    func_01B06310(&m);
}

static __inline__ void quake(void *camera, int a, float b, float c, float d, float e, int f)
{
    struct {
        void *f0;
        int f1;
        float f2;
        float f3;
        float f4;
        float f5;
        int f6;
    } m;
    m.f0 = camera;
    m.f1 = a;
    m.f2 = b;
    m.f3 = c;
    m.f4 = d;
    m.f5 = e;
    m.f6 = f;
    func_01B053D0(&m);
}

static __inline__ void calc_center(float *dst)
{
    float pos[4];
    float sum[4];
    float origin[4];
    s32 i;
    s32 n;
    /* DEBT(REG): retail keeps the hit position address in s4 for the whole scan; without the pin the
       inlined array address and this pointer get separate registers joined by a copy. */
    register float *p asm("$20");

    /* i is mentioned first so that it is numbered, and allocated, ahead of n. */
    n = i = 0;
    func_002DD0B0(origin, D_01B00710);
    p = pos;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (; i < D_01B005D4; i++) {
        if (MsEffectGetTargetFlag(D_01B005E0[i])) {
            MsGetChrBtlPos(D_01B005E0[i], pos);
            OVL_VEC3_OP("vsub", p, p, origin);
            OVL_VEC3_OP("vadd", sum, sum, p);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(p, sum, inv);
    }
    OVL_VEC3_OP("vadd", dst, origin, p);
    dst[3] = 1.0f;
}

/* Case 11 fills its emitter and effect messages in a different order than case 21 does, so it has
   helpers of its own. */
static __inline__ void attach_emitter(void *e, void *parent, void *a, void *pos, void *model, void *color)
{
    Word m[6];
    m[0].p = e;
    m[1].p = parent;
    m[3].p = pos;
    m[4].p = model;
    m[5].p = color;
    m[2].p = a;
    func_01B0A970(m);
}

static __inline__ void start_effect_at(void *effect, void *parent, void *emitter, void *a, void *b, int c)
{
    Word m[6];
    m[0].p = effect;
    m[4].p = b;
    m[2].p = emitter;
    m[5].i = c;
    m[1].p = parent;
    m[3].p = a;
    func_01B0CAD0(m);
}

void func_01B03A58(Task *task)
{
    Collection *c = &D_01B009F0;
    Scene *w = task->scene;
    int i;
again:
    switch (w->state) {
    case 0: {
        int count;
        int i, j;
        u8 *list;
        Transform *pos;
        float *center;
        void *model = D_01B00FB0;
        /* DEBT(TYPE): as a 64-bit local the camera kind is not propagated into the message by gcse; it is
           rematerialized there after scheduling, which lets the center pointer be spilled before the call. */
        long kind = 21;
        pos = &D_01B011E0[3];
        start_collection(c, D_01B009A8, D_01B005D0, 16);
        list = MsGetTargetList(D_01B005D0, &count);
        w->count = 0;
        for (i = 0; i < c->count; i++, list++) {
            show_actor(&c->actors[i], 255);
            /* The scan compares every slot against the cursor's byte, and the cursor moves once per actor. */
            for (j = 0; j < count; j++) {
                if (c->actors[i].id == *list) {
                    w->selected[w->count] = &c->actors[i];
                    w->count++;
                    break;
                }
            }
        }
        center = pos->v;
        start_camera(D_01B010A0, D_01B009A8, kind, 0);
        call_func_01B05430(D_01B00F78, D_01B009A8);
        start_group(D_01B00F20, D_01B009C8, c, 255);
        call_func_01B04E48(D_01B00F48, D_01B009C8);
        call_func_01B097E8(pos, D_01B009A8);
        calc_center(center);
        pos->v[1] = D_01B005D8;
        call_func_01B09CB8(model, D_01B009A8);
        call_func_01B069D8(D_01B010A0, D_01B00FD0);
        func_01B02F70(w->follow, pos, model);
        w->state = 10;
        break;
    }
    case 10: {
        Transform *pos = &D_01B011E0[3];
        call_func_01B065E8(D_01B010A0, 184);
        call_func_01B06968(D_01B010A0, pos->v);
        func_01B039E0(D_01B02238, w->selected, w->count);
        w->state++;
        break;
    }
    case 11: {
        void *poll[2];
        Transform *pos, *color, *target;
        Emitter *e;
        void *model, *effect;
        u8 *parent;
        poll[0] = D_01B010A0;
        func_01B06508(poll);
        if (!poll[1])
            break;
        pos = &D_01B011E0[2];
        target = &D_01B011E0[3];
        color = &D_01B011E0[1];
        e = &D_01B01420[1];
        effect = D_01B01D00;
        model = D_01B00FB0;
        aim_camera(D_01B010A0, 185, pos[1].v, 20.f);
        call_func_01B097E8(pos, D_01B009A8);
        /* DEBT(FAKE): the parent is read into a local before the camera call; it only changes where
           the second D_01B009A8 load is scheduled. */
        parent = D_01B009A8;
        call_func_01B068C0(D_01B010A0, pos->v);
        pos->v[1] -= .1f;
        pos->v[3] = 1.f;
        call_func_01B097E8(color, parent);
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = 1.f;
        color->v[0] = 1.f;
        attach_emitter(e, D_01B009A8, D_01B00780, pos, model, color);
        e->active = 1;
        start_effect_at(effect, D_01B009C8, e, D_01B0EE9C, D_01B0EE70, 0);
        start_light(D_01B02200, D_01B009A8, D_01B00780, target, D_01B005C8, 0);
        call_func_01B0C228(D_01B02200, 0);
        w->state++;
        break;
    }
    case 12: {
        void *poll[2];
        poll[0] = D_01B010A0;
        func_01B06508(poll);
        if (poll[1]) {
            w->state = 20;
            goto again;
        }
        break;
    }
    case 20:
        call_func_01B065E8(D_01B010A0, 186);
        flash(D_01B00F48, 64, 1.f, 10, 60, 10, 1);
        w->frame = 0;
        w->state++;
        break;
    case 21: {
        Transform *pos, *color;
        Emitter *e;
        void *model, *effect;
        if ((s32)w->frame < 5)
            break;
        pos = &D_01B011E0[3];
        color = &D_01B011E0[0];
        e = &D_01B01420[0];
        effect = D_01B01C00;
        model = D_01B00FB0;
        call_func_01B097E8(color, D_01B009A8);
        color->v[0] = 1.f;
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = .08f;
        call_func_01B0A970(e, D_01B009A8, D_01B00780, pos, model, color);
        e->active = 1;
        start_effect(effect, D_01B009C8, e, D_01B0EE9C, D_01B0EE70, 1);
        for (i = 0; i < w->count; i++) {
            set_motion(w->selected[i], 72, 73);
            shake(w->selected[i], 20.f, .065f, .25f, 1, .4f);
            func_01B03268(w->children[i], w->selected[i], w->count);
        }
        quake(D_01B00F78, 0, 1.f, .3f, 10.f, 20.f, 1);
        w->state++;
        break;
    }
    case 22:
        w->state = 30;
        goto again;
    case 30: {
        float pos[4];
        call_func_01B06818(D_01B010A0, pos);
        move_camera(D_01B010A0, 187, pos, 0);
        w->state++;
        break;
    }
    case 31: {
        void *poll[2];
        poll[0] = D_01B010A0;
        func_01B06508(poll);
        if (!poll[1])
            break;
        call_func_01B065E8(D_01B010A0, 188);
        w->state++;
        break;
    }
    case 32: {
        void *poll[2];
        poll[0] = D_01B010A0;
        func_01B06508(poll);
        if (!poll[1])
            break;
        w->state = 10000;
        goto again;
    }
    case 10000:
        call_func_01B06BF0(D_01B010A0);
        call_func_01B06AE8(D_01B010A0);
        call_func_01B0DB28(task->node);
        break;
    }
    w->frame++;
}
