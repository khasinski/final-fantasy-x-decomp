#include "character_overlay.h"
#include "shared/battle/resident_api.h"

extern EgoClass g_ego_chr_ovr_class; /* EgoChrOvr */

void EgoChrOvr_init(CharacterInit *arg)
{
    CharacterDraw *draw = arg->draw;

    EgoAttachNode(&draw->node, arg->parent, &g_ego_chr_ovr_class);
    sceVu0UnitMatrix(draw->matrix);
    draw->source = (EgoNode *)arg->source;
    draw->texture = arg->texture;
    draw->flags = 2;
    draw->transform = arg->transform;
    draw->light = arg->light;
    draw->model = 0;
    draw->color = 0x80808080;
    draw->baseLevel = 0x80;
    draw->lightLevel = 0;
    draw->fogBlendHeight = 0.0f;
    draw->delay = 1;
    draw->fogEdgeY = 20000.0f;
    draw->mode = 0;
    ego_chr_set_draw_en_effect((EgoChr *)draw->source, 0);
    Ch_SetCalcNorm(((EgoChr *)draw->source)->chr, 1);
}
