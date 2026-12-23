#include "ego.h"

typedef struct {
    u8 pad00[0x94];
    u16 h94;
} Sub34;

typedef struct {
    EgoTask task;
    int state;
    u8 pad1C[0x10];
    int timer;
    int w30;
    Sub34 *p34;
    u8 sub38[0x28];
    int w60;
    u8 pad64[0x0C];
    u8 sub70[0x20];
    u8 sub90[1];
} State3150;

typedef struct {
    void *p0;
    void *p1;
    void *p2;
    void *p3;
    int w4;
    int w5;
} MsgC260;

typedef struct {
    void *p0;
    int w1;
} MsgC228;

extern int g_effect_oef2;
extern u8 g_root_mat[];
extern u8 g_scene_root[];

extern void EgoVec_init(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoListItm_unlink(EgoListItm **);

void double_reaper_hit_burst_task(EgoTaskCall *call)
{
    State3150 *st = call->context;
    union {
        void *w[2];
        MsgC228 c228;
        struct {
            void *pad[4];
            MsgC260 c260;
        } s;
    } u;
    EgoListItm *link;

    if (st->state == 0) {
        if (st->p34->h94 & 0x400) {
            u.w[0] = st->sub70;
            u.w[1] = g_scene_root;
            EgoVec_init(u.w);

            u.w[0] = st->p34;
            u.w[1] = st->sub90;
            EgoChr_get_ground_pos_thunk(u.w);

            {
                int c5c8 = g_effect_oef2;
                u8 *d780 = g_root_mat;
                MsgC260 *p = &u.s.c260;
                int one = 1;
                p->p1 = g_scene_root;
                p->p2 = d780;
                u.s.c260.p3 = st->sub70;
                u.s.c260.w4 = c5c8;
                p->w5 = one;
                u.s.c260.p0 = st->sub38;
                EgoSe_init(p);
            }

            {
                int q = st->w60 / st->w30;
                u.c228.p0 = st->sub38;
                st->w60 = q;
            }
            u.c228.w1 = 0;
            EgoSe_start_thunk(&u.c228);

            link = &call->task->link;
            EgoListItm_unlink(&link);
        }
    }
    st->timer++;
}
