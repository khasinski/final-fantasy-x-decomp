#include "energy_ray.h"
#include "ffx/model_work.h"

extern EgoClass g_ego_lzr_mv_class; /* EgoLzrMv */

typedef struct {
    EgoLzrMv *object;
    EgoNode *parent;
    void *points;
    u16 capacity;
    u16 stride;
    void *root;
    void *tip;
    EgoChr *character;
    MdcHdr *collision;
} EnergyRayEmitterInit;

void EgoLzrMv_init_with_mdc(EnergyRayEmitterInit *message)
{
    EgoLzrMv *trail = message->object;
    EgoNode *n = &trail->node;
    EgoNode *p = message->parent;
    u32 id;

    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count++;
    }

    {
        u16 capacity = message->capacity;
        u16 one = 1;
        EgoLzrMv *owner = message->object;
        register void *transform __asm__("$3") = message->root; /* DEBT(REG): Keep both transform addresses in v1 during ring setup. */
        owner->max = capacity;
        {
            void *points = message->points;
            u16 stride;
            EgoChr *character;
            stride = message->stride;
            trail->root = transform;
            character = message->character;
            __asm__("" :  : "r"(stride), "r"(transform), "r"(points), "r"(character)); /* DEBT(ORDER): Load the buffer, stride and character before storing the ring fields. */
            owner->buf = points;
            owner->stride = stride;
            owner->tail = 0;
            owner->count = 0;
            owner->head = 0;
            {
                int characterId;
                transform = message->tip;
                characterId = character->id;
                trail->elapsedSquared = 0.0f;
                trail->tail = 0;
                trail->count = 0;
                trail->sampleCount = 0;
                trail->elapsed = 0.0f;
                trail->tip = transform;
                trail->recording = one;
                trail->character = character;
                id = MsGetChrModelID(characterId);
            }
        }
    }
    trail->mode = id;
    trail->collision = message->collision;

    switch (id) {
    case 0x1071:
    case 0x1088:
    case 0x1089:
    case 0x108C:
        op_mdc_all_make_delhide(trail->collision, trail->character->chr, 0, 0);
        break;
    default:
        trail->collision = 0;
        break;
    }

    message->object->node.klass = &g_ego_lzr_mv_class;
}
