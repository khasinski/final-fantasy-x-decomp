#define TARGET_GROUP_SPECIAL_CENTER
#include "shared/ego/character/target_group.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/task_and_control_init.h"

typedef struct {
    TargetGroup *group;   /* 0x00 */
    float velocity;          /* 0x04 */
    float gravity;          /* 0x08 */
} EgoTgtsStartFallArg;

extern EgoStdMat g_root_mat;

void EgoTgts_start_fall(EgoTgtsStartFallArg *args)
{
    TargetGroup *group = args->group;
    Target *it;
    int i;

    group->flags = (group->flags & ~TARGETS_FOLLOW_GROUP) | TARGETS_FALL;
    it = group->targets;
    for (i = 0; i < group->count; i++, it++) {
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
        it->spin = (1 - (r & 2)) * (r & 0xFFF);
        it->bounces = 0;
        it->fallSpeed = args->velocity;
    }
    group->gravity = args->gravity;
}
