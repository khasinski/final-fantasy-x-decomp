#include "p6_overlay.h"
#include "p6_attach.h"

typedef struct MeshData20968 MeshData20968;

typedef struct {
    P6Node node;
    P6Obj150 *transform;
    MeshData20968 *mesh;
    u32 color;
} Node20968;

typedef struct {
    Node20968 *node;
    P6Node *parent;
    P6Obj150 *transform;
    MeshData20968 *mesh;
} Arg20968;

extern P6NodeVt D_01B19A40;

void func_01B20968(Arg20968 *arg)
{
    Node20968 *node = arg->node;
    P6LinkChild(&node->node, arg->parent);
    node->transform = arg->transform;
    node->mesh = arg->mesh;
    node->color = 0x80808080;
    arg->node->node.vt = &D_01B19A40;
}
