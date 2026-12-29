#include "shared/ego/character/power_character_overlay.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/attach.h"

/* Arguments of EgoChrOvr_init, see ego_chr_ovr_init. */
typedef struct {
    EgoChrOvr *overlay;
    EgoNode *parent;
    EgoChr *source;
    EgoStdMat *transform;
    Oef2Texture *texture;
} ChrOvrInit;

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(ChrOvrInit *arg)
{
    EgoChrOvr *overlay = arg->overlay;

    EgoAttachNode(&overlay->node, arg->parent, &g_ego_chr_ovr_class);
    sceVu0UnitMatrix(overlay->matrix);
    overlay->texture = arg->texture;
    overlay->flags = 2;
    overlay->source = arg->source;
    overlay->transform = arg->transform;
    overlay->delay = 1;
    overlay->color = 0x80808080;
    overlay->fogEdgeY = 20000.0f;
    overlay->model = 0;
    overlay->fogBlendHeight = 0.0f;
    overlay->offsetU = 0;
    overlay->offsetV = 0;
    overlay->texMode = 0;
}
