#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

typedef struct MeshData20968 MeshData20968;

typedef struct {
    EgoNode node;
    EgoStdMat *transform;
    MeshData20968 *mesh;
    u32 color;
} Node20968;

typedef struct {
    Node20968 *node;
    EgoNode *parent;
    EgoStdMat *transform;
    MeshData20968 *mesh;
} Arg20968;

extern EgoClass g_ego_omd_class; /* EgoOmd */

void EgoOmd_init(Arg20968 *arg)
{
    Node20968 *node = arg->node;
    EgoLinkChild(&node->node, arg->parent);
    node->transform = arg->transform;
    node->mesh = arg->mesh;
    node->color = 0x80808080;
    arg->node->node.klass = &g_ego_omd_class;
}
