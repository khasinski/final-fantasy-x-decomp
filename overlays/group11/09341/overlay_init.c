#include "shared/ego/draw/smoke_character_overlay.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(EgoChrOvrInit *args)
{
    EgoChrOvr *overlay = args->overlay;

    EgoAttachNode(&overlay->node, args->parent, &g_ego_chr_ovr_class);
    {
        EgoChr *chr = args->chr;
        EgoStdMat *transform = args->transform;
        overlay->flags = EGO_CHR_OVR_LOAD_TEXTURE;
        overlay->chr = chr;
        overlay->transform = transform;
        overlay->countdown = 1800;
        overlay->fogEdgeY = 20000.0f;
        overlay->mdc = 0;
        overlay->fogBlendHeight = 0.0f;
        overlay->texMode = 0;
    }
}
