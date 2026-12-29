#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;
extern u8 g_particle_mgr[];
extern void diamond_dust_track_hand_pos(P8PObj *);

void diamond_dust_hand_charge_start(void)
{
    DiamondDustScene *s = g_scene_work;
    FadeActor *obj = &s->particles[2];
    FadeActor *cur;
    BlurTrack *p;

    particle_mgr_start(g_particle_mgr, obj, 2, 0.11f, 0, 0, 0);
    {
        P8PObjFn fn = diamond_dust_track_hand_pos;
        s32 v80 = 0x50;
        s32 v20 = 0x14;
        cur = &s->particles[s->iceBlockParticle];
        obj->on_tick = fn;
        obj->rotation[1] = s->casterYaw;
        p = &s->handChargeBlur;
        p->onFinish = 0;
        p->start = v80;
        p->end = v20;
        p->delay = 0;
        cur->flags |= 1;
        effect_screen_blur_start(p, 0x3C);
    }
}
