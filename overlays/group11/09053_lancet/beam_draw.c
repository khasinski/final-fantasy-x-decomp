#include "ffx/types.h"
/* Update four rotating beam segments along the moving centerline. */
#include "vu0.h"
#include "rotating_beam.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
extern ShapeDrawWork g_shape_draw_work;
extern u8 g_beam_sound_seq[];
extern void sceVu0InterVectorXYZ(void *, const void *, const void *, float);
extern void *op_shape_draw(void *, ShapeDrawParams *);
extern float bezier_eval_quad(float, float, float, float);
extern float curve_blend_5pt(float, float, float, float, float, float);
extern void vec3_dir_to_pitch_yaw(float out[3], float from[3], float to[3]);
extern void mtx_rot_zxy(Matrix transform, float rotation[3]);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern void animated_trail_draw(AnimatedTrail *, EffectVec *, EffectVec *);
extern void effect_vec_copy(void *, void *), effect_task_free(void *);
extern int effect_sound_seq_update(void *);

static __inline__ void addPosition(float *out, float *left, float *right)
{
    OVL_ADD_XYZ_SPLIT_PAIR(out, left, right);
}

void lancet_beam_draw_task(void *task)
{
    Matrix object, view, projection, rotation, scale, basis;
    float center[4], position[4], offset[4], direction[4];
    Beam *beam = g_beam;
    BeamSegment *seg;
    float t, next;
    int i;

    if (beam->timer > 0)
        beam->timer--;
    t = beam->timer ? (float)beam->timer / 20.0f : 0.0f;
    sceVu0InterVectorXYZ(center, beam->start, beam->end, t);
    seg = beam->segments;
    center[1] -= bezier_eval_quad(0, 30, 0, t);
    next = (float)(beam->timer + 1) / 20.0f;
    sceVu0InterVectorXYZ(offset, beam->start, beam->end, next);
    offset[1] -= bezier_eval_quad(0, 30, 0, next);
    vec3_dir_to_pitch_yaw(direction, offset, center);
    sceVu0UnitMatrix(basis);
    mtx_rot_zxy(basis, direction);
    offset[0] = 0;
    offset[1] = curve_blend_5pt(0, 3, 8, 25, 0, t);
    offset[2] = 0;
    offset[3] = 1;
    effect_copy_screen_camera_mtx(view, projection);
    sceVu0UnitMatrix(scale);
    scale[0][0] = scale[1][1] = scale[2][2] = 0.05f;

    if (beam->timer) {
        float step = 0.15707964f;

        for (i = 0; i < 4; seg++, i++) {
            ShapeFrame *frame;
            ShapeDrawParams *draw = &g_shape_draw_work.draw;
            float angle;
            float *point;

            draw->matrix = object;
            draw->secondMatrix = 0;
            angle = seg->angle + step;
            if (angle > 3.1415927f)
                angle -= 6.2831855f;
            else if (angle < -3.1415927f)
                angle += 6.2831855f;
            seg->angle = angle;
            sceVu0UnitMatrix(rotation);
            sceVu0RotMatrixZ(rotation, rotation, seg->angle);
            sceVu0MulMatrix(rotation, basis, rotation);
            sceVu0ApplyMatrix(position, rotation, offset);
            addPosition(position, position, center);
            sceVu0ApplyMatrix(position, beam, position);
            addPosition(position, beam->origin, position);
            point = seg->position;
            MMI_COPY_LQ_A3_IN2(seg->position, position); /* DEBT(ORDER): the load names the destination too; without it the registers of the loop change (28 off) */
            MMI_COPY_SQ_A3(point);
            draw->color = seg->color.packed;
            sceVu0UnitMatrix(object);
            sceVu0ScaleVectorXYZ(object[0], object[0], seg->scale);
            sceVu0ScaleVectorXYZ(object[1], object[1], seg->scale);
            sceVu0ScaleVectorXYZ(object[2], object[2], seg->scale);
            sceVu0ApplyMatrix(object[3], projection, seg->position);
            sceVu0MulMatrix(object, view, object);

            frame = ShapePlayerTick(&seg->player);
            draw->packet = op_shape_draw((u8 *)seg->player.data + frame->offset, draw);
            animated_trail_draw(&seg->trail, (EffectVec *)scale, (EffectVec *)seg->position);
        }
        effect_vec_copy(g_beam_sound_seq, position);
        effect_sound_seq_update(g_beam_sound_seq);
    } else if (seg->trail.steps > 0) {
        for (i = 0; i < 4; i++, seg++) {
            seg->trail.steps /= 2;
            animated_trail_draw(&seg->trail, (EffectVec *)scale, (EffectVec *)seg->position);
        }
    } else {
        effect_task_free(task);
    }
}
