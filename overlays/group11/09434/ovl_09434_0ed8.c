#include "color_track.h"
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x80];
    float mat80[16];
    u8 padc0[0x4];
    float fc4;
    u8 padc8[0x8];
    float posd0[4];
    u8 pade0[0x24];
    void *f104;
    u8 pad108[0x8];
    void *f110;
    u8 pad114[0x12];
    u8 f126;
    u8 pad127[0x9];
} SubObj9434;

typedef struct {
    SubObj9434 objs[9];
    float posab0[4];
    float posac0[4];
    ColorTrack subad0;
    u8 subb70[0x40];
    u8 subbb0[0x40];
    u8 subbf0[0x60];
    u8 subc50[0x40];
    float fc90;
    float fc94;
    int fc98;
    int fc9c;
    int fca0;
    int fca4;
    int done;
} Work9434_09434;

extern Work9434_09434 *g_scene_work;
extern u8 g_impact_success_sound_cmds[];
extern u8 g_impact_miss_sound_cmds[];
extern u8 effect_apply_damage_all[];

extern void *effect_target_get_handle(int);
extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_target_get_bone_mtx_unscaled(int, int, void *);
extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern int effect_target_set_gravity(int, int);
extern float vec3_distance_xz(void *, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern float bezier_eval_quad(float, float, float, float);
extern void effect_target_set_pos(int, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(void *, int);

void spiral_cut_afterimage_start(void)
{
    Work9434_09434 *w = g_scene_work;

    w->fc9c = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void spiral_cut_align_bone3_once(SubObj9434 *obj)
{
    float mat[16];

    effect_target_get_bone_pos(-1, 3, 0, obj->posd0);
    effect_target_get_bone_mtx_unscaled(-1, 3, obj->mat80);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, 1.5707964f);
    sceVu0MulMatrix(obj->mat80, obj->mat80, mat);
    obj->f104 = 0;
}

void spiral_cut_leap_start(void)
{
    float tmp[4];
    float v0[4];
    float v1[4];
    Work9434_09434 *w = g_scene_work;
    int i;
    float d;

    effect_target_get_pos(0, w->posac0, 3);
    v0[0] = 0.0f;
    v0[1] = effect_target_get_yaw(-1);
    v0[2] = 0.0f;
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = effect_target_get_width(0) + 10.0f;
    vec3_add_rotated_offset(v0, w->posac0, v1);

    w->fc98 = 50;
    {
        SubObj9434 *obj = &w->objs[5];
        int k = 28;
        for (i = 0; i < 4; i++, obj++, k += 2) {
            float spd = (op_random(0.2f) + 1.0f) * 0.075f;
            particle_mgr_start(g_mgr, obj, 2, k, 0, 0, spd);
            obj->f104 = (void *)spiral_cut_align_bone3_once;
            obj->f126 = 2;
        }
    }

    w->fca0 = effect_target_set_gravity(-1, 0);
    effect_target_get_pos(-1, tmp, 3);
    d = vec3_distance_xz(tmp, w->posac0);
    if (d > 100.0f) {
        if (d < 200.0f) {
            float t = (d - 100.0f) / 100.0f;
            w->fc90 = (1.0f - t) * 0.0f + t * 30.0f;
        } else {
            w->fc90 = 30.0f;
        }
    } else {
        w->fc90 = 0.0f;
    }

    effect_screen_fade_gray_start(w->subb70, 20, 0, 1.0f, 0.5f);
}

void spiral_cut_leap_update(void)
{
    float pos[4];
    Work9434_09434 *w = g_scene_work;
    float t;
    int i;

    if (w->fc98 > 0) {
        w->fc98--;
    }
    t = (float)w->fc98 / 50.0f;
    for (i = 0; i < 3; i++) {
        float d = w->posac0[i] - w->posab0[i];
        pos[i] = w->posab0[i] + curve_blend_5pt(d, d * 0.9f, d * 0.65f, d * 0.3, 0.0f, t);
    }
    pos[1] = w->posab0[1];
    if (w->fc98 < 23) {
        pos[1] += bezier_eval_quad(0.0f, w->fc90, 0.0f, (float)w->fc98 / 23.0f);
    }
    effect_target_set_pos(-1, pos);
}

void spiral_cut_impact_start(void)
{
    Work9434_09434 *w = g_scene_work;
    int idx;
    void *tbl;
    SubObj9434 *obj;
    ColorTrack *p;

    if (w->fca4 != 0) {
        idx = 0;
        tbl = g_impact_success_sound_cmds;
    } else {
        idx = 4;
        tbl = g_impact_miss_sound_cmds;
    }
    obj = &w->objs[idx];
    particle_mgr_start(g_mgr, obj, idx, 0, 2, effect_apply_damage_all, 0.15f);
    effect_target_get_pos(0, obj->posd0, 6);
    obj->fc4 = w->fc94;
    if (MsGetBattleScene() == 0x018B0046) {
        obj->posd0[1] = w->posab0[1] - 0.5f;
    } else {
        obj->posd0[1] -= 0.5f;
    }
    effect_sound_seq_init(w->subc50, g_res_data, tbl);
    obj->f110 = w->subc50;

    p = &w->subad0;
    p->start[0] = p->start[1] = p->start[2] = p->start[3] = 0x80;
    p->end[2] = p->end[1] = p->end[0] = 0x80;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    effect_color_flash_start(p, 20);
    effect_target_set_gravity(-1, w->fca0);
    effect_screen_fade_gray_start(w->subbb0, 30, 35, 0.5f, 1.0f);
}

void spiral_cut_afterimage_fade(void)
{
    Work9434_09434 *w = g_scene_work;

    op_et_weapon_afterimage_fade(w->fc9c);
    w->fc9c = -1;
}
