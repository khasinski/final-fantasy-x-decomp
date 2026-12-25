#include "scene.h"
#include "vu0.h"
#include "p8_api.h"

extern u8 g_particle_mgr[];
extern DiamondDustScene *g_scene_work;


static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

void diamond_dust_ice_block_start(void)
{
    DiamondDustScene *s = g_scene_work;
    FadeActor *it = &s->particles[s->iceBlockParticle];

    particle_mgr_start(g_particle_mgr, it, s->iceBlockParticle, 0.18f, 0, 0, 0);
    copy_vec(it->position, s->focusPos);
    it->rotation[1] = s->casterYaw;
    it->offset[2] = 90.0f;
    it->position[1] -= 1.0f;
}

void diamond_dust_shiva_aura_start(void)
{
    FadeActor *it = &g_scene_work->particles[1];
    DiamondDustScene *s = g_scene_work;

    particle_mgr_start(g_particle_mgr, it, 1, 0.13f, 0, 0, 0);
    copy_vec(s->particles[1].position, s->casterStartPos);
    it->rotation[1] = s->casterYaw;
    it->offset[2] = -5.0f;
    it->position[1] -= 0.5f;
}

void diamond_dust_track_hand_pos(P8PObj *it)
{
    diamond_dust_get_hand_pos(&it->trans.f);
}
