#include "character_overlay.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(EgoChrOvrInit *arg)
{
    EgoChrOvr *ovr = arg->ovr;

    EgoAttachNode(&ovr->node, arg->parent, &g_ego_chr_ovr_class);
    ovr->model = 0;
    ovr->source = (EgoNode *)arg->source;
    ovr->flags = CHR_OVR_LOAD_TEXTURE;
    ovr->transform = arg->transform;
    ovr->delay = 1;
    ovr->height = 20000.0f;
    ovr->blend = 0.0f;
    ovr->mode = 0;
    ego_chr_set_draw_en_effect((EgoChr *)ovr->source, 0);
}
