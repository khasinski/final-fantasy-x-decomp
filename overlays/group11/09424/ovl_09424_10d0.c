#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    s32 w00;
    s32 count;
} Hdr628;

typedef struct {
    s32 w00;
    s32 w04;
    s32 w08;
} Item81F0;

extern Hdr628 g_targets;
extern Item81F0 g_target_hit_states[];

extern s32 effect_target_get_chr_id(s32);
extern void effect_apply_damage(s32, s32);
extern void desperado_get_muzzle_mtx(void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

s32 desperado_is_target_in_arc(s32 a0);

void desperado_hit_scan_task(void)
{
    Item81F0 *s1 = g_target_hit_states;
    s32 i;

    for (i = 0; i < g_targets.count; i++, s1++) {
        if (s1->w00 > 0) {
            s1->w00--;
        } else if (s1->w08 == 0) {
            if (desperado_is_target_in_arc(i) == 1) {
                s1->w08 = 1;
            }
        } else if (s1->w04 > 0) {
            s1->w04--;
            if (s1->w04 == 0) {
                effect_apply_damage(effect_target_get_chr_id(i), 0);
            }
        }
    }
}

s32 desperado_is_target_in_arc(s32 a0)
{
    float m00[16];
    Vec4 v40;
    Vec4 v50;
    Vec4 v60;
    Vec4 v70;
    double d;

    desperado_get_muzzle_mtx(m00);
    v50.x = 0.0f;
    v50.y = 0.0f;
    v50.z = -1000.0f;
    v50.w = 1.0f;
    sceVu0ApplyMatrix(&v50, m00, &v50);
    desperado_get_muzzle_pos(&v40);
    vec3_dir_to_pitch_yaw(&v60, &v40, &v50);
    effect_target_get_pos(a0, &v50, 0);
    vec3_dir_to_pitch_yaw(&v70, &v40, &v50);
    d = (double)(v60.y - v70.y);
    if (d < 0.0) {
        d = 0.0 - d;
    }
    return d < 0.6283185482025146;
}
