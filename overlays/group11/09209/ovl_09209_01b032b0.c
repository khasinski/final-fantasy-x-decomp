#include "scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;

extern void diamond_dust_get_hand_pos(void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_ice_block_start(void)
{
    DiamondDustScene *s = g_scene_work;
    P8PObj *it = &s->particles[s->iceBlockParticle];

    particle_mgr_start(g_particle_mgr, it, s->iceBlockParticle, 0, 0, 0, 0.18f);
    copy_vec(&it->trans.f, s->focusPos);
    it->rot.v.y = s->casterYaw;
    it->offset.v.z = 90.0f;
    it->trans.f[1] -= 1.0f;
}

void diamond_dust_shiva_aura_start(void)
{
    P8PObj *it = &g_scene_work->particles[1];
    DiamondDustScene *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 1, 0, 0, 0, 0.13f);
    copy_vec(&s->particles[1].trans.f, s->casterStartPos);
    it->rot.v.y = s->casterYaw;
    it->offset.v.z = -5.0f;
    it->trans.f[1] -= 0.5f;
}

void diamond_dust_track_hand_pos(P8PObj *it)
{
    diamond_dust_get_hand_pos(&it->trans.f);
}
