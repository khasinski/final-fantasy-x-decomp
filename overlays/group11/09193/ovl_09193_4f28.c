#include "p8_effects.h"
/* Shared 09193-family follower task update (272 B, ~35 containers). */

extern void fn_ovl_1230(int, float *, int);
extern float fn_ovl_1108(int);
extern void vec3_add_rotated_offset(float *, float *, P8SoundFollower *);
extern void effect_vec_copy(void *, float *);
extern void fn_ovl_1878(float *);
extern int effect_sound_seq_update(P8SoundSequence *);
extern void effect_task_free(P8Task *);

void ovl_09193_4f28(P8Task *t)
{
    P8SoundFollower *obj = t->arg.work;
    float rot[4];
    float pos[4];

    switch (obj->mode) {
    case 0:
        break;
    case 1:
        fn_ovl_1230(obj->target, pos, 0);
        if (obj->sound.flags & 1) {
            rot[0] = 0.0f;
            rot[1] = fn_ovl_1108(obj->target);
            rot[2] = 0.0f;
            vec3_add_rotated_offset(rot, pos, obj);
        }
        effect_vec_copy(&obj->sound, pos);
        break;
    case 2:
        fn_ovl_1878(pos);
        effect_vec_copy(&obj->sound, pos);
        break;
    }
    if (effect_sound_seq_update(&obj->sound) == 1 && (obj->sound.flags & 0x4000)) {
        obj->flags |= 0x8000;
        effect_task_free(t);
    }
}
