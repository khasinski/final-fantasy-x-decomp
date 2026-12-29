#include "shared/ego/node/short_visit.h"
#include "character_matrix.h"
#include "shared/battle/resident_api.h"
#include "shared/math/vector_quadword.h"
#include "shared/ego/task_and_control_init.h"

typedef void (*RotFn)(void *, void *);


extern RotFn g_ego_rot_mtx_funcs[];
extern u8 g_ego_unit_scale_vec;

void EgoChrMat2_visit(EgoShortVisit *visit)
{
    EgoChrMat2 *mat = (EgoChrMat2 *)visit->cur;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        u8 pad00[0x10];
        Vec128 vec10;
        EgoShortVisit characterVisit;
        struct {
            void *character;
            void *out;
        } msg;
        __typeof__(msg) *msgPtr;
        EgoFloat4 *localRotation;
        EgoNode *characterNode;

        {
            u8 mark = visit->mark;
            characterNode = (EgoNode *)mat->character;
            localRotation = mat->base.localRotation;
            characterVisit.mark = mark;
            characterVisit.cur = characterNode;
            EgoVisitShortNode(characterNode, &characterVisit);
        }

        msgPtr = &msg;
        {
            EgoChr *v0 = mat->character;
            msgPtr->character = v0;
        }
        msgPtr->out = vec10.v;
        EgoChr_get_yaw16_thunk(msgPtr);

        vec10.v[2] = 0.0f;
        vec10.v[0] = 0.0f;
        g_ego_rot_mtx_funcs[mat->base.order](localRotation, vec10.v);

        sceVu0ScaleVector(&mat->base.localMatrix[0], &localRotation[0], 0.001f);
        sceVu0ScaleVector(&mat->base.localMatrix[1], &mat->base.localRotation[1], 0.001f);
        sceVu0ScaleVector(&mat->base.localMatrix[2], &mat->base.localRotation[2], 0.001f);

        {
            EgoChr *v1 = mat->character;
            msg.out = &mat->base.localMatrix[3];
            msg.character = v1;
        }
        EgoChr_get_pos_thunk(msgPtr);

        ((Vec128 *)&mat->base.rot)->q = vec10.q;
        mat->base.localMatrix[3].w = 1.0f;
        sceVu0CopyVector(&mat->base.scale, &g_ego_unit_scale_vec);
        mat->base.scale.w *= 1000.0f;
        sceVu0CopyMatrix(mat->base.worldRotation, localRotation);
        sceVu0CopyMatrix(mat->base.worldMatrix, mat->base.localMatrix);
    }
}
