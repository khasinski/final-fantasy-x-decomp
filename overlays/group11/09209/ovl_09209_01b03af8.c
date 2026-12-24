#include "common.h"

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x08];
    float vecD0[4];
} Sub720_09209_01b03af8;

typedef struct {
    u8 pad00[0x720];
    Sub720_09209_01b03af8 sub720;
    u8 pad800[0x5A78];
    float f6278;
} OvlState_09209_01b03af8;

extern u8 g_particle_mgr[];
extern OvlState_09209_01b03af8 *g_scene_work;

extern void diamond_dust_get_hand_pos(void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

void diamond_dust_snap_spark_start(void)
{
    OvlState_09209_01b03af8 *s = g_scene_work;
    Sub720_09209_01b03af8 *m = &s->sub720;
    float ang;

    particle_mgr_start(g_particle_mgr, m, 6, 0, 0, 0, 0.015f);
    diamond_dust_get_hand_pos(m->vecD0);
    m->fC0 = 0.7853982f;
    ang = s->f6278 + 0.7853982f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    m->fC4 = ang;
    m->vecD0[1] -= 0.5f;
}
