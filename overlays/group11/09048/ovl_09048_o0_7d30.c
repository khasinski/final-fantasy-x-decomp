/* Shared P6 -O0 helper: position node init (hash 6c451b, 140B). */
#include "ego_chr_pos2.h"

extern void EgoNode_attach(void *);

void EgoChrPos2_init_base(register EgoChrPos2Init *arg)
{
    EgoNode_attach(arg);
    arg->obj->base.v.w = 1.0f;
    arg->obj->chr = arg->chr;
    arg->obj->mode = 1;
    arg->obj->bone = 6;
    arg->obj->offX = 0.0f;
    arg->obj->offY = 0.0f;
    arg->obj->offZ = 0.0f;
}
