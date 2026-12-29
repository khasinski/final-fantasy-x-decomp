#include "ffx/oef2.h"
#include "shared/target/target_list_scene.h"

struct PtrHolder8;
int op_oef2_sep_number_get(struct PtrHolder8 *h);
void SndSepPlaySimple(int);

void effect_se_play_simple(void *res, int index)
{
    SndSepPlaySimple(op_oef2_sep_number_get(op_oef2_a_get(res, OEF2_TABLE_SOUNDS, index)));
}

void effect_sound_seq_init_2d(SoundSequence *p, void *resource, SoundCommand *commands)
{
    p->resource = resource;
    p->commands = commands;
    p->index = 0;
    p->wait = 0;
    p->flags = 0;
}
