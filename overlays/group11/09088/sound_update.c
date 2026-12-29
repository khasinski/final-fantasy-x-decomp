#include "shared/target/target_list_scene.h"

s32 effect_sound_seq_update_2d(SoundSequence *seq)
{
    s32 running;

    if (seq->wait > 0) {
        seq->wait--;
    }
    if (seq->wait != 0) {
        return 0;
    }

    running = 1;
    do {
        s32 index = seq->index;
        SoundCommand *c;
        seq->index = index + 1;
        c = &seq->commands[index];
        switch (c->op) {
        default:
            effect_se_play_simple(seq->resource, c->arg);
            break;
        case 2: /* Stop on this command. */
            running = 0;
            seq->index = index;
            seq->flags |= 0x8000;
            break;
        case 1: /* Wait before reading the next command. */
            running = 0;
            seq->wait = c->arg;
            break;
        }
    } while (running != 0);

    return seq->flags >> 15;
}
