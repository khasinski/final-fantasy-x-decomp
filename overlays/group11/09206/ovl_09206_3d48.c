#include "three_pass_mesh_state.h"
#include "vu0.h"
#include "ovl_resident.h"

extern P8PppMgr g_particle_mgr;
extern MeshEffect09206 *g_scene_work;
extern P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_fade_gray_start(P8Fade *, int, int, float, float);

void shiva_summon_fade_blur_in(void)
{
    MeshEffect09206 *w = g_scene_work;
    BlurTrack *p;

    effect_screen_fade_gray_start(&w->fades[0], 0x1E, 0, 1.0f, 0.5f);
    p = &w->blur;
    p->start = 0x64;
    p->onFinish = 0;
    p->end = 0;
    p->delay = 0;
    effect_screen_blur_start(p, 0x96);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x8000);
}

void shiva_summon_summoner_aura_start(void)
{
    MeshEffect09206 *w = g_scene_work;
    P8PObj *s = &w->objects[1];

    particle_mgr_start(&g_particle_mgr, s, 1, 0.150000006f, 0, 0, 0);
    MMI_COPY_VEC_A3(&s->trans, &w->poses[0].position);
    s->rot.v.y = w->heading;
    s->trans.v.y -= 0.5f;
}
