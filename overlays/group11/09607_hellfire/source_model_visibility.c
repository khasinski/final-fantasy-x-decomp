#include "shared/particle/model_particle_scene.h"

extern ParticleScene9607 *g_scene_work;

void dark_hellfire_source_model_hide(void)
{
    g_scene_work->sourceModel.flags |= 1;
}

void dark_hellfire_source_model_show(void)
{
    g_scene_work->sourceModel.flags &= ~1;
}
