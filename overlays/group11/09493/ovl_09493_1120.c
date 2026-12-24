#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xF60];
    u8 fF60[0x10];
    u_long128 vF70;
    u8 padF80[0x20];
    u_long128 vFA0;
    float fFB0[4];
    u8 fFC0[0x4750];
    float f5710;
    u8 pad5714[0x0C];
    int w5720;
    int w5724;
    int w5728;
} Ovl09493Work_1120;

extern Ovl09493Work_1120 *g_scene_work;

extern void *effect_target_get_handle(int);
extern void effect_targets_get_center_pos(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void vec3_distance(void *, void *);

void energy_rain_uw_plan_swim_back(void)
{
    struct {
        u_long128 sp00;
        float sp10[4];
        float sp20[4];
    } s;
    Ovl09493Work_1120 *s0 = g_scene_work;

    MMI_COPY_VEC_A3(&s.sp00, &s0->vF70);
    s.sp20[0] = 0.0f;
    s.sp20[1] = s0->f5710;
    s.sp10[1] = -10.0f;
    s.sp10[2] = 30.0f;
    s.sp10[3] = 1.0f;
    s.sp20[2] = 0.0f;
    s.sp20[3] = 0.0f;
    s.sp10[0] = 0.0f;
    vec3_add_rotated_offset(s.sp20, &s.sp00, s.sp10);
    s0->fFB0[1] = s0->f5710;
    vec3_distance(s0->fF60, &s.sp00);
    {
        int n = 60;
        u_long128 *dst = &s0->vFA0;
        MMI_COPY_VEC_A3(dst, &s.sp00);
        s0->w5720 = n;
        s0->w5724 = n;
    }
    effect_targets_get_center_pos(s0->fFC0);
    vec3_dir_to_pitch_yaw(s0->fFB0, &s.sp00, s0->fFC0);
    s0->w5728 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
