#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/attach.h"
#include "shared/battle/resident_api.h"

/* EgoMovMat of mov_mat.h with all members. Rotation angles and parent are no union here (compare EgoStdMat), and the
 * components are plain nodes; the order of the stores in the constructor shows both. */
typedef struct {
    EgoNode node;
    u8 pad1C[4];
    EgoFloat4 localMatrix[4];           /* 0x020 local matrix */
    EgoFloat4 localRotation[4];           /* 0x060 local rotation matrix */
    EgoFloat4 worldMatrix[4];           /* 0x0A0 world matrix */
    EgoFloat4 worldRotation[4];           /* 0x0E0 world rotation matrix */
    int angleX, angleY, angleZ; /* 0x120 world rotation */
    EgoStdMat *parent;          /* 0x12C */
    EgoFloat4 worldScale;       /* 0x130 */
    EgoNode *position;          /* 0x140 */
    EgoNode *scale;             /* 0x144 */
    EgoNode *rotation;          /* 0x148 */
    u8 order;                   /* 0x14C rotation order */
    u8 moving;                  /* 0x14D move over to newParent */
    u8 pad14E[2];
    EgoStdMat *newParent;       /* 0x150 */
    u8 pad154[0x0C];
    EgoFloat4 turn[4];          /* 0x160 rotation from the old parent to the new one */
    EgoFloat4 origin;           /* 0x1A0 position under the parent */
    float unused1B0;
    float scaleFactor;          /* 0x1B4 for the scale and the position */
    float newScaleFactor;       /* 0x1B8 after the move */
    EgoChr *character;          /* 0x1BC */
} EgoMovMat;

typedef struct {
    EgoMovMat *mat;
    EgoNode *ringParent;
    EgoStdMat *parent;
    EgoNode *rotation;
    EgoNode *scale;
    EgoChr *character;
} EgoMovMatInit;

extern EgoClass g_ego_mov_mat_class; /* EgoMovMat */
extern EgoVec g_root_pos;
extern EgoFloat4 g_ego_unit_scale_vec;

static __inline__ EgoFloat4 *vec_copy(EgoFloat4 *out, EgoFloat4 *in)
{
    sceVu0CopyVector(out, in);
    return out;
}

static __inline__ void mov_mat_set_components(EgoMovMat *mat, EgoNode *position, EgoNode *rotation, EgoNode *scale,
                                              EgoStdMat *parent)
{
    mat->order = 0;
    mat->moving = 0;
    mat->position = position;
    mat->rotation = rotation;
    mat->scale = scale;
    mat->parent = parent;
}

void EgoMovMat_init_scaled(EgoMovMatInit *arg)
{
    EgoMovMat *mat = arg->mat;

    EgoAttachNode(&mat->node, arg->ringParent, &g_ego_mov_mat_class);
    mov_mat_set_components(mat, &g_root_pos.node, arg->rotation, arg->scale, arg->parent);
    mat->character = arg->character;
    mat->scaleFactor = mat->newScaleFactor = mat->unused1B0 = 1.0f;
    mat->worldMatrix[1].x = 0.0f;
    mat->worldMatrix[1].y = 1.0f;
    mat->worldMatrix[1].z = 0.0f;
    mat->worldMatrix[1].w = 0.0f;
    mat->angleX = mat->angleY = mat->angleZ = 0;
    sceVu0UnitMatrix(mat->turn);
    sceVu0UnitMatrix(mat->localRotation);
    sceVu0CopyMatrix(mat->worldRotation, mat->localRotation);
    sceVu0CopyMatrix(mat->localMatrix, mat->localRotation);
    vec_copy(&mat->worldScale, &g_ego_unit_scale_vec);
}
