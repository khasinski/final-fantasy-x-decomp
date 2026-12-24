#include "common.h"
#include "vu0.h"

static inline void copy_vec(float *src, float *dst)
{
    MMI_COPY_VEC_A3(dst, src);
}

typedef struct {
    u8 pad00[0xAD0];
    float vecAD0[4];
    u8 padAE0[0x20];
    float vecB00[4];
    u8 padB10[0xC0];
    float vecBD0[4];
    float vecBE0[4];
    u8 padBF0[0x20];
    float vecC10[4];
    u8 padC20[0x1E0];
    float fE00;
    float fE04;
    float fE08;
    u8 padE0C[0x10];
    int wE1C;
} Ovl09632State_1b58;

extern Ovl09632State_1b58 *g_scene_work;
extern int g_gate_motion_seq_done;
extern int g_caster_motion_seq_done;

extern void effect_target_get_pos(int, float *, int);
extern float effect_target_get_yaw(int);
extern void effect_target_set_org_mtx(int, float *);
extern void effect_target_make_scale_rot_mtx(int, float *, float *);
extern void effect_target_set_visible_appear(int, int);
extern void effect_target_set_visible(int, int);

void dark_yojimbo_summon_init_state(void)
{
    float v0[4];
    float v1[4];
    Ovl09632State_1b58 *s = g_scene_work;

    effect_target_get_pos(-1, v0, 0);
    copy_vec(v0, s->vecC10);

    v1[0] = 0.0f;
    v1[1] = effect_target_get_yaw(-1);
    {
        float *dst = s->vecBD0;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        copy_vec(v1, dst);
        copy_vec(v0, s->vecBE0);

        effect_target_set_org_mtx(-1, s->vecAD0);
        effect_target_make_scale_rot_mtx(-1, s->vecAD0, v1);
    }

    copy_vec(s->vecBE0, s->vecB00);

    effect_target_set_visible_appear(-1, 1);
    effect_target_set_visible(-1, 0);

    s->wE1C = 0;
    s->fE08 = v1[1];
    s->fE04 = 0.0f;
    s->fE00 = 0.0f;
    g_caster_motion_seq_done = 1;
    g_gate_motion_seq_done = 1;
}
