/* Target scene callback registered by ego_effect_start_task. */
#include "ego.h"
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
    EgoTask task;
    u32 state;
    u8 rest[16];
    u32 frame;
    int count;
    u8 align[12];
    u8 children[3][0xa0];
    Actor *selected[16];
    u8 follow[1];
} Scene_09317;
typedef struct {
    u8 hdr[32];
    float v[4];
} Transform_09317;
typedef struct {
    u8 hdr[0x14c];
    u8 active;
    u8 pad14D[3]; /* The second emitter starts at offset 0x150. */
} Emitter_09317;
/* DEBT(ORDER): Keep the camera initialization address independent of the
 * reference saved for the later binding call. Both refer to D_01B010A0. */
extern u8 cameraInit[] __asm__("D_01B010A0");
extern Collection D_01B009F0;
extern Transform_09317 D_01B011E0[4];
extern Emitter_09317 D_01B01420[2];
extern int D_01B005D0, D_01B005D4;
extern float D_01B005D8, D_01B00710[4];
extern u8 D_01B005E0[];
extern void *D_01B0EE9C, *D_01B005C8;
extern u8 D_01B009A8[], D_01B009C8[], D_01B010A0[], D_01B00F78[], D_01B00F20[], D_01B00F48[], D_01B00FB0[],
    D_01B00FD0[], D_01B02238[], D_01B01D00[], D_01B01C00[], D_01B02200[], D_01B00780[], D_01B0EE70[];
extern u8 *MsGetTargetList(int, int *);
extern s8 MsEffectGetTargetFlag(unsigned char);
extern void ego_build_ground_omd_256(void *, void *, void *), double_reaper_slash_start(void *, void *, int),
    double_reaper_hit_burst_start(void *, void *, int);
extern void EgoChrs_init(void *), func_01B06268(void *), func_01B06A48(void *), EgoShake_init(void *),
    EgoChrDraw_init(void *), EgdBlur_init(void *), func_01B097E8(void *), func_01B09CB8(void *),
    func_01B069D8(void *), func_01B065E8(void *), func_01B06968(void *), func_01B06508(void *),
    func_01B068F8(void *), func_01B068C0(void *), func_01B0A970(void *), func_01B0CAD0(void *),
    func_01B0C260(void *), func_01B0C228(void *), EgdBlur_start_fade(void *), func_01B06658(void *),
    func_01B06310(void *), EgoShake_start(void *), func_01B06818(void *), func_01B06BF0(void *),
    func_01B06AE8(void *), EgoListItm_unlink(void *);

/* Each message is built in the frame of an inline helper, so the frames of consecutive calls share
   stack; the replies that are read back after the call are block locals of their case. */
#define DEF_CALL1(name) static __inline__ void call_##name(void *a) { void *m[1]; m[0] = a; name(m); }
#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL2I(name) static __inline__ void call_##name(void *a, int b) { struct { void *a; int b; } m; m.a = a; m.b = b; name(&m); }
DEF_CALL1(func_01B06BF0)
DEF_CALL1(func_01B06AE8)
DEF_CALL1(EgoListItm_unlink)
DEF_CALL2(EgoShake_init)
DEF_CALL2(EgdBlur_init)
static __inline__ void init_transform(void *transform, void *parent)
{
    struct { void *transform; u8 *parent; } m;
    m.transform = transform;
    m.parent = parent;
    func_01B097E8(&m);
}
DEF_CALL2(func_01B09CB8)
DEF_CALL2(func_01B069D8)
DEF_CALL2(func_01B06968)
DEF_CALL2(func_01B068C0)
DEF_CALL2(func_01B0C228)
DEF_CALL2(func_01B06818)
DEF_CALL2I(func_01B065E8)
static __inline__ void attach_emitter(void *emitter, void *parent, void *resource, void *position, void *model, void *color)
{
    struct {
        void *emitter;
        void *parent;
        void *resource;
        u8 *position;
        u8 *model;
        u8 *color;
    } m;
    m.emitter = emitter;
    m.parent = parent;
    m.resource = resource;
    m.position = position;
    m.model = model;
    m.color = color;
    func_01B0A970(&m);
}

#include "../../types/Word_09150.h"
#include "ovl_resident.h"

static __inline__ void start_collection(void *c, void *parent, int target, int flags)
{
    Word_09150 m[4];
    m[0].p = c;
    m[1].p = parent;
    m[2].i = target;
    m[3].i = flags;
    EgoChrs_init(m);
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
    m.parent = parent;
    m.flags = flags;
    m.kind = kind;
    m.camera = camera;
    func_01B06A48(&m);
}

static __inline__ void start_group(void *group, void *parent, void *collection, int alpha)
{
    Word_09150 m[4];
    m[0].p = group;
    m[1].p = parent;
    m[2].p = collection;
    m[3].i = alpha;
    EgoChrDraw_init(m);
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
    Word_09150 m[4];
    m[0].p = camera;
    m[1].i = motion;
    m[2].p = target;
    m[3].f = speed;
    func_01B068F8(m);
}

static __inline__ void start_effect(void *effect, void *parent, void *emitter, void *a, void *b, int c)
{
    struct {
        void *effect;
        u8 *parent;
        void *emitter;
        void *source;
        u8 *resource;
        int mode;
    } m;
    m.effect = effect;
    m.parent = parent;
    m.emitter = emitter;
    m.source = a;
    m.resource = b;
    m.mode = c;
    func_01B0CAD0(&m);
}

static __inline__ void start_light(void *light, void *parent, void *a, void *b, void *c, int d)
{
    struct {
        void *light;
        u8 *parent;
        u8 *resource;
        u8 *target;
        void *source;
        int mode;
    } m;
    m.light = light;
    m.parent = parent;
    m.resource = a;
    m.target = b;
    m.source = c;
    m.mode = d;
    func_01B0C260(&m);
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
    EgdBlur_start_fade(&m);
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
    EgoShake_start(&m);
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
    register float *p __asm__("$20");

    /* i is mentioned first so that it is numbered, and allocated, ahead of n. */
    n = i = 0;
    sceVu0CopyVector(origin, D_01B00710);
    p = pos;
    sum[0] = 0.0f;
    sum[1] = 0.0f;
    sum[2] = 0.0f;
    sum[3] = 1.0f;
    for (; i < D_01B005D4; i++) {
        if (MsEffectGetTargetFlag(D_01B005E0[i])) {
            MsGetChrBtlPos(D_01B005E0[i], pos);
            OVL_VEC3_SUB(p, p, origin);
            OVL_VEC3_ADD(sum, sum, p);
            n++;
        }
    }
    {
        float inv = 1.0f / n;
        VU0_KE_SCALE_XYZ(p, sum, inv);
    }
    OVL_VEC3_ADD(dst, origin, p);
    dst[3] = 1.0f;
}

void double_reaper_scene_task(EgoTaskCall *call)
{
    Collection *c = &D_01B009F0;
    Scene_09317 *w = call->context;
    int i;
again:
    switch (w->state) {
    case 0: {
        int count;
        int i, j;
        u8 *list;
        void *cam, *data;
        Transform_09317 *pos;
        float *center;
        void *model = D_01B00FB0;
        int kind = 21;
        cam = D_01B010A0;
        data = D_01B00FD0;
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
        start_camera(cameraInit, D_01B009A8, kind, 0);
        call_EgoShake_init(D_01B00F78, D_01B009A8);
        start_group(D_01B00F20, D_01B009C8, c, 255);
        call_EgdBlur_init(D_01B00F48, D_01B009C8);
        init_transform(pos, D_01B009A8);
        calc_center(center);
        pos->v[1] = D_01B005D8;
        call_func_01B09CB8(model, D_01B009A8);
        call_func_01B069D8(cam, data);
        ego_build_ground_omd_256(w->follow, pos, model);
        w->state = 10;
        break;
    }
    case 10: {
        Transform_09317 *pos = &D_01B011E0[3];
        call_func_01B065E8(D_01B010A0, 184);
        call_func_01B06968(D_01B010A0, pos->v);
        double_reaper_slash_start(D_01B02238, w->selected, w->count);
        w->state++;
        break;
    }
    case 11: {
        void *poll[2];
        Transform_09317 *pos, *color, *target;
        Emitter_09317 *e;
        void *model, *effect;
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
        aim_camera(D_01B010A0, 185, target->v, 20.f);
        init_transform(pos, D_01B009A8);
        call_func_01B068C0(D_01B010A0, pos->v);
        pos->v[1] -= .1f;
        pos->v[3] = 1.f;
        init_transform(color, D_01B009A8);
        color->v[0] = 1.f;
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = 1.f;
        attach_emitter(e, D_01B009A8, D_01B00780, pos, model, color);
        e->active = 1;
        start_effect(effect, D_01B009C8, e, D_01B0EE9C, D_01B0EE70, 0);
        start_light(D_01B02200, D_01B009A8, D_01B00780, &D_01B011E0[3], D_01B005C8, 0);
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
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        Transform_09317 *pos, *color;
        Emitter_09317 *e;
        void *model, *effect;
        if ((s32)w->frame < 5)
            break;
        pos = &D_01B011E0[3];
        color = &D_01B011E0[0];
        e = &D_01B01420[0];
        effect = D_01B01C00;
        model = D_01B00FB0;
        init_transform(color, D_01B009A8);
        color->v[0] = 1.f;
        color->v[1] = 1.f;
        color->v[2] = 1.f;
        color->v[3] = .08f;
        attach_emitter(e, D_01B009A8, D_01B00780, pos, model, color);
        e->active = 1;
        start_effect(effect, D_01B009C8, e, D_01B0EE9C, D_01B0EE70, 1);
        for (i = 0; i < w->count; i++) {
            set_motion(w->selected[i], 72, 73);
            shake(w->selected[i], 20.f, .065f, .25f, 1, .4f);
            double_reaper_hit_burst_start(w->children[i], w->selected[i], w->count);
        }
        quake(D_01B00F78, 0, 1.f, .3f, 10.f, 20.f, 1);
        w->state++;
        break;
    }
    case 22:
        w->state = 30;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 10000:
        call_func_01B06BF0(D_01B010A0);
        call_func_01B06AE8(D_01B010A0);
        call_EgoListItm_unlink(&call->task->link);
        break;
    }
    w->frame++;
}
