#include "ego_ovr_mat.h"
#include "shared/battle/resident_api.h"

void EgoOvrMat_start_lerp(EgoOvrMatFade *a)
{
    EgoOvrMat *n = a->obj;
    n->fading = 1;
    n->fadeFrame = 0;
    n->alphaDelta = a->alpha - n->alpha;
    n->alphaFrom = n->alpha;
    n->fadeFrames = a->frames;
}
