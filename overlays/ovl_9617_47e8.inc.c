#include "p6_node.h"
#include "vu0_overlay.h"

#include "p6_overlay.h"
#include "effect_character.h"

/* Matrix that can move over to another parent, with all members (ego_mov_mat.h has the outer view, ovl_09621_b280.c the
 * constructor). */
typedef struct EgoMovMat {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 local[4];             /* 0x020 */
    EgoFloat4 localRotation[4];     /* 0x060 */
    EgoFloat4 world[4];             /* 0x0A0 */
    EgoFloat4 worldRotation[4];     /* 0x0E0 */
    int angleX, angleY, angleZ;     /* 0x120 */
    struct EgoMovMat *parent;       /* 0x12C any EgoStdMat, only the members up to worldScale are used */
    EgoFloat4 worldScale;           /* 0x130 */
    EgoVec *position;               /* 0x140 not used, see `origin` */
    EgoVec *scale;                  /* 0x144 */
    EgoIVec *rotation;              /* 0x148 */
    u8 order;                       /* 0x14C rotation order */
    u8 moving;                      /* 0x14D move over to newParent */
    u8 pad14E[2];
    struct EgoMovMat *newParent;    /* 0x150 */
    u8 pad154[0x0C];
    EgoFloat4 baseRotation[4];      /* 0x160 rotation from the old parent to the new one, before `rotation` */
    EgoFloat4 origin;               /* 0x1A0 position under the parent */
    float f1B0;
    float scaleFactor;              /* 0x1B4 */
    float newScaleFactor;           /* 0x1B8 after the move */
    EgoChr *character;              /* 0x1BC */
} EgoMovMat;

#if defined(__R5900__)
typedef char EgoMovMatLayout[
    offsetof(EgoMovMat, parent) == 0x12C && offsetof(EgoMovMat, moving) == 0x14D &&
    offsetof(EgoMovMat, baseRotation) == 0x160 && offsetof(EgoMovMat, character) == 0x1BC ? 1 : -1];
#endif

extern void (*OVL_9617_ROT_TBL[])(EgoFloat4 *, EgoInt4 *); /* one function per rotation order */

extern void sceVu0Normalize(void *, void *);
extern void sceVu0InversMatrix(void *, void *);
#ifdef OVL_9617_TAIL_FN
extern void OVL_9617_TAIL_FN(void *);
#endif

/* dst = a * b; returns dst. */
static inline EgoFloat4 *mul_matrix(EgoFloat4 *dst, EgoFloat4 *a, EgoFloat4 *b)
{
    sceVu0MulMatrix(dst, a, b);
    return dst;
}

void OVL_9617_FUNC(EgoIter *msg)
{
    EgoFloat4 mat0[4];
    EgoFloat4 mat1[4];
    EgoFloat4 scale;
    EgoIter scaleVisit;
    EgoIter rotationVisit;
    EgoIter parentVisit;
    EgoChr *character;
    EgoMovMat *mat = (EgoMovMat *)msg->cur;
    EgoMovMat *parent = mat->parent;

    if (mat->node.mark == msg->mark) {
        msg->done = 0;
    } else {
        EgoNode *child = mat->node.last;
        while (child != &mat->node) {
            msg->cur = child;
            child = child->prev;
            msg->cur->klass->methods[EGO_NODE_VISIT].visit(msg);
        }
        msg->cur = &mat->node;
        mat->node.mark = msg->mark;
        msg->done = 1;
    }

    if (!(msg->done & 1)) {
        return;
    }

    {
        EgoNode *n = &mat->scale->node;
        scaleVisit.mark = msg->mark;
        scaleVisit.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&scaleVisit);
    }

    {
        EgoNode *n = &mat->rotation->node;
        rotationVisit.mark = msg->mark;
        rotationVisit.cur = n;
        n->klass->methods[EGO_NODE_VISIT].visit(&rotationVisit);
    }

    if (parent != 0) {
        parentVisit.cur = &parent->node;
        parentVisit.mark = msg->mark;
        parent->node.klass->methods[EGO_NODE_VISIT].visit(&parentVisit);
    }

    OVL_9617_ROT_TBL[mat->order](mat0, &mat->rotation->v);
    sceVu0MulMatrix(mat->localRotation, mat->baseRotation, mat0);
    sceVu0ScaleVector(&scale, &mat->scale->v, mat->scale->v.w * mat->scaleFactor);
    sceVu0ScaleVector(&mat->local[0], &mat->localRotation[0], scale.x);
    sceVu0ScaleVector(&mat->local[1], &mat->localRotation[1], scale.y);
    sceVu0ScaleVector(&mat->local[2], &mat->localRotation[2], scale.z);
    sceVu0CopyVector(&mat->local[3], &mat->origin);
    sceVu0MulVector(&mat->worldScale, &parent->worldScale, &mat->scale->v);
    sceVu0MulMatrix(mat->worldRotation, parent->worldRotation, mat->localRotation);
    sceVu0MulMatrix(mat->world, parent->world, mat->local);
    sceVu0ApplyMatrix(&mat->world[3], parent->worldRotation, &mat->local[3]);

    OVL_VEC3_ADD(&mat->world[3], &mat->world[3], &parent->world[3]);

    if (mat->moving != 0) {
        mat->scaleFactor = mat->newScaleFactor;
        parentVisit.cur = &mat->newParent->node;
        parentVisit.mark = msg->mark;
        parentVisit.cur->klass->methods[EGO_NODE_VISIT].visit(&parentVisit);

        sceVu0InversMatrix(mat0, mat->newParent->world);
        mul_matrix(mat1, parent->worldRotation, mat->baseRotation);
        mul_matrix(mat1, mat1, mat0);
        sceVu0Normalize(&mat->baseRotation[0], &mat1[0]);
        sceVu0Normalize(&mat->baseRotation[1], &mat1[1]);
        sceVu0Normalize(&mat->baseRotation[2], &mat1[2]);
        sceVu0ApplyMatrix(&mat->origin, mat0, &mat->world[3]);
        sceVu0ScaleVector(&mat->origin, &mat->origin, mat->scaleFactor);
        mat->origin.w = 1.0f;
        mat->parent = mat->newParent;
        mat->moving = 0;
    }

#ifdef OVL_9617_TAIL_FN
    character = mat->character;
    OVL_9617_TAIL_FN(&character);
#endif
}
