#ifndef FFX_EGO_CAM_MAT_H
#define FFX_EGO_CAM_MAT_H

#include "shared/ego/task_and_control_init.h"

/* Matrix that also moves the battle camera (EgoCamMat): the camera stands at `eyeOffset` in the space of `eye` and looks at
 * `targetOffset` in the space of `target`. Member names are inferred from EgoCamMat_visit: it hands the point of `eye`
 * to MsCameraSetRect as point 1 (the position in MsCameraMatrix) and the point of `target` as point 0. */
typedef struct EgoCamMat {
    EgoStdMat base;             /* 0x000 */
    EgoFloat4 point;            /* 0x150 the damped point the camera looks at */
    EgoStdMat *target;          /* 0x160 */
    EgoStdMat *eye;             /* 0x164 */
    EgoVec *targetOffset;       /* 0x168 */
    EgoVec *eyeOffset;          /* 0x16C */
    float damp;                 /* 0x170 share of the way to the target in one frame, 1 = follows at once */
    int id;                     /* 0x174 of the battle camera */
    float distance;             /* 0x178 see `flags` */
    u8 flags;                   /* 0x17C 1: looks along the z axis of the matrix, over `distance`, not at `target` */
    u8 pad17D[3];
    EgoVec position;            /* 0x180 of the matrix, the object owns its three nodes */
    EgoVec scale;               /* 0x1B0 */
    EgoIVec rotation;           /* 0x1E0 */
} EgoCamMat;

#if defined(__R5900__)
typedef char EgoCamMatLayout[
    offsetof(EgoCamMat, target) == 0x160 && offsetof(EgoCamMat, damp) == 0x170 &&
    offsetof(EgoCamMat, position) == 0x180 && sizeof(EgoCamMat) == 0x210 ? 1 : -1];
#endif

/* Arguments of the constructor. */
typedef struct EgoCamMatInit {
    EgoCamMat *cam;
    EgoNode *parent;
    EgoStdMat *parentMat;
    EgoVec *position;           /* 0x0C this and the next two are replaced by the nodes of the object */
    EgoIVec *rotation;
    EgoVec *scale;
    EgoVec *targetOffset;       /* 0x18 */
    EgoStdMat *target;
    EgoVec *eyeOffset;
    EgoStdMat *eye;
} EgoCamMatInit;

/* The constructor has other accepted names in some containers. */
#ifndef EGO_CAM_MAT_INIT
#define EGO_CAM_MAT_INIT EgoCamMat_init
#endif

extern void EGO_CAM_MAT_INIT(EgoCamMatInit *init);
extern void EgoCamMat_free(void *);

static __inline__ void ego_cam_mat_init(EgoCamMat *cam, EgoNode *parent, EgoStdMat *parentMat, EgoVec *position,
                                        EgoIVec *rotation, EgoVec *scale, EgoVec *targetOffset, EgoStdMat *target,
                                        EgoVec *eyeOffset, EgoStdMat *eye)
{
    EgoCamMatInit m;
    m.cam = cam;
    m.parent = parent;
    m.parentMat = parentMat;
    m.position = position;
    m.rotation = rotation;
    m.scale = scale;
    m.targetOffset = targetOffset;
    m.target = target;
    m.eyeOffset = eyeOffset;
    m.eye = eye;
    EGO_CAM_MAT_INIT(&m);
}

static __inline__ void ego_cam_mat_free(EgoCamMat *cam)
{
    EgoCamMat *m = cam;
    EgoCamMat_free(&m);
}

#endif
