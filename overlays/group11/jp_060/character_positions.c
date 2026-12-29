#include "shared/ego/character/target_types.h"
#include "shared/ego/character/character_commands.h"

/* In this early script the character methods receive only an id or handle
 * and a destination. The optional bone number precedes the destination. */
typedef struct {
    EgoEarlyChr *slot;
    union {
        P5Vec *center;
        float *position;
        int bone;
    } arg;
    float *out;
} EgoEarlyPosArg;

void EgoChr_get_center_pos(register EgoEarlyPosArg *a)
{
    int result;

    MsGetChrCenterPos(a->slot->id, a->arg.center);
    result = 0;
}

void EgoChr_get_pos(register EgoEarlyPosArg *a)
{
    int result;

    Ch_GetPos(a->slot->handle, a->arg.position, &a->arg.position[1], &a->arg.position[2]);
    result = 0;
}

void EgoChr_get_bottom_pos(register EgoEarlyPosArg *a)
{
    int result;

    Ch_OptposGetBottom(a->slot->handle, a->arg.position);
    result = 0;
}

void EgoChr_get_optpos(register EgoEarlyPosArg *a)
{
    int result;

    Ch_OptposGet(a->slot->handle, a->arg.bone, a->out);
    result = 0;
}

void EgoChr_attach(register EgoEarlyChrArg *a)
{
    EgoNode *node = &a->slot->node;
    EgoNode *parent = a->parent;

    node->mark = 255;
    node->first = node->last = node;
    node->parent = parent;
    if (parent) {
        node->next = parent;
        node->prev = parent->last;
        parent->last->next = node;
        parent->last = node;
        parent->count++;
    }
    a->slot->id = a->id;
    a->slot->flags = a->flags;
    if (a->flags & 1) {
        a->slot->handle = AtelGetCharHandleFromBindPC(a->id);
    } else {
        a->slot->handle = MsGetChrHandle(a->id);
    }
    parent = 0;
}
