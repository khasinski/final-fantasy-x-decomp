#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad0[0x1C];
    u8 f1C;                 /* 0x1C */
    u8 pad1D[3];
    u8 f20[0x38];           /* 0x20 */
    s32 f58;                /* 0x58 */
    u8 pad5C[8];
    s32 f64;                /* 0x64 */
    s32 f68;                /* 0x68 */
    s32 f6C;                /* 0x6C */
    u8 pad70;
    u8 f71;                 /* 0x71 */
    u8 pad72[0x59E];
    s32 f610;               /* 0x610 */
    float f614;             /* 0x614 */
} Obj6DB8;

typedef struct {
    void *f00;
    void *f04;
    s32 f08;
    u8 f0C;
} MsgC8F0;

extern u8 g_target_ids;
extern u8 g_task_tag[];
extern u8 g_caster_pos[];
extern u8 g_caster_rot[];
extern u8 g_sym_12e0[];
extern u8 g_target_ego_chr[];

extern void energy_ray_scene_task(void);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoLookAng_init(void *);
extern void EgoChr_init(void *);

typedef union {
    u8 b[4];
    float f;
} AliasF6DB8;

void energy_ray_scene_start(Obj6DB8 *s0) {
    union {
        void *p[4];
        MsgC8F0 c;
    } msg;

    msg.p[0] = s0;
    msg.p[1] = (void *)energy_ray_scene_task;
    msg.p[2] = s0;
    EgoTask_init(&msg);

    msg.p[0] = g_task_tag;
    msg.p[1] = s0;
    EgoTaskTag_push_back(&msg);

    s0->f1C = 0;
    msg.p[0] = s0->f20;
    msg.p[1] = g_caster_rot;
    msg.p[2] = g_sym_0cb0;
    msg.p[3] = g_caster_pos;
    EgoLookAng_init(&msg);

    {
        float fm3 = -3.0f;
        s32 cm2000;
        u8 *p12e0;
        s32 arg680;
        s0->f71 = 1;
        s0->f610 = 0;
        cm2000 = -0x2000;
        arg680 = g_sym_0680;
        p12e0 = g_sym_12e0;
        s0->f64 = 0;
        s0->f68 = 0;
        s0->f6C = 0;
        s0->f614 = fm3;
        s0->f58 = cm2000;

        if (MsGetSummonerNum(arg680) == 0xFF) {
            s32 one = 1;
            msg.c.f00 = p12e0;
            msg.c.f04 = g_sym_0a78;
            msg.c.f08 = 1;
            msg.c.f0C = 0;
            EgoChr_init(&msg);
        } else {
            s32 v = MsGetSummonerNum(g_sym_0680);
            msg.c.f00 = p12e0;
            msg.c.f04 = g_sym_0a78;
            msg.c.f08 = v;
            msg.c.f0C = 0;
            EgoChr_init(&msg);
        }

        msg.c.f00 = g_target_ego_chr;
        msg.c.f04 = g_sym_0a78;
        msg.c.f08 = g_target_ids;
        msg.c.f0C = 0;
        EgoChr_init(&msg);
    }
}
