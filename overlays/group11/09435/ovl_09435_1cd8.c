#include "p8_motion.h"
#include "common.h"
#include "vu0.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0x730];
    float v730[4];
    float v740[4];
    float v750[4];
    float v760[4];
    float v770[4];
    float v780[4];
    u8 pad790[0x10];
    float v7A0[4];
    float v7B0[4];
    float v7C0[4];
    u8 pad7D0[0x188];
    int f958;
    int f95C;
    int f960;
    int f964;
    int f968;
    u8 pad96C[0x10];
    int f97C;
} Sub1CD8;

extern P8Motion D_01B09228;
extern const P8MotCmd D_01B00650[];

extern void effect_target_get_pos(int, void *, int);
extern void slice_dice_compute_dash_path(Sub1CD8 *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern float vec3_distance_xz(void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

void slice_dice_dash_setup(Sub1CD8 *s)
{
    float tmp[4];
    float v10[4];
    float v20[4];
    int frames;

    if (s->f958 == 0) {
        effect_target_get_pos(-1, s->v7A0, 0);
        slice_dice_compute_dash_path(s);
        copy_vec4_a3(s->v740, s->v730);
        s->f968 = 6;
        s->f97C = 1;
        effect_motion_seq_init(-1, &D_01B09228, D_01B00650);
    }
    effect_target_get_pos(-1, tmp, 0);
    {
        float dist = vec3_distance_xz(tmp, s->v750);
        void *p770 = s->v770;
        void *p760 = s->v760;
        frames = (int)(dist / 3.5f);
        if (frames > 300) {
            frames = 300;
        }
        frames++;
        s->f964 = frames;
        s->f960 = frames;
        copy_vec4_a3(p770, p760);
        {
            void *d = s->v7B0;
            copy_vec4_a3(d, tmp);
        }
        {
            void *d = s->v7C0;
            copy_vec4_a3(d, p770);
        }
        copy_vec4_a3(s->v7A0, s->v750);
    }
    {
        float f2 = s->v730[1];
        float *a1 = s->v780;
        float f1;
        float *a0;
        float f0;
        float *a2;
        f1 = -3.5f;
        a0 = v20;
        f0 = 1.0f;
        a2 = v10;
        s->v780[0] = 0.0f;
        s->v780[1] = 0.0f;
        s->v780[2] = 0.0f;
        s->v780[3] = 0.0f;
        v20[1] = f2;
        v10[2] = f1;
        v10[3] = f0;
        v20[0] = 0.0f;
        v20[2] = 0.0f;
        v20[3] = 0.0f;
        v10[0] = 0.0f;
        v10[1] = 0.0f;
        vec3_add_rotated_offset(a0, a1, a2);
    }
}
