#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/ego/camera/camera_scene.h"
#include "shared/ego/task_and_control_init.h"

/* Using the TargetDrawable union here moves the parent store before the
 * angle addition. Keep the direct transform and check it against Target. */
typedef struct {
    EgoChr character;
    EgoStdMat transform;
    EgoIVec rotation;
    EgoVec position;
    EgoVec scale;
    float fallSpeed; /* 0x280 */
    s16 bounces;     /* 0x284 */
    u16 flags;       /* 0x286 */
    int spin;               /* 0x288 */
    float heightAboveGround;      /* 0x28C */
} FallingTarget;          /* 0x290 */

#if defined(__R5900__)
typedef char FallingTargetLayout[
    sizeof(FallingTarget) == sizeof(Target) &&
    offsetof(FallingTarget, transform.parent) == offsetof(Target, drawable.transform.parent) &&
    offsetof(FallingTarget, rotation.v.z) == offsetof(Target, rotation.v.z) &&
    offsetof(FallingTarget, position.v.x) == offsetof(Target, position.v.x) ? 1 : -1];
#endif

extern void EgoChr_get_btl_pos_thunk(void *);

void EgoTgts_start_fall(IxionFall *args)
{
    TargetGroup *group = args->group;
    void *slots = group->targets;
    FallingTarget *it;
    int i;

    group->flags = (group->flags & ~TARGETS_FOLLOW_GROUP) | TARGETS_FALL;
    it = slots;
    for (i = 0; i < group->count; i++, it++) {
        EgoChrQuery m;
        int r = MsRnd();
        float f;

        m.chr = &it->character;
        m.out = &it->position.v;
        EgoChr_get_btl_pos_thunk(&m);
        it->position.v.w = 1.0f;
        f = frnd();
        it->position.v.y -= (f - 0.99f) * 300.0f + 100.0f;
        it->rotation.v.z += 0x8000;
        it->transform.parent = &g_root_mat.transform;
        it->spin = (1 - (r & 2)) * (r & 0xFFF);
        it->bounces = 0;
        it->fallSpeed = args->velocity;
    }
    group->gravity = args->gravity;
}
