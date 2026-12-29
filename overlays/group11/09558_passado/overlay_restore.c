#include "character_overlay.h"

void EgoChrOvr_restore_chr(CharacterDraw **arg)
{
    CharacterDraw *draw = *arg;

    ego_chr_set_draw_en_effect((EgoChr *)draw->source, 1);
    draw->flags |= RESTORE_CHARACTER;
}

void EgoChrOvr_set_fade_params(void *arg)
{
    struct {
        CharacterDraw *draw;
        float fogBlendHeight;
        float fogEdgeY;
        float fogEdgeYGoal;
        float fogEdgeYStep;
    } *args = arg;
    CharacterDraw *draw = args->draw;

    draw->fogBlendHeight = args->fogBlendHeight;
    draw->flags |= 4;
    draw->fogEdgeY = args->fogEdgeY;
    draw->fogEdgeYGoal = args->fogEdgeYGoal;
    draw->fogEdgeYStep = args->fogEdgeYStep;
}
