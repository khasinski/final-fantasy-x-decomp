#include "scene.h"

extern void *g_effect_oef2;
extern u8 g_root_mat[];
extern u8 g_scene_root[];

extern void EgoVec_init(void *);
extern void EgoChr_get_ground_pos_thunk(void *);
extern void EgoSe_init(void *);
extern void EgoSe_start_thunk(void *);
extern void EgoListItm_unlink(EgoListItm **);

void double_reaper_hit_burst_task(EgoTaskCall *call)
{
    DoubleReaperHitBurst *st = call->context;
    union {
        void *w[2];
        struct {
            void *p0;
            int w1;
        } c228;
        struct {
            void *pad[4];
            struct {
                void *p0;
                void *p1;
                void *p2;
                void *p3;
                void *w4;
                int w5;
            } c260;
        } s;
    } u;
    EgoListItm *link;

    if (st->state == 0) {
        if (st->chr->flags & 0x400) {
            u.w[0] = &st->pos;
            u.w[1] = g_scene_root;
            EgoVec_init(u.w);

            u.w[0] = st->chr;
            u.w[1] = &st->pos.v;
            EgoChr_get_ground_pos_thunk(u.w);

            {
                void *c5c8 = g_effect_oef2;
                u8 *d780 = g_root_mat;
                __typeof__(u.s.c260) *p = &u.s.c260;
                int one = 1;
                p->p1 = g_scene_root;
                p->p2 = d780;
                u.s.c260.p3 = &st->pos;
                u.s.c260.w4 = c5c8;
                p->w5 = one;
                u.s.c260.p0 = &st->se;
                EgoSe_init(p);
            }

            {
                int q = st->se.w28 / st->w30;
                u.c228.p0 = &st->se;
                st->se.w28 = q;
            }
            u.c228.w1 = 0;
            EgoSe_start_thunk(&u.c228);

            link = &call->task->link;
            EgoListItm_unlink(&link);
        }
    }
    st->timer++;
}
