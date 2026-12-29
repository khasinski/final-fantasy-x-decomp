#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/attach.h"

typedef struct OmdH OmdH;

typedef struct {
    EgoNode node;
    EgoStdMat *transform;
    OmdH *mesh;
    u32 color;
} EgoOmdNode;

typedef struct {
    EgoOmdNode *node;
    EgoNode *parent;
    EgoStdMat *transform;
    OmdH *mesh;
} EgoOmdInit;

extern EgoClass g_ego_omd_class; /* EgoOmd */

void EgoOmd_init(EgoOmdInit *arg)
{
    EgoOmdNode *node = arg->node;
    EgoLinkChild(&node->node, arg->parent);
    node->transform = arg->transform;
    node->mesh = arg->mesh;
    node->color = 0x80808080;
    arg->node->node.klass = &g_ego_omd_class;
}
