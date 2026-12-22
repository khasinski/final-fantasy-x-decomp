#include "ffx/types.h"
/* Update four rotating beam segments along the moving centerline. */
#include "vu0.h"
#include "rotating_beam.h"

#include "ovl_resident.h"
extern ShapeDrawWork D_01B007A0;
extern u8 D_01B05B60[];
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
    __asm__ volatile (
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)"
        : : "r"(left), "r"(right) : "memory");
    __asm__ volatile("vadd.xyz $vf1, $vf1, $vf2");
    __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(out) : "memory");
}

void func_01B00F30(void *task)
{
    Matrix object, view, projection, rotation, scale, basis;
    float center[4], position[4], offset[4], direction[4];
    Beam *beam = D_01B05B58;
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
        BeamSegment *cursor;
        float *z_axis = object[2];
        float step = 0.15707964f;
        float *rotation_base = rotation[0];

        i = 3;
        cursor = seg;
        for (; i >= 0; seg++, i--, cursor++) {
            BeamSegment *active = cursor;
            ShapeFrame *frame;
            /* DEBT(REG): Keep the segment position in $20 across the transform and trail callbacks. */
            register float *point __asm__("$20");
            float angle = active->angle + step;
            D_01B007A0.draw.matrix = object;
            D_01B007A0.draw.secondMatrix = 0;
            if (angle > 3.1415927f)
                angle -= 6.2831855f;
            else if (angle < -3.1415927f)
                angle += 6.2831855f;
            active->angle = angle;
            sceVu0UnitMatrix(rotation_base);
            sceVu0RotMatrixZ(rotation_base, rotation_base, active->angle);
            sceVu0MulMatrix(rotation_base, basis, rotation_base);
            sceVu0ApplyMatrix(position, rotation_base, offset);
            addPosition(position, position, center);
            sceVu0ApplyMatrix(position, beam, position);
            addPosition(position, beam->origin, position);
            point = active->position;
            /* DEBT(ORDER): Materialize the destination address before copying the transformed position. */
            __asm__("" : "+r"(point));
            MMI_COPY_LQ_A3(active->position, position);
            MMI_COPY_SQ_A3(point);
            D_01B007A0.draw.color.word = active->color.packed;
            sceVu0UnitMatrix(object);
            sceVu0ScaleVectorXYZ(object[0], object[0], active->scale);
            sceVu0ScaleVectorXYZ(object[1], object[1], active->scale);
            sceVu0ScaleVectorXYZ(z_axis, z_axis, active->scale);
            sceVu0ApplyMatrix(object[3], projection, active->position);
            sceVu0MulMatrix(object, view, object);

            frame = ShapePlayerTick(&seg->player);
            D_01B007A0.draw.packet = op_shape_draw((u8 *)seg->player.data + frame->offset, &D_01B007A0.draw);
            animated_trail_draw(&seg->trail, (EffectVec *)scale, (EffectVec *)point);
        }
        /* DEBT(FAKE): Two extra uses of the Z-axis address around the sequence-state copy raise its allocation
         * priority above the hoisted Y-axis address, so the Z axis keeps $fp and the Y axis is spilled. */
        __asm__("" : : "r"(z_axis));
        effect_vec_copy(D_01B05B60, position);
        __asm__("" : : "m"(D_01B05B60[0]));
        effect_sound_seq_update(D_01B05B60);
    } else if (seg->trail.steps > 0) {
        for (i = 0; i < 4; i++, seg++) {
            seg->trail.steps /= 2;
            animated_trail_draw(&seg->trail, (EffectVec *)scale, (EffectVec *)seg->position);
        }
    } else {
        effect_task_free(task);
    }
}
