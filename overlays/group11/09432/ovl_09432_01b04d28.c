#include "common.h"

#include "../../types/Ovl09432Ctx.h"

#include "../../types/OvlSub2D0.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int timer1C;
    int cnt20;
    void *p24;
    u8 pad28[0xA8];
    OvlSub2D0 sub[12];
} Ovl09432A;

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int timer1C;
    void *p20;
} Ovl09432B;

extern u8 g_task_tag;

extern void ego_spark_shower_task(void *);
extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);

void ego_spark_shower_start(Ovl09432A *a0, void *a1) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg;
    int i;

    arg.p00 = a0;
    arg.p04 = ego_spark_shower_task;
    arg.p08 = a0;
    EgoTask_init(&arg);

    arg.p00 = &g_task_tag;
    arg.p04 = a0;
    EgoTaskTag_push_back(&arg);

    for (i = 11; i >= 0; i--) {
        a0->sub[i].state18 = 20000;
    }
    a0->p24 = a1;
    a0->cnt20 = 0;
    a0->timer1C = 0;
    a0->state18 = 0;
}

void ego_actor_motion_wait_task(Ovl09432Ctx *a0) {
    struct {
        void *p00;
        int res;
        int pad08;
        int pad0C;
    } arg0;
    struct {
        void *p00;
        int p04;
        int pad08;
        int pad0C;
    } arg10;
    void *tmp20;
    void *tmp24;
    Ovl09432B *s = a0->p04;

    switch (s->state18) {
    case 0:
        arg0.p00 = s->p20;
        EgoChr_check_motion_thunk(&arg0);
        if (arg0.res != 0) {
            void **q = (void **)&arg10;
            arg10.p00 = s->p20;
            q[1] = (void *)0x108E101B;
            EgoChr_play_motion_thunk(q);
            s->timer1C = 240;
            s->state18 = 10;
        }
        break;
    case 10:
        if (s->timer1C == 0) {
            tmp20 = a0->p00;
            EgoListItm_unlink(&tmp20);
            tmp24 = a0->p00;
            EgoTask_free(&tmp24);
            s->state18 = 20000;
        }
        break;
    }
    s->timer1C--;
}

void ego_actor_motion_start(Ovl09432B *a0, void *a1) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg;

    arg.p00 = a0;
    arg.p04 = ego_actor_motion_wait_task;
    arg.p08 = a0;
    EgoTask_init(&arg);

    arg.p00 = &g_task_tag;
    arg.p04 = a0;
    EgoTaskTag_push_back(&arg);

    arg.p00 = a1;
    arg.p04 = (void *)0x108E101A;
    EgoChr_play_motion_thunk(&arg);

    a0->p20 = a1;
    a0->state18 = 0;
}
