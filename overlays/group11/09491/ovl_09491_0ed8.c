#include "color_track.h"
#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0xC4];
    float fc4;
    u8 padc8[0x8];
    float posd0[4];
    u8 pade0[0x30];
    void *f110;
    u8 pad114[0x1C];
} SubObj9491;

typedef struct {
    SubObj9491 objs[5];
    u_long128 pos5f0;
    u_long128 pos600;
    u_long128 pos610;
    u_long128 pos620;
    ColorTrack sub630;
    u8 sub6d0[0x40];
    u8 sub710[0x40];
    u8 sub750[0x60];
    u8 sub7b0[0x40];
    float f7f0;
    int f7f4;
    int f7f8;
    int f7fc;
    int f800;
    int done;
} Work9491_09491;

extern Work9491_09491 *g_work;
extern u8 g_698[];
extern u8 g_6b0[];
extern u8 effect_apply_damage_all[];

extern float effect_target_get_width(int);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void *effect_target_get_handle(int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern void effect_target_set_pos(int, void *);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_color_flash_start(void *, int);

void spiral_cut_uw_approach_start(void)
{
    float v0[4];
    float v1[4];
    Work9491_09491 *w = g_work;

    effect_target_get_pos(0, &w->pos600, 0);
    v0[0] = 0.0f;
    v0[1] = effect_target_get_yaw(-1);
    v0[2] = 0.0f;
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = effect_target_get_width(0) + 3.0f;
    vec3_add_rotated_offset(v0, &w->pos600, v1);

    {
        /* DEBT(REG): Use a0 for the first position copy. */
        MMI_COPY_VEC_A3((&w->pos610), &w->pos5f0);
    }
    {
        /* DEBT(REG): Use v1 for the second position copy. */
        MMI_COPY_VEC_A3((&w->pos620), &w->pos600);
    }
    w->f7f8 = 30;
    w->f7f4 = 30;
    w->f7fc = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
    effect_screen_fade_gray_start(w->sub6d0, 20, 0, 1.0f, 0.5f);
}

void spiral_cut_uw_move_update(void)
{
    float pos[4];
    Work9491_09491 *w = g_work;
    float t;
    float *p610;
    float *p620;
    int i;

    if (w->f7f4 > 0) {
        w->f7f4--;
    }
    t = (float)w->f7f4 / (float)w->f7f8;
    p610 = (float *)&w->pos610;
    p620 = (float *)&w->pos620;
    for (i = 0; i < 3; i++) {
        float d = p620[i] - p610[i];
        pos[i] = p610[i] + curve_blend_5pt(d, d * 0.9f, d * 0.2f, d * 0.05f, 0.0f, t);
    }
    effect_target_set_pos(-1, pos);
}

void spiral_cut_uw_impact_start(void)
{
    Work9491_09491 *w = g_work;
    int idx;
    void *tbl;
    SubObj9491 *obj;
    ColorTrack *p;

    if (w->f800 != 0) {
        idx = 1;
        tbl = g_698;
    } else {
        idx = 3;
        tbl = g_6b0;
    }
    obj = &w->objs[idx];
    particle_mgr_start(g_mgr, obj, idx, 0, 2, effect_apply_damage_all, 0.15f);
    effect_target_get_pos(0, obj->posd0, 4);
    obj->fc4 = w->f7f0;
    effect_sound_seq_init(w->sub7b0, g_res_data, tbl);
    obj->f110 = w->sub7b0;

    p = &w->sub630;
    p->start[0] = p->start[1] = p->start[2] = p->start[3] = 0x80;
    p->end[2] = p->end[1] = p->end[0] = 0x80;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    effect_color_flash_start(p, 20);
    effect_screen_fade_gray_start(w->sub710, 30, 35, 0.5f, 1.0f);
}

void spiral_cut_uw_return_start(void)
{
    Work9491_09491 *w = g_work;

    {
        void *d1 = &w->pos610;
        MMI_COPY_VEC_A3(d1, &w->pos600);
    }
    {
        void *d2 = &w->pos620;
        MMI_COPY_VEC_A3(d2, &w->pos5f0);
    }
    {
        int c;
        c = 30;
        w->f7f8 = c;
        w->f7f4 = c;
    }
}

void spiral_cut_afterimage_fade(void)
{
    Work9491_09491 *w = g_work;

    op_et_weapon_afterimage_fade(w->f7fc);
    w->f7fc = -1;
}
