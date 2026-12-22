#include "p6_node.h"
#include "vu0.h"

typedef struct EgoMovMat EgoMovMat;
typedef struct Msg Msg;

struct Msg {
    EgoMovMat *node;
    u8 dirty;
    u8 tick;
    u8 pad06[10];
};

typedef struct {
    EgoClass *klass;
    u8 pad04[0x1C];
    float v20[4];
} VecNode;

struct EgoMovMat {
    EgoClass *klass;     /* 0x000 */
    u8 pad04[0x04];
    EgoMovMat *next;         /* 0x008 */
    u8 pad0C[0x04];
    EgoMovMat *child;        /* 0x010 */
    u8 pad14[0x06];
    u8 tick;            /* 0x01A */
    u8 pad1B[0x05];
    float m20[4][4];    /* 0x020 */
    float m60[4][4];    /* 0x060 */
    float mA0[4][4];    /* 0x0A0 */
    float mE0[4][4];    /* 0x0E0 */
    u8 pad120[0x0C];
    EgoMovMat *parent;       /* 0x12C */
    float v130[4];      /* 0x130 */
    u8 pad140[0x04];
    VecNode *scaleNode; /* 0x144 */
    VecNode *rotNode;   /* 0x148 */
    u8 mode;            /* 0x14C */
    u8 reattach;        /* 0x14D */
    u8 pad14E[0x02];
    EgoMovMat *newParent;    /* 0x150 */
    u8 pad154[0x0C];
    float m160[4][4];   /* 0x160 */
    float v1A0[4];      /* 0x1A0 */
    u8 pad1B0[0x04];
    float f1B4;         /* 0x1B4 */
    float f1B8;         /* 0x1B8 */
    void *p1BC;         /* 0x1BC */
};

extern void (*OVL_9617_ROT_TBL[])(float *, float *);

extern void sceVu0ApplyMatrix(float *, float *, float *);
extern void sceVu0MulMatrix(float *, float *, float *);
extern void sceVu0Normalize(float *, float *);
extern void sceVu0InversMatrix(float *, float *);
extern void sceVu0MulVector(float *, float *, float *);
extern void sceVu0ScaleVector(float *, float *, float);
extern void sceVu0CopyVector(float *, float *);
#ifdef OVL_9617_TAIL_FN
extern void OVL_9617_TAIL_FN(void **);
#endif

void OVL_9617_FUNC(Msg *msg)
{
    float mat0[4][4];
    float mat1[4][4];
    float scale[4];
    Msg m1;
    Msg m2;
    Msg m3;
    void *tailArg;
    EgoMovMat *node = msg->node;
    EgoMovMat *parent = node->parent;

    if (node->tick == msg->tick) {
        msg->dirty = 0;
    } else {
        EgoMovMat *c = node->child;
        while (c != node) {
            msg->node = c;
            c = c->next;
            msg->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)msg);
        }
        msg->node = node;
        node->tick = msg->tick;
        msg->dirty = 1;
    }

    if (!(msg->dirty & 1)) {
        return;
    }

    {
        EgoMovMat *n = (EgoMovMat *)node->scaleNode;
        m1.tick = msg->tick;
        m1.node = n;
        n->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m1);
    }

    {
        EgoMovMat *n = (EgoMovMat *)node->rotNode;
        m2.tick = msg->tick;
        m2.node = n;
        n->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m2);
    }

    if (parent != 0) {
        m3.node = parent;
        m3.tick = msg->tick;
        parent->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m3);
    }

    OVL_9617_ROT_TBL[node->mode](&mat0[0][0], node->rotNode->v20);
    sceVu0MulMatrix(&node->m60[0][0], &node->m160[0][0], &mat0[0][0]);
    sceVu0ScaleVector(scale, node->scaleNode->v20, node->scaleNode->v20[3] * node->f1B4);
    sceVu0ScaleVector(node->m20[0], node->m60[0], scale[0]);
    sceVu0ScaleVector(node->m20[1], node->m60[1], scale[1]);
    sceVu0ScaleVector(node->m20[2], node->m60[2], scale[2]);
    sceVu0CopyVector(node->m20[3], node->v1A0);
    sceVu0MulVector(node->v130, parent->v130, node->scaleNode->v20);
    sceVu0MulMatrix(&node->mE0[0][0], &parent->mE0[0][0], &node->m60[0][0]);
    sceVu0MulMatrix(&node->mA0[0][0], &parent->mA0[0][0], &node->m20[0][0]);
    sceVu0ApplyMatrix(node->mA0[3], &parent->mE0[0][0], node->m20[3]);

    {
        float *p1 = parent->mA0[3];
        VU0_LQC2(1, 0, node->mA0[3]);
        VU0_LQC2(2, 0, p1);
        VU0_LQC2(3, 0, node->mA0[3]);
        VU0_OP("vadd.xyz $vf3, $vf1, $vf2");
        VU0_SQC2(3, 0, node->mA0[3]);
    }

    {
        register u32 re __asm__("$3") = node->reattach; /* DEBT(REG): pin to match ee-gcc allocation */
        if (re != 0) {
            node->f1B4 = node->f1B8;
            m3.node = node->newParent;
            m3.tick = msg->tick;
            m3.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m3);

            sceVu0InversMatrix(&mat0[0][0], &node->newParent->mA0[0][0]);
            {
                register float *a1 __asm__("$5") = &parent->mE0[0][0]; /* DEBT(REG): pin to match ee-gcc allocation */
                float *p;
                p = &mat1[0][0];
                __asm__ volatile("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                sceVu0MulMatrix(p, a1, &node->m160[0][0]);
            }
            {
                float *p = &mat1[0][0];
                __asm__("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                sceVu0MulMatrix(p, p, &mat0[0][0]);
            }
            sceVu0Normalize(node->m160[0], mat1[0]);
            sceVu0Normalize(node->m160[1], mat1[1]);
            sceVu0Normalize(node->m160[2], mat1[2]);
            sceVu0ApplyMatrix(node->v1A0, &mat0[0][0], node->mA0[3]);
            sceVu0ScaleVector(node->v1A0, node->v1A0, node->f1B4);
            node->v1A0[3] = 1.0f;
            node->parent = node->newParent;
            node->reattach = 0;
        }
    }

#ifdef OVL_9617_TAIL_FN
    tailArg = node->p1BC;
    OVL_9617_TAIL_FN(&tailArg);
#endif
}
