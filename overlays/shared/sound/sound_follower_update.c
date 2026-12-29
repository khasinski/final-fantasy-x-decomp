#include "sound_and_fade.h"
#include "shared/battle/effect_api.h"
/* Shared 09193-family follower task update (272 B, ~35 containers). */

void effect_sound_follower_task(P8Task *task)
{
    P8SoundFollower *obj = task->arg.work;
    float rot[4];
    float pos[4];

    switch (obj->mode) {
    case 0:
        break;
    case 1:
        effect_target_get_pos(obj->target, pos, 0);
        if (obj->sound.flags & 1) {
            rot[0] = 0.0f;
            rot[1] = effect_target_get_yaw(obj->target);
            rot[2] = 0.0f;
            vec3_add_rotated_offset(rot, pos, obj);
        }
        effect_vec_copy(&obj->sound, pos);
        break;
    case 2:
        effect_targets_get_center_pos(pos);
        effect_vec_copy(&obj->sound, pos);
        break;
    }
    if (effect_sound_seq_update(&obj->sound) == 1 && (obj->sound.flags & 0x4000)) {
        obj->flags |= 0x8000;
        effect_task_free(task);
    }
}
