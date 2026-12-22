#include "common.h"
#include "ovl_resident.h"

typedef struct {
    s32 type;
    s32 arg1;
    s16 arg2;
    s16 arg3;
} Cmd6B30;

typedef struct {
    void *head;
    void *tail;
    void *cur;
    s32 count;
} List6B30;

typedef struct {
    u8 pad00[0x10];
    List6B30 list;
    s32 unk20;
    Cmd6B30 *cmds;
    s32 idx;
    s32 wait;
    u16 flags;
} Ctrl6B30;

extern void effect_se_play(s32, s32, s16, s16);
extern void effect_se_3d_play(s32, s32, Ctrl6B30 *, s16);
extern s32 effect_se_3d_move(s32, s32, Ctrl6B30 *, s16);
extern void effect_list_push_back(List6B30 *, Cmd6B30 *);
extern void effect_list_remove(List6B30 *, Cmd6B30 *);
extern void effect_list_iter_next(List6B30 *);
extern Cmd6B30 *effect_list_iter_get(List6B30 *);

s32 effect_sound_seq_update_gated(Ctrl6B30 *ctrl) {
    List6B30 *list;
    Cmd6B30 *node;
    s32 loop;
    u16 flags;
    s32 done;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (ctrl->wait > 0) {
        ctrl->wait--;
    }

    list = &ctrl->list;
    list->cur = list->head;
    while ((node = effect_list_iter_get(list)) != 0) {
        if (effect_se_3d_move(ctrl->unk20, node->arg1, ctrl, node->arg3) == 1) {
            effect_list_remove(list, node);
        }
        if (node == effect_list_iter_get(list)) {
            effect_list_iter_next(list);
        }
    }

    if (ctrl->wait == 0) {
        loop = 1;
        do {
            node = &ctrl->cmds[ctrl->idx++];
            switch (node->type) {
            case 0:
                effect_se_play(ctrl->unk20, node->arg1, node->arg2, node->arg3);
                break;
            case 2:
                effect_list_push_back(list, node);
            case 1:
                effect_se_3d_play(ctrl->unk20, node->arg1, ctrl, node->arg3);
                break;
            case 3:
                ctrl->wait = node->arg1;
                loop = 0;
                break;
            case 5:
                ctrl->idx--;
                ctrl->flags |= 0x8000;
                loop = 0;
                break;
            case 4:
                break;
            }
        } while (loop != 0);
    }

    flags = ctrl->flags;
    done = flags >> 15;
    if (done == 1 && list->count == 0) {
        ctrl->flags = flags | 0x4000;
    }
    return done;
}
