#include "shared/sound/sound_and_fade.h"
#include "shared/battle/resident_api.h"


extern void effect_se_play(void *, s32, s16, s16);
extern void effect_se_3d_play(void *, s32, P8SoundSequence *, s16);
extern s32 effect_se_3d_move(void *, s32, P8SoundSequence *, s16);
extern int effect_list_push_back(P8List *, P8SeqCmd *);
extern int effect_list_remove(P8List *, P8SeqCmd *);
extern void effect_list_iter_next(P8List *);
extern P8SeqCmd *effect_list_iter_get(P8List *);

s32 effect_sound_seq_update_gated(P8SoundSequence *sequence) {
    P8List *list;
    P8SeqCmd *node;
    s32 loop;
    u16 flags;
    s32 done;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (sequence->wait > 0) {
        sequence->wait--;
    }

    list = &sequence->list;
    list->links.iter.cur = list->links.iter.head;
    while ((node = effect_list_iter_get(list)) != 0) {
        if (effect_se_3d_move(sequence->resource, node->value, sequence, node->volumeScale) == 1) {
            effect_list_remove(list, node);
        }
        if (node == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }

    if (sequence->wait == 0) {
        loop = 1;
        do {
            node = &sequence->commands[sequence->pc++];
            switch (node->type) {
            case 0:
                effect_se_play(sequence->resource, node->value, node->pan, node->volumeScale);
                break;
            case 2:
                effect_list_push_back(list, node);
            case 1:
                effect_se_3d_play(sequence->resource, node->value, sequence, node->volumeScale);
                break;
            case 3:
                sequence->wait = node->value;
                loop = 0;
                break;
            case 5:
                sequence->pc--;
                sequence->flags |= 0x8000;
                loop = 0;
                break;
            case 4:
                break;
            }
        } while (loop != 0);
    }

    flags = sequence->flags;
    done = flags >> 15;
    if (done == 1 && list->count == 0) {
        sequence->flags = flags | 0x4000;
    }
    return done;
}
