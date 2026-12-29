#include "sound_and_fade.h"
/* Shared 09053-family helper (TU rank 23, 215 containers): sound/event sequence step. */
#include "shared/particle/effect_particle_api.h"

extern int effect_se_3d_move(void *, int, P8SoundSequence *, int);
extern void effect_se_play(void *, int, int, int);
extern void effect_se_3d_play(void *, int, P8SoundSequence *, int);

int effect_sound_seq_update(P8SoundSequence *seq)
{
    P8SeqCmd *cmd;
    P8List *list;
    int cont;
    int ret;

    if (seq->wait > 0) {
        seq->wait--;
    }
    list = &seq->list;
    list->links.iter.cur = list->links.iter.head;
    while ((cmd = (P8SeqCmd *)effect_list_iter_get(list)) != 0) {
        if (effect_se_3d_move(seq->resource, cmd->value, seq, cmd->volumeScale) == 1) {
            effect_list_remove(list, cmd);
        }
        if (cmd == (P8SeqCmd *)effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }
    if (seq->wait == 0) {
        cont = 1;
        do {
            cmd = &seq->commands[seq->pc++];
            switch (cmd->type) {
            case 0:
                effect_se_play(seq->resource, cmd->value, cmd->pan, cmd->volumeScale);
                break;
            case 2:
                effect_list_push_back(list, cmd);
            case 1:
                effect_se_3d_play(seq->resource, cmd->value, seq, cmd->volumeScale);
                break;
            case 3:
                seq->wait = cmd->value;
                cont = 0;
                break;
            case 5:
                seq->pc--;
                seq->flags |= 0x8000;
                cont = 0;
                break;
            case 4:
                break;
            }
        } while (cont != 0);
    }
    ret = seq->flags >> 15;
    if (ret == 1 && list->count == 0) {
        seq->flags |= 0x4000;
    }
    return ret;
}
