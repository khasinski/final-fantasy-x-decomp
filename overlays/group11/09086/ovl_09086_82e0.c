#include "common.h"

extern u8 g_ego_chrs[];
extern void EgoChr_set_clip_thunk(void *);
extern void EgoChr_restore_thunk(void *);

int anima_summon_event_cleanup(void)
{
    struct {
        void *p;
        int n;
    } m0;
    void *m1;
    void *m2;

    m0.p = g_ego_chrs;
    m0.n = 1;
    EgoChr_set_clip_thunk(&m0);
    m1 = g_ego_chrs;
    EgoChr_restore_thunk(&m1);
    m2 = g_ego_chrs + 0xA0;
    EgoChr_restore_thunk(&m2);
    return 0;
}
