#include "model_particle_scene.h"

extern ParticleScene9607 *D_01B0BC98;

void dark_hellfire_source_model_hide(void)
{
    D_01B0BC98->sourceModel.flags |= 1;
}

void dark_hellfire_source_model_show(void)
{
    D_01B0BC98->sourceModel.flags &= ~1;
}
