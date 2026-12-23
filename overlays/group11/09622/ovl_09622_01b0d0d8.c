#include "ego_chr_ovr.h"
#include "ovl_resident.h"
#include "p6_attach.h"

/* Arguments of EgoChrOvr_init, see ego_chr_ovr_init. */
typedef struct {
    EgoChrOvr *overlay;
    EgoNode *parent;
    EgoChr *source;
    EgoStdMat *transform;
    Oef2Texture *texture;
} ChrOvrInit;

extern EgoClass D_01B0A770; /* EgoChrOvr */

void EgoChrOvr_init(ChrOvrInit *arg)
{
    EgoChrOvr *overlay = arg->overlay;

    EgoAttachNode(&overlay->node, arg->parent, &D_01B0A770);
    sceVu0UnitMatrix(overlay->matrix);
    overlay->texture = arg->texture;
    overlay->flags = 2;
    overlay->source = arg->source;
    overlay->transform = arg->transform;
    overlay->delay = 1;
    overlay->color = 0x80808080;
    overlay->unk7C = 20000.0f;
    overlay->model = 0;
    overlay->unk80 = 0.0f;
    overlay->offsetU = 0;
    overlay->offsetV = 0;
    overlay->texMode = 0;
}
