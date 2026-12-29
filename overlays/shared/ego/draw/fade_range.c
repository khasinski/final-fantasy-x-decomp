#include "smoke_character_overlay.h"

void EgoChrOvr_set_fade_range(EgoChrOvrFadeRange *msg)
{
    EgoChrOvr *v1 = msg->overlay;

    v1->fogBlendHeight = msg->fogBlendHeight;
    v1->flags |= EGO_CHR_OVR_FOG_MOVES;
    v1->fogEdgeY = msg->fogEdgeY;
    v1->fogEdgeYGoal = msg->fogEdgeYGoal;
    v1->fogEdgeYStep = msg->fogEdgeYStep;
}
