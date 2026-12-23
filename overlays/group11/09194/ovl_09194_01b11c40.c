#include "p6_node.h"

#include "ovl_resident.h"
typedef struct Ovl09194Sub {
    EgoClass *klass;
    u8 pad04[0x1C];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
            float w;
        } s;
        u_long128 q;
    } v20;
} Ovl09194Sub;

typedef struct Ovl09194Node {
    u8 pad00[0x20];
    u8 f20[0x10];
    u8 f30[0x10];
    u8 f40[0x10];
    u8 f50[0x10];
    u8 f60[0x10];
    u8 f70[0x10];
    u8 f80[0x20];
    u8 fA0[0x30];
    u8 fD0[0x10];
    u8 fE0[0x40];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
            struct Ovl09194Node *parent;
        } s;
        u_long128 q;
    } v120;
    u8 f130[0xC];
    float f13C;
    Ovl09194Sub *f140;
    Ovl09194Sub *f144;
    Ovl09194Sub *f148;
    u8 b14C;
} Ovl09194Node;

typedef struct Ovl09194Arg {
    Ovl09194Node *node;
    u8 b4;
    u8 b5;
} Ovl09194Arg;

typedef struct Ovl09194Call {
    Ovl09194Sub *obj;
    u8 pad04;
    u8 b5;
    u8 pad06[0xA];
} Ovl09194Call;

void *memcpy(void *, const void *, u32);
extern void (*g_ego_rot_mtx_funcs[])(void *, void *);
void EgoMat_visit(Ovl09194Arg *);
void ego_vec3_add(void *, void *, void *);
void sceVu0MulVector(void *, void *, void *);

void EgoChrMat_visit(register Ovl09194Arg *arg)
{
    Ovl09194Node *node = arg->node;
    Ovl09194Node *parent = node->v120.s.parent;
    float vec[4] __attribute__((aligned(16)));

    EgoMat_visit(arg);
    if ((u8)(arg->b4 & 1) == 0) {
        return;
    }
    {
        Ovl09194Call c;
        c.obj = node->f140;
        c.b5 = arg->b5;
        c.obj->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c);
    }
    {
        Ovl09194Call c;
        c.obj = node->f148;
        c.b5 = arg->b5;
        c.obj->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c);
    }
    {
        Ovl09194Call c;
        c.obj = node->f144;
        c.b5 = arg->b5;
        c.obj->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c);
    }
    if (node->v120.s.parent != 0) {
        Ovl09194Call c;
        c.obj = (Ovl09194Sub *)node->v120.s.parent;
        c.b5 = arg->b5;
        c.obj->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c);
    }
        g_ego_rot_mtx_funcs[node->b14C](node->f60, &node->f148->v20);
        sceVu0ScaleVector(vec, &node->f144->v20, node->f144->v20.s.w * 0.001f);
        sceVu0ScaleVector(node->f20, node->f60, vec[0]);
        sceVu0ScaleVector(node->f30, node->f70, vec[1]);
        sceVu0ScaleVector(node->f40, node->f80, vec[2]);
        sceVu0CopyVector(node->f50, &node->f140->v20);
        if (parent == 0) {
            *(u_long128 *)&node->v120 = *(u_long128 *)&node->f148->v20;
            sceVu0CopyVector(node->f130, &node->f144->v20);
            node->f13C *= 1000.0f;
            sceVu0CopyMatrix(node->fE0, node->f60);
            sceVu0CopyMatrix(node->fA0, node->f20);
        } else {
            node->v120.s.x = parent->v120.s.x + node->f148->v20.s.x;
            node->v120.s.y = parent->v120.s.y + node->f148->v20.s.y;
            node->v120.s.z = parent->v120.s.z + node->f148->v20.s.z;
            sceVu0MulVector(node->f130, parent->f130, &node->f144->v20);
            node->f13C *= 1000.0f;
            sceVu0MulMatrix(node->fE0, parent->fE0, node->f60);
            sceVu0MulMatrix(node->fA0, parent->fA0, node->f20);
            sceVu0ApplyMatrix(node->fD0, parent->fE0, node->f50);
            ego_vec3_add(node->fD0, node->fD0, parent->fD0);
        }
}
