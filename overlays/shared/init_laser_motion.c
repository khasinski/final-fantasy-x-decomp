#include "shared/particle/beam/energy_ray_scene.h"
#include "shared/ego/node/attach.h"
#include "ffx/model_work.h"

extern EgoClass g_ego_lzr_mv_class; /* EgoLzrMv */

typedef struct {
    EgoLzrMv *object;
    EgoNode *parent;
    uptr points;
    u16 capacity;
    u16 stride;
    EgoStdMat *root;
    EgoStdMat *tip;
    EgoChr *character;
    MdcHdr *collision;
} EnergyRayEmitterInit;

void EgoLzrMv_init_with_mdc(EnergyRayEmitterInit *message)
{
    EgoLzrMv *trail = message->object;
    u32 id;

    EgoLinkChild(&trail->node, message->parent);

    message->object->max = message->capacity;
    message->object->buf = message->points;
    message->object->stride = message->stride;
    message->object->tail = 0;
    message->object->count = 0;
    message->object->head = 0;

    trail->root = message->root;
    trail->tip = message->tip;
    trail->elapsedSquared = 0.0f;
    trail->tail = 0;
    trail->count = 0;
    trail->sampleCount = 0;
    trail->elapsed = 0.0f;
    trail->recording = 1;
    trail->character = message->character;
    id = MsGetChrModelID(trail->character->id);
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
