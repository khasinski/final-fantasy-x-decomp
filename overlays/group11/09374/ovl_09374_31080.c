#include "externs.h"
typedef unsigned char u8;

extern void EgoTgts64_init_random(void *msg);
extern void boss_fire_burst_start(void *a0, int a1);

extern void *g_effect_id;
extern u8 g_target_burst_tasks[];
extern int g_target_group_count;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    u8 e;
    u8 pad[3];
} Msg31580;


void boss_fire_scene_task(void **arg) {
    u8 *ctx = (u8 *)arg[1];
    void *m0[6];
    void *m_end;

    *(float *)(ctx + 28) += 1.0f / 30.0f;
    *(float *)(ctx + 32) += 1.0f / 30.0f;
    *(int *)(ctx + 40) += 1;

    switch (*(unsigned int *)(ctx + 24)) {
    case 0:
        ((Msg31580 *)m0)->a = g_target_group;
        ((Msg31580 *)m0)->b = g_scene_root;
        ((Msg31580 *)m0)->c = g_effect_id;
        ((Msg31580 *)m0)->d = 0;
        ((Msg31580 *)m0)->e = 1;
        EgoTgts64_init_random(m0);
        *(unsigned int *)(ctx + 24) = 10;
        *(int *)(ctx + 44) = 0;
    case 10:
        *(int *)(ctx + 40) = 25;
        *(unsigned int *)(ctx + 24) += 1;
        *(int *)(ctx + 36) = 0;
    case 11:
        if (*(int *)(ctx + 40) < 26) {
            break;
        }
        boss_fire_burst_start(g_target_burst_tasks + *(int *)(ctx + 44) * 2848, *(int *)(ctx + 44));
        *(int *)(ctx + 44) += 1;
        *(int *)(ctx + 36) += 1;
        if (*(int *)(ctx + 36) >= g_target_group_count) {
            *(unsigned int *)(ctx + 24) = 10000;
        }
        *(int *)(ctx + 40) = 0;
        break;
    case 10000:
        m_end = arg[0];
        EgoListItm_unlink(&m_end);
        break;
    }
    *(int *)(ctx + 40) += 1;
}
