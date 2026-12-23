#include "scene.h"
#include "vu0.h"

static __inline__ void copy_vec4(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern const P8MotCmd D_01B00590[];

extern void effect_target_get_pos(int, void *, int);
extern void slice_dice_compute_dash_path(TargetMotion_09492 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern float vec3_distance(void *, void *);

void slice_dice_dash_setup(TargetMotion_09492 *s)
{
    float tmp[4];
    int frames;

    if (s->next == 0) {
        effect_target_get_pos(-1, s->pivot, 0);
        slice_dice_compute_dash_path(s);
        copy_vec4(s->turnRotation, s->targetRotation);
        s->turnFrames = 6;
        s->alternateSide = 1;
        effect_motion_seq_init(-1, &D_01B09078, D_01B00590);
    }
    effect_target_get_pos(-1, tmp, 0);
    {
        float dist = vec3_distance(tmp, s->destination);
        void *p770 = s->waypoint;
        void *p760 = s->approach;
        frames = (int)(dist / 3.5f);
        if (frames > 300) {
            frames = 300;
        }
        frames++;
        s->duration = frames;
        s->remaining = frames;
        copy_vec4_a3(p770, p760);
        {
            void *d = s->start;
            copy_vec4_a3(d, tmp);
        }
        {
            void *d = s->end;
            copy_vec4_a3(d, p770);
        }
        copy_vec4(s->pivot, s->destination);
    }
}
