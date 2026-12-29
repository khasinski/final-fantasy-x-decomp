#include "shared/ego/node/attach.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/math/look_ang.h"

/* EgoCamera.flags */
enum {
    EGO_CAMERA_TARGET = 1,      /* look at `targetSource` or `target`, not at the place of `transform` */
    EGO_CAMERA_FIXED_TARGET = 2 /* at `target` */
};

/* Camera of the older effect library */
typedef struct EgoCamera {
    EgoVec eye;
    EgoStdMat transform;        /* 0x030 */
    u8 pad180[0xB0];
    EgoFloat4 eyeOffset;        /* 0x230 in the space of `transform` */
    EgoVec *targetSource;       /* 0x240 */
    u8 pad244[0x0C];
    EgoFloat4 target;           /* 0x250 */
    int id;                     /* 0x260 of the battle camera */
    u8 flags;                   /* 0x264 */
} EgoCamera;

typedef struct {
    EgoNode *node;
    EgoNode *child;
} EgoLinkArg;

extern EgoClass g_ego_look_ang_class; /* EgoLookAng */
extern void MsCameraSetRect(int, s32, void *);

void EgoCamera_visit(EgoShortVisit *visit) {
    EgoShortVisit targetVisit;
    EgoNode *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        EgoNode *child = node->last;
        while (child != node) {
            visit->cur = child;
            child = child->prev;
            visit->cur->klass->methods[EGO_NODE_VISIT].visitShort(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }

    if (visit->done & 1) {
        EgoCamera *camera = (EgoCamera *)visit->cur;
        if (camera->flags & EGO_CAMERA_TARGET) {
            if (camera->flags & EGO_CAMERA_FIXED_TARGET) {
                MsCameraSetRect(camera->id, 0, &camera->target);
            } else if (camera->targetSource != 0) {
                targetVisit.cur = &camera->targetSource->node;
                targetVisit.mark = visit->mark;
                targetVisit.cur->klass->methods[EGO_NODE_VISIT].visitShort(&targetVisit);
                MsCameraSetRect(camera->id, 0, &camera->targetSource->v);
            }
        } else {
            sceVu0ApplyMatrix(&camera->eye.v, camera->transform.worldMatrix, &camera->eyeOffset);
            MsCameraSetRect(camera->id, 0, &camera->transform.worldMatrix[3]);
        }
        MsCameraSetRect(camera->id, 1, &camera->eye.v);
    }
}

/* Makes `child` the last child of the node. */
void EgoCamera_push_front(EgoLinkArg *link) {
    EgoNode *node = link->node;
    EgoNode *child = link->child;
    child->next = node;
    node->count++;
    child->prev = node->last;
    node->last->next = child;
    node->last = child;
    child->parent = node;
}

void EgoCamera_detach(EgoLinkArg *link) {
    EgoNode *node = link->node;
    EgoNode *parent = node->parent;
    if (parent != 0) {
        parent->count--;
        if (node->next == parent) {
            parent->last = node->prev;
        } else {
            node->next->prev = node->prev;
        }
        if (node->prev == parent) {
            node->prev->first = node->next;
        } else {
            node->prev->next = node->next;
        }
        node->prev = node;
        node->next = node;
        node->parent = 0;
    }
}

void EgoLookAng_init(EgoLookAngInit *init) {
    EgoLookAng *look = init->obj;

    EgoLinkChild(&look->base.node, init->parent);
    look->targetPos = init->target;
    look->angleOffset[1] = 0;
    look->angleOffset[2] = 0;
    look->originPos = init->origin;
    look->flag52 = 0;
    look->flag50 = 0;
    look->flag51 = 0;
    look->angleOffset[0] = 0;
    init->obj->base.node.klass = &g_ego_look_ang_class;
}

void EgoLookAng_free(void) {
}
