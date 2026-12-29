/* Effect 09178 (Osmose, Mana Spring): sets up the flight of the absorbed energy: a particle part with sounds at the
 * target and a curved path with random bends from there to the caster, flown in 12 frames. In 09178 the flight task
 * in families/drain/beam_flight.c calls it when its start delay is over, and the init is families/drain/beam_scene_init.c. Also used
 * by 09179 (Osmose under water) and 09535 (Osmose Fury). */
#include "families/drain/beam_projectile.h"

#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "osmose_resources.h"
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

extern u8 g_beam_sound_cmds[];

extern float effect_target_get_ground_y(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void animated_trail_init(AnimatedTrail *, ShapeAnimation *, float *);

void drain_beam_launch_setup(BeamWork *work)
{
    sceVu0FMATRIX mat;
    sceVu0FVECTOR p0;
    sceVu0FVECTOR p1;
    sceVu0FVECTOR off;
    sceVu0FVECTOR rot;
    float dx;
    float dy;
    float dz;
    float fy;

    effect_target_get_pos(work->target, p0, 5);
    effect_target_get_pos(-1, p1, 5);
    particle_mgr_start(&g_ovl_mgr, &work->projectile, 0, 0.06f, 0, 16, particle_apply_damage);
    MMI_COPY_VEC_A3(work->projectile.trans.f, p0);
    work->projectile.rot.v.y = effect_target_get_yaw(0);
    work->projectile.param.chr = effect_target_get_chr_id(work->target);
    effect_sound_seq_init(work->attachment, &g_ovl_res, g_beam_sound_cmds);
    work->projectile.attachment = work->attachment;

    dx = (p1[0] - p0[0]) / 3.0f;
    dy = (p1[1] - p0[1]) / 3.0f;
    dz = (p1[2] - p0[2]) / 3.0f;
    MMI_COPY_VEC_A3(work->control[0].f, p0);

    off[0] = op_random(40.0f);
    off[1] = op_random_p(20.0f);
    off[2] = 0.0f;
    off[3] = 1.0f;
    vec3_dir_to_pitch_yaw(rot, p0, p1);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, rot[1]);
    sceVu0ApplyMatrix(off, mat, off);

    {
        float *vp = work->control[1].f;
        vp[0] = p0[0] + dx + off[0];
        vp[1] = p0[1] + dy + off[1];
        vp[2] = p0[2] + dz + off[2];
        vp[3] = 1.0f;
        fy = effect_target_get_ground_y(work->target);
        if (vp[1] > fy) {
            vp[1] = fy - 1.0f;
        }

        vp = work->control[2].f;
        vp[0] = p0[0] + (dx + dx) - off[0];
        vp[1] = p0[1] + (dy + dy) - off[1];
        vp[2] = p0[2] + (dz + dz) - off[2];
        vp[3] = 1.0f;
    }
    MMI_COPY_VEC_A3(work->control[3].f, p1);

    work->t = 0.0f;
    work->dt = 1.0f / 12.0f;
    work->flightFrames = 12;
    work->flightDelay = 16;
    {
        struct ShapeAnimation *animation = *particle_mgr_get_shape_anim(&g_ovl_mgr, 4);
        animated_trail_init(&work->trail, animation, p0);
    }
    work->trail.startColor.rgba[3] = 64;
    work->trail.startColor.rgba[2] = 64;
    work->trail.startColor.rgba[1] = 64;
    work->trail.startColor.rgba[0] = 64;
    work->trail.spacing = 0.5f;
    work->trail.steps = 128;
}
