#include "ffx/oef2.h"
#include "scene.h"

struct PtrHolder8;
int op_oef2_sep_number_get(struct PtrHolder8 *h);
void SndSepPlaySimple(int);

void func_01B01AD8(void *res, int index)
{
    SndSepPlaySimple(op_oef2_sep_number_get(op_oef2_a_get(res, 6, index)));
}

void func_01B01B08(SoundSequence *p, void *resource, SoundCommand *commands)
{
    p->resource = resource;
    p->commands = commands;
    p->index = 0;
    p->wait = 0;
    p->flags = 0;
}
