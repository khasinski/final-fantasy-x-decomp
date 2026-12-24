#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

#include "../../types/Sub260.h"

#include "../../types/Ovl09494Work_09437.h"

extern u8 g_particle_mgr[];
extern Ovl09494Work_09437 *g_scene_work;

extern void *effect_target_get_handle(int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_width(int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void blitz_ace_afterimage_start(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    w->w1F14 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void blitz_ace_afterimage_fade(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    op_et_weapon_afterimage_fade(w->w1F14);
    w->w1F14 = -1;
}

void blitz_ace_uw_dash_start(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    Sub260 *s = &w->s260;

    particle_mgr_start(g_particle_mgr, s, 2, 0, 0, 0, 0.0149999997f);
    copy_vec(&s->vD0, &w->v1C10);
    s->fC4 = w->f1F10;
    s->vD0.y -= 0.5f;
    w->v1B90.x = 0.0f;
    w->v1B90.y = w->f1F10;
    w->v1B90.z = 0.0f;
    w->v1B90.w = 0.0f;
    effect_target_make_scale_rot_mtx(-1, w->f1B50, &w->v1B90);
    copy_vec(&w->v1B80, &w->v1C10);
    copy_vec(&w->v1BA0, &w->v1C10);
    effect_target_set_org_mtx(-1, w->f1B50);
    effect_screen_fade_gray_start(w->f1DD0, 30, 0, 1.0f, 0.5f);
}

void blitz_ace_uw_approach_target(void)
{
    Ovl09494Work_09437 *w = g_scene_work;
    Vec4 rot;
    Vec4 off;

    rot.x = 0.0f;
    rot.y = w->f1F10;
    rot.z = 0.0f;
    off.x = 0.0f;
    off.y = 0.0f;
    off.z = effect_target_get_width(0) + 35.0f;
    effect_target_get_pos(0, &w->v1C20, 0);
    vec3_add_rotated_offset(&rot, &w->v1C20, &off);
    copy_vec(&w->v1BA0, &w->v1C20);
}
