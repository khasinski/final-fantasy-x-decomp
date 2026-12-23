#include "model_node.h"

typedef struct {
    CharacterDraw *obj;
    int mode;
    int *pair;
} Arg5D38_09558;

void EgoChrOvr_set_mode(Arg5D38_09558 *a0)
{
    CharacterDraw *o = a0->obj;
    int mode = a0->mode;

    o->flags &= ~2;
    switch (mode) {
    case 0:
        o->flags |= 2;
        break;
    case 2:
        o->flags |= 2;
    case 1:
        o->pair[0] = a0->pair[0];
        o->pair[1] = a0->pair[1];
        break;
    }
    o->mode = a0->mode;
}
