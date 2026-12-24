#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x1C];
    u8 f1C;             /* 0x1C */
    u8 pad1D[3];
    u8 f20[0x38];       /* 0x20 */
    s32 f58;            /* 0x58 */
    u8 pad5C[8];
    s32 f64;            /* 0x64 */
    float f68;          /* 0x68 */
    s32 f6C;            /* 0x6C */
    u8 pad70;
    u8 f71;             /* 0x71 */
    u8 pad72[0x59E];
    s32 f610;           /* 0x610 */
    float f614;         /* 0x614 */
} Obj66E0;

typedef struct {
    void *a;
    void *b;
    s32 c;
    u8 d;
} MsgC1E0;

extern u8 g_target_ids;
extern u8 g_task_tag[];
extern u8 g_caster_pos[];
extern u8 g_caster_rot[];
extern u8 g_summoner_ego_chr[];

extern void energy_ray_short_scene_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoLookAng_init(void *);
extern void EgoChr_init(void *);

#define DEF_CALL2(name) static __inline__ void call_##name(void *a, void *b) { void *m[2]; m[0] = a; m[1] = b; name(m); }
#define DEF_CALL3(name) static __inline__ void call_##name(void *a, void *b, void *c) { void *m[3]; m[0] = a; m[1] = b; m[2] = c; name(m); }
#define DEF_CALL4(name) static __inline__ void call_##name(void *a, void *b, void *c, void *d) { void *m[4]; m[0] = a; m[1] = b; m[2] = c; m[3] = d; name(m); }

DEF_CALL3(EgoTask_init)
DEF_CALL2(EgoTaskTag_push_back)
DEF_CALL4(EgoLookAng_init)

static __inline__ void call_EgoChr_init(void *a, void *b, s32 c, u8 d) {
    MsgC1E0 m;
    m.a = a;
    m.b = b;
    m.c = c;
    m.d = d;
    EgoChr_init(&m);
}

void energy_ray_short_scene_start(Obj66E0 *s0) {
    union {
        void *p[4];
        MsgC1E0 c;
    } msg;
    u8 *p12e0;
    u8 *p0a78;

    msg.p[0] = s0;
    msg.p[1] = (void *)energy_ray_short_scene_task;
    msg.p[2] = s0;
    EgoTask_init(&msg);

    msg.p[0] = g_task_tag;
    msg.p[1] = s0;
    EgoTaskTag_push_back(&msg);

    s0->f1C = 0;
    msg.p[0] = s0->f20;
    msg.p[1] = g_caster_rot;
    msg.p[2] = g_target_center;
    msg.p[3] = g_caster_pos;
    EgoLookAng_init(&msg);

    p12e0 = g_summoner_ego_chr;
    p0a78 = g_sym_0a78;
    {
        float f01 = 0.1f;
        s0->f610 = 0;
        s0->f64 = 0;
        s0->f6C = 0;
        s0->f58 = -0x2000;
        s0->f71 = 1;
        s0->f614 = -3.0f;
        s0->f68 = f01;
    }

    msg.c.a = p12e0;
    msg.c.b = p0a78;
    msg.c.c = 1;
    msg.c.d = 0;
    EgoChr_init(&msg.c);
    msg.c.a = p12e0 + 0xA0;
    msg.c.b = p0a78;
    msg.c.c = g_target_ids;
    msg.c.d = 0;
    EgoChr_init(&msg.c);
}
