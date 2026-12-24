#include "common.h"

#include "../../types/Ovl09432Ctx.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state18;
    int timer1C;
    void *p20;
} OvlSmall;

extern void EgoChr_check_motion_thunk(void *);
extern void EgoChr_play_motion_thunk(void *);

void ego_death_boss_motion_task(Ovl09432Ctx *a0) {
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
    OvlSmall *s = a0->p04;

    switch (s->state18) {
    case 0:
        arg0.p00 = s->p20;
        EgoChr_check_motion_thunk(&arg0);
        if (arg0.res != 0) {
            void **q = (void **)&arg10;
            q[0] = s->p20;
            q[1] = (void *)0x4B;
            EgoChr_play_motion_thunk(q);
            s->state18++;
        }
        break;
    case 1:
        break;
    case 10000:
        tmp20 = a0->p00;
        EgoListItm_unlink(&tmp20);
        tmp24 = a0->p00;
        func_01B11980(&tmp24);
        s->state18 = 20000;
        break;
    }
    s->timer1C--;
}

void ego_death_boss_motion_start(OvlSmall *a0, void *a1) {
    struct {
        void *p00;
        void *p04;
        void *p08;
    } arg;

    arg.p00 = a0;
    arg.p04 = ego_death_boss_motion_task;
    arg.p08 = a0;
    EgoTask_init(&arg);

    arg.p00 = &g_task_tag;
    arg.p04 = a0;
    EgoTaskTag_push_back(&arg);

    arg.p00 = a1;
    arg.p04 = (void *)0x4A;
    EgoChr_play_motion_thunk(&arg);

    a0->p20 = a1;
    a0->state18 = 0;
}
