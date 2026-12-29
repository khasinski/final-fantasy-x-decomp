#include "character_overlay.h"

void EgoChrOvr_restore_chr(CharacterDraw **arg)
{
    CharacterDraw *n = *arg;

    ego_chr_set_draw_en_effect((EgoChr *)n->source, 1);
    n->flags |= RESTORE_CHARACTER;
}

void EgoChrOvr_set_fade_params(void *arg)
{
    struct {
        CharacterDraw *n;
        float a;
        float b;
        float c;
        float d;
    } *p = arg;
    CharacterDraw *n = p->n;

    n->f88 = p->a;
    n->flags |= 4;
    n->f84 = p->b;
    n->f8C = p->c;
    n->f90 = p->d;
}
