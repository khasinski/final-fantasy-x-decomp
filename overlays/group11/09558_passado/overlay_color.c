#include "character_overlay.h"

void EgoChrOvr_set_color_cfg(void *arg)
{
    struct {
        CharacterDraw *n;
        struct {
            u16 h00;
            u16 h02;
            u32 w04;
            u8 b08;
        } *src;
    } *p = arg;
    CharacterDraw *n = p->n;

    n->hA0 = p->src->h00;
    n->w9C = p->src->w04;
    n->hA2 = p->src->h02;
    n->bAC = p->src->b08;
}
