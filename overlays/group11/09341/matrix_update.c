#include "shared/ego/node/short_visit.h"
#include "character_matrix.h"
#include "shared/battle/resident_api.h"
#include "shared/math/vector_quadword.h"
#include "shared/ego/task_and_control_init.h"

typedef void (*RotFn)(void *, void *);


extern RotFn g_ego_rot_mtx_funcs[];
extern u8 g_ego_unit_scale_vec;

void EgoChrMat2_visit(EgoShortVisit *s1)
{
    EgoChrMat2 *s4 = (EgoChrMat2 *)s1->cur;

    EgoVisitShortChildren(s1);

    if (s1->done & 1) {
        u8 pad00[0x10];
        Vec128 vec10;
        EgoShortVisit ta;
        struct {
            void *character;
            void *out;
        } c;
        __typeof__(c) *cp;
        EgoFloat4 *localRotation;
        EgoNode *a1;

        {
            u8 b05 = s1->mark;
            a1 = (EgoNode *)s4->character;
            localRotation = s4->base.localRotation;
            ta.mark = b05;
            ta.cur = a1;
            EgoVisitShortNode(a1, &ta);
        }

        cp = &c;
        {
            EgoChr *v0 = s4->character;
            cp->character = v0;
        }
        cp->out = vec10.v;
        EgoChr_get_yaw16_thunk(cp);

        vec10.v[2] = 0.0f;
        vec10.v[0] = 0.0f;
        g_ego_rot_mtx_funcs[s4->base.order](localRotation, vec10.v);

        sceVu0ScaleVector(&s4->base.localMatrix[0], &localRotation[0], 0.001f);
        sceVu0ScaleVector(&s4->base.localMatrix[1], &s4->base.localRotation[1], 0.001f);
        sceVu0ScaleVector(&s4->base.localMatrix[2], &s4->base.localRotation[2], 0.001f);

        {
            EgoChr *v1 = s4->character;
            c.out = &s4->base.localMatrix[3];
            c.character = v1;
        }
        EgoChr_get_pos_thunk(cp);

        ((Vec128 *)&s4->base.rot)->q = vec10.q;
        s4->base.localMatrix[3].w = 1.0f;
        sceVu0CopyVector(&s4->base.scale, &g_ego_unit_scale_vec);
        s4->base.scale.w *= 1000.0f;
        sceVu0CopyMatrix(s4->base.worldRotation, localRotation);
        sceVu0CopyMatrix(s4->base.worldMatrix, s4->base.localMatrix);
    }
}
