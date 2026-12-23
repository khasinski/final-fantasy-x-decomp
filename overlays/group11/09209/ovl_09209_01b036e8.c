#include "vu0.h"
#include "p8_types.h"

typedef struct {
    float f[4];
} Vec4Q_09209;

typedef struct {
    P8PObj items[8];
    u8 pad980[0x70];
    Vec4Q_09209 vec9F0;
    u8 padA00[0x5878];
    float f6278;
} Ovl09209State_01b036e8;

extern u8 g_particle_mgr[];
extern Ovl09209State_01b036e8 *g_scene_work;

extern void particle_mgr_start(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_ice_mist_start(void)
{
    P8PObj *it = &g_scene_work->items[4];
    Ovl09209State_01b036e8 *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 4, 0, 0, 0, 0.12f);
    copy_vec(&s->items[4].trans.f, &s->vec9F0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = 95.0f;
    it->trans.f[1] -= 1.0f;
}
