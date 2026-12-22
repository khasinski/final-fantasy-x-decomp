#include "p6_overlay.h"
#include "p6_attach.h"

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

extern EgoClass D_01B19A40; /* EgoOmd */

void func_01B20968(Arg20968 *arg)
{
    Node20968 *node = arg->node;
    EgoLinkChild(&node->node, arg->parent);
    node->transform = arg->transform;
    node->mesh = arg->mesh;
    node->color = 0x80808080;
    arg->node->node.klass = &D_01B19A40;
}
