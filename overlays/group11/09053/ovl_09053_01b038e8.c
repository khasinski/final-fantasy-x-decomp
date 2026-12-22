#include "p8_effects.h"
/* Shared 09053-family helper (TU rank 23, 215 containers): sound/event sequence step. */
#include "p8_overlay.h"

extern int func_01B03840(void *, int, P8SoundSequence *, int);
extern void func_01B037B0(void *, int, int, int);
extern void func_01B037F8(void *, int, P8SoundSequence *, int);

int func_01B038E8(P8SoundSequence *seq)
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
        if (func_01B03840(seq->resource, cmd->arg1, seq, cmd->arg3) == 1) {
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
                func_01B037B0(seq->resource, cmd->arg1, cmd->arg2, cmd->arg3);
                break;
            case 2:
                effect_list_push_back(list, cmd);
            case 1:
                func_01B037F8(seq->resource, cmd->arg1, seq, cmd->arg3);
                break;
            case 3:
                seq->wait = cmd->arg1;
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
