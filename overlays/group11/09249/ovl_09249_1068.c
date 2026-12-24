#include "p8_motion.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x4];
    s32 w04;
    u8 pad08[0xD];
    u8 b15;
    u8 pad16[0xAE];
    void *pC4;
} Obj5E8;

typedef struct {
    u8 pad00[0x390];
    u8 sub390[0x40];
    s32 w3D0;
    float f3D4;
    s32 w3D8;
    s32 w3DC;
    Vec4 vec3E0;
    Vec4 vec3F0;
} Work62B0_09249_1068;

extern Work62B0_09249_1068 *g_scene_work;
extern Obj5E8 g_targets;
extern P8Motion g_actor_motion_seq;
extern const P8MotCmd g_actor_motion_cmds[];

extern void *effect_chr_alloc_with_mgrp(s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern void effect_motion_seq_init_sys(int, P8Motion *, const P8MotCmd *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);

void rising_actor_spawn(void)
{
    Work62B0_09249_1068 *s1 = g_scene_work;
    Obj5E8 *s0 = &g_targets;
    void *id;
    float ang;

    id = effect_chr_alloc_with_mgrp(12308);
    s0->b15 = 32;
    s0->pC4 = id;
    Ch_EnClip(id, 0);
    {
        s32 next = s0->w04;
        s1->w3D0 = 0;
        s0->w04 = next + 1;
    }
    ang = effect_target_get_yaw(0) + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s1->w3D8 = 0;
    s1->w3DC = 0;
    s1->f3D4 = ang;
    effect_target_get_pos(0, &s1->vec3F0, 0);
    s1->vec3F0.y -= 20.0f;
    MMI_COPY_VEC_A3(&s1->vec3E0, &s1->vec3F0);
    s1->vec3E0.y -= 50.0f;
    effect_target_set_org_mtx(1, s1->sub390);
    effect_target_make_scale_rot_mtx(1, s1->sub390, &s1->w3D0);
    effect_motion_seq_init_sys(1, &g_actor_motion_seq, g_actor_motion_cmds);
}

void rising_actor_emit_particles(void)
{
    Work62B0_09249_1068 *s1 = g_scene_work;
    AnimatedParticleSlot *s0 = animated_particle_pool_alloc();

    if (s0 != 0) {
        shape_player_init(&s0->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        MMI_COPY_VEC_A3(&s0->pos, &s1->vec3E0);
        s0->pos[0] += op_random(4.0f);
        s0->pos[1] += op_random(4.0f);
        s0->pos[2] += op_random(4.0f);
        s0->velocity[0] = op_random(0.001f);
        s0->velocity[1] = -op_random_p(0.001f);
        s0->velocity[2] = op_random(0.001f);
        s0->angle = 0.0f;
        s0->acceleration[0] = 0.0f;
        s0->acceleration[1] = op_random(0.005f) + (-0.01f);
        s0->acceleration[2] = 0.0f;
        s0->accelerationScale = 1.0f;
        {
            float sz = (op_random(0.3f) + 0.7f) * 0.01f;
            s0->scaleFrame = 0;
            s0->life = 24;
            s0->colorDuration = 24;
            s0->scaleFactor = 0.5f;
            s0->scaleDuration = 24;
            s0->endColor.rgba[3] = 0;
            s0->baseScale = sz;
        }
    }
}
