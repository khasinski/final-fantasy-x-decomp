#include "common.h"
#include "externs.h"

#include "energy_ray.h"

typedef struct {
    void *f00;
    void *f04;
    s32 f08;
    u8 f0C;
} MsgC8F0;

extern u8 g_sym_0690;
extern EgoTaskTag g_sym_0a60;
extern u8 g_sym_0b00[];
extern u8 g_sym_0b30[];
extern u8 g_sym_12e0[];
extern u8 g_sym_1380[];

extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoLookAng_init(void *);
extern void fn_01b0c8f0(void *);

void energy_ray_scene_start(EnergyRayScene *scene) {
    union {
        void *p[4];
        EgoTaskInit init;
        EgoTaskArg queue;
        MsgC8F0 c;
    } msg;

    msg.init.obj = &scene->task;
    msg.init.func = energy_ray_scene_task;
    msg.init.context = scene;
    EgoTask_init(&msg.init);

    msg.queue.task = &g_sym_0a60;
    msg.queue.link = &scene->task.link;
    EgoTaskTag_push_back(&msg.queue);

    scene->state = 0;
    msg.p[0] = &scene->look;
    msg.p[1] = g_sym_0b30;
    msg.p[2] = g_sym_0cb0;
    msg.p[3] = g_sym_0b00;
    EgoLookAng_init(&msg);

    {
        float fm3 = -3.0f;
        s32 cm2000;
        u8 *p12e0;
        s32 arg680;
        scene->look.enabled = 1;
        scene->velocity.x = 0;
        cm2000 = -0x2000;
        arg680 = g_sym_0680;
        p12e0 = g_sym_12e0;
        scene->look.f44 = 0;
        scene->look.f48 = 0;
        scene->look.f4C = 0;
        scene->velocity.y = fm3;
        scene->look.angle = cm2000;

        if (MsGetSummonerNum(arg680) == 0xFF) {
            s32 one = 1;
            msg.c.f00 = p12e0;
            msg.c.f04 = g_sym_0a78;
            msg.c.f08 = 1;
            msg.c.f0C = 0;
            fn_01b0c8f0(&msg);
        } else {
            s32 v = MsGetSummonerNum(g_sym_0680);
            msg.c.f00 = p12e0;
            msg.c.f04 = g_sym_0a78;
            msg.c.f08 = v;
            msg.c.f0C = 0;
            fn_01b0c8f0(&msg);
        }

        msg.c.f00 = g_sym_1380;
        msg.c.f04 = g_sym_0a78;
        msg.c.f08 = g_sym_0690;
        msg.c.f0C = 0;
        fn_01b0c8f0(&msg);
    }
}
