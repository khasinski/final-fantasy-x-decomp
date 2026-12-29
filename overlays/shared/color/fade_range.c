#include "shared/draw/overlay/smoke_character_overlay.h"

void EgoChrOvr_set_fade_range(EgoChrOvrFadeRange *a)
{
    EgoChrOvr *v1 = a->overlay;

    v1->fogBlendHeight = a->fogBlendHeight;
    v1->flags |= EGO_CHR_OVR_FOG_MOVES;
    v1->fogEdgeY = a->fogEdgeY;
    v1->fogEdgeYGoal = a->fogEdgeYGoal;
    v1->fogEdgeYStep = a->fogEdgeYStep;
}
