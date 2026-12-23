#include "model_node.h"

void EgoChrOvr_restore_chr(CharacterDraw **arg)
{
    CharacterDraw *n = *arg;
    CharacterMessage message;

    message.source = n->source;
    message.restore = 1;
    func_01B06FE0(&message);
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
