#include "p8_motion.h"
#include "p8_types.h"
#include "common.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    P8PObj objs[3];     /* 0x000..0x38F */
    u8 pad390[0x30];
    P8Vec vec3C0;        /* 0x3C0 */
    s32 w3D0;           /* 0x3D0 */
    float f3D4;         /* 0x3D4 */
    s32 w3D8;
    s32 w3DC;
    P8Vec vec3E0;        /* 0x3E0 */
    P8Vec vec3F0;        /* 0x3F0 */
    u8 sub400[0x40];    /* 0x400 */
    u8 sub440[0x40];    /* 0x440 */
    u8 sub480[0x40];    /* 0x480 */
    u8 sub4C0[0x40];    /* 0x4C0 */
    u8 sub500[0x40];    /* 0x500 */
    s32 w540;           /* 0x540 */
    s32 w544;           /* 0x544 */
    s32 w548;           /* 0x548 */
    s32 w54C;           /* 0x54C */
    s32 w550;           /* 0x550 */
    s32 state;          /* 0x554 */
    s32 done;           /* 0x558 */
} Work62B0_09249;

extern Work62B0_09249 *g_scene_work;
extern u8 g_spawn_sound_cmds[];
extern u8 g_arrival_sound_cmds[];
extern u8 effect_apply_damage_all[];
extern u8 g_impact_sound_cmds[];
extern P8Motion g_actor_motion_seq;

extern void rising_actor_spawn(void);
extern void effect_screen_fade_gray_start(void *, float, float, s32, s32);
extern P8PObj *particle_mgr_start(void *, void *, s32, float, s32, s32, void *);
extern void effect_sound_seq_init(void *, void *, void *);
extern float bezier_eval_cubic(float, float, float, float, float);
extern struct Chr *effect_target_get_handle(s32);
extern void effect_motion_seq_end(P8Motion *, s32);
extern void effect_chr_dispose_with_mgrp(s32);
extern void rising_actor_emit_particles(void);
extern int effect_motion_seq_update(P8Motion *);

void rising_actor_main_task(void)
{
    Work62B0_09249 *s4 = g_scene_work;
    s32 st;

    switch (s4->state) {
    case 0:
        {
            P8PObj *obj;

            rising_actor_spawn();
            effect_screen_fade_gray_start(s4->sub400, 1.0f, 0.3f, 30, 0);
            obj = &s4->objs[2];
            particle_mgr_start(g_particle_mgr, obj, 2, 0.035f, 0, 0, 0);
            MMI_COPY_VEC_A3(&obj->trans, &s4->vec3F0);
            obj->rot.v.y = s4->f3D4;
            obj->trans.v.y -= 70.0f;
            effect_sound_seq_init(s4->sub480, &g_effect_oef2_data, g_spawn_sound_cmds);
            obj->attachment = s4->sub480;

            particle_mgr_start(g_particle_mgr, &s4->objs[0], 0, 0.03f, 125, 0, 0);
            MMI_COPY_VEC_A3(&s4->objs[0].trans, &s4->vec3F0);
            s4->objs[0].rot.v.y = s4->f3D4;
            s4->objs[0].offset.v.z = -3.0f;
            s4->objs[0].trans.v.y -= 1.5f;
            effect_sound_seq_init(s4->sub500, &g_effect_oef2_data, g_arrival_sound_cmds);
            s4->objs[0].attachment = s4->sub500;

            obj = &s4->objs[1];
            particle_mgr_start(g_particle_mgr, obj, 1, 0.5f, 189, 0, effect_apply_damage_all);
            effect_target_get_pos(0, &obj->trans, 0);
            obj->rot.v.y = s4->f3D4;
            obj->trans.v.y -= 1.0f;
            effect_sound_seq_init(s4->sub4C0, &g_effect_oef2_data, g_impact_sound_cmds);
            obj->attachment = s4->sub4C0;

            s4->w544 = 80;
            s4->w548 = 45;
            s4->state = 1;
        }
        break;
    case 1:
        {
            s32 n = 80;
            s4->w540 = ((n - s4->w544) << 7) / n;
            if (s4->w544 > 0) {
                if (s4->w548 > 0) {
                    s4->w548--;
                } else {
                    s4->w544--;
                    s4->vec3E0.v.y = bezier_eval_cubic(s4->vec3F0.v.y, s4->vec3F0.v.y, s4->vec3F0.v.y - 5.0f, s4->vec3F0.v.y - 50.0f, (float)s4->w544 / 80.0f);
                }
            } else {
                s4->w54C = 70;
                s4->state = 2;
            }
        }
        break;
    case 2:
        if (--s4->w54C <= 0) {
            Ch_SetTransparent(effect_target_get_handle(1), 0.0f, 24);
            s4->w550 = 25;
            s4->state = 3;
        }
        break;
    case 3:
        s4->w550--;
        s4->w540 = (s4->w550 << 7) / 25;
        if (s4->w550 <= 0) {
            effect_motion_seq_end(&g_actor_motion_seq, 0);
            Ch_Dispose(effect_target_get_handle(1));
            effect_chr_dispose_with_mgrp(12308);
            effect_screen_fade_gray_start(s4->sub440, 0.3f, 1.0f, 30, 10);
            s4->done = 1;
            s4->state = 4;
        }
        break;
    case 4:
        break;
    }

    st = s4->state;
    if (st != 0 && st != 4) {
        rising_actor_emit_particles();
    }
    MMI_COPY_VEC_A3(&s4->vec3C0, &s4->vec3E0);
    effect_motion_seq_update(&g_actor_motion_seq);
}
