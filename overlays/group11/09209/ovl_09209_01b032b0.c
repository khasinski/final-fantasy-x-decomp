#include "vu0.h"
#include "p8_types.h"

#include "../../types/Vec4Q.h"

typedef struct {
    P8PObj items[8];
    u8 pad980[0x60];
    Vec4Q vec9E0;
    Vec4Q vec9F0;
    u8 padA00[0x5878];
    float f6278;
    u8 pad627C[0x30];
    int idx62AC;
} Ovl09209State_01b032b0;

extern u8 g_particle_mgr[];
extern Ovl09209State_01b032b0 *g_scene_work;

extern void diamond_dust_get_hand_pos(void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_ice_block_start(void)
{
    Ovl09209State_01b032b0 *s = g_scene_work;
    P8PObj *it = &s->items[s->idx62AC];

    particle_mgr_start(g_particle_mgr, it, s->idx62AC, 0, 0, 0, 0.18f);
    copy_vec(&it->trans.f, &s->vec9F0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = 90.0f;
    it->trans.f[1] -= 1.0f;
}

void diamond_dust_shiva_aura_start(void)
{
    P8PObj *it = &g_scene_work->items[1];
    Ovl09209State_01b032b0 *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 1, 0, 0, 0, 0.13f);
    copy_vec(&s->items[1].trans.f, &s->vec9E0);
    it->rot.v.y = s->f6278;
    it->offset.v.z = -5.0f;
    it->trans.f[1] -= 0.5f;
}

void diamond_dust_track_hand_pos(P8PObj *it)
{
    diamond_dust_get_hand_pos(&it->trans.f);
}
