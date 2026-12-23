#include "chr_ovr.h"
#include "p6_attach.h"

extern EgoClass D_01B02E00; /* EgoChrOvr */

void EgoChrOvr_init(EgoChrOvrInit *arg)
{
    EgoChrOvr *ovr = arg->ovr;

    EgoAttachNode(&ovr->node, arg->parent, &D_01B02E00);
    ovr->model = 0;
    ovr->source = arg->source;
    ovr->flags = CHR_OVR_LOAD_TEXTURE;
    ovr->transform = arg->transform;
    ovr->delay = 1;
    ovr->height = 20000.0f;
    ovr->blend = 0.0f;
    ovr->mode = 0;
    ego_chr_set_draw_en_effect(ovr->source, 0);
}
