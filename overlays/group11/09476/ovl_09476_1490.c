#include "wakizashi.h"

extern void wakizashi_track_sword_bone(P8PObj *);
extern u8 g_particle_mgr[];

extern void *particle_mgr_start(void *, void *, int, int, float, int, int);

void wakizashi_sword_glint_start(void)
{
    WakizashiScene *scene = g_scene;

    particle_mgr_start(g_particle_mgr, &scene->swordGlint, 0, 0, 0.01f, 0, 0);
    scene->swordGlint.rot.v.y = scene->casterYaw;
    scene->swordGlint.on_tick = wakizashi_track_sword_bone;
}
