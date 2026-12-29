#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    TargetGroup *obj;    /* 0x00 */
    float f04;           /* 0x04 */
    float f08;           /* 0x08 */
} EgoTgtsStartFallArg;

extern EgoStdMat g_root_mat;

void EgoTgts_start_fall(EgoTgtsStartFallArg *a0)
{
    TargetGroup *s2 = a0->obj;
    Target *it;
    int i;

    s2->flags = (s2->flags & ~2) | 4;
    it = s2->targets;
    for (i = 0; i < s2->count; i++, it++) {
        void *m[4];
        int r = MsRnd();
        float f;

        m[0] = &it->character;
        m[1] = &it->position.v;
        EgoChr_get_btl_pos_thunk(m);
        it->position.v.w = 1.0f;
        f = frnd();
        it->position.v.y -= (f - 0.99f) * 300.0f + 100.0f;
        it->rotation.v.z += 0x8000;
        {
            EgoStdMat **parent = &it->drawable.transform.parent;
            *parent = &g_root_mat;
        }
        it->w288 = (1 - (r & 2)) * (r & 0xFFF);
        it->h284 = 0;
        it->f280 = a0->f04;
    }
    s2->f1714 = a0->f08;
}
