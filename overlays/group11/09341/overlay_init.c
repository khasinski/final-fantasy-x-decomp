#include "shared/draw/overlay/smoke_character_overlay.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(EgoChrOvrInit *a)
{
    EgoChrOvr *a2 = a->overlay;

    EgoAttachNode(&a2->node, a->parent, &g_ego_chr_ovr_class);
    {
        EgoChr *p08 = a->chr;
        EgoStdMat *p0C = a->transform;
        a2->flags = EGO_CHR_OVR_LOAD_TEXTURE;
        a2->chr = p08;
        a2->transform = p0C;
        a2->countdown = 1800;
        a2->fogEdgeY = 20000.0f;
        a2->mdc = 0;
        a2->fogBlendHeight = 0.0f;
        a2->texMode = 0;
    }
}
