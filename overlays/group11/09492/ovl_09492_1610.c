#include "scene.h"
#include "target_geometry.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

#define COPY_VEC4(dst, src) do { \
    MMI_COPY_VEC_A3(dst, src); \
} while (0)

#define COPY_VEC4_B(dst, src) do { \
    MMI_COPY_VEC_A3(dst, src); \
} while (0)

static inline float TargetClearance(float radius)
{
    /* DEBT(REG): Load the extra clearance in f1 after the radius call. */
    register float extra __asm__("$f1") = 7.0f;
    return radius + extra;
}

static inline float ArenaRadius(void)
{
    float radius = 100.0f;
    /* DEBT(ORDER): Materialize the limit at the first distance comparison. */
    __asm__("" : "+f"(radius));
    return radius;
}

typedef struct {
    float pivot[4];
    float target[4];
    float position[4];
    float nextTarget[4];
    float rotation[4];
    float nextRotation[4];
    float offset[4];
    float center[4];
    float intersection[4];
} MotionVectors;

#define FRAME_VECTOR(field) ({ \
    register MotionVectors *frame __asm__("$29"); \
    /* DEBT(FAKE): Assumes EE GCC places the local MotionVectors at sp. */ \
    __asm__("" : "=r"(frame)); \
    frame->field; \
})

extern void slice_dice_select_preset_waypoint(TargetMotion_09492 *);
extern float effect_target_get_width(int);

void slice_dice_compute_dash_path(TargetMotion_09492 *motion)
{
    MotionVectors vectors;
    /* DEBT(REG): Keep the selected target in s2 across position queries. */
    register int targetId __asm__("$18");
    int flag;
    float dist;
    float *target;
    /* DEBT(REG): Preserve the rotation vector in s4 across transforms. */
    register float *rotation __asm__("$20");

    if (motion->preset != -1) {
        slice_dice_select_preset_waypoint(motion);
        return;
    }

    if (motion->next >= motion->count) {
        targetId = motion->targets[motion->next - 1];
    } else {
        targetId = motion->targets[motion->next];
    }

    COPY_VEC4(vectors.pivot, motion->pivot);
    target = vectors.target;
    effect_target_get_pos(targetId, target, 0);
    rotation = vectors.rotation;
    vec3_dir_to_pitch_yaw(rotation, vectors.pivot, target);
    vectors.rotation[0] = 0.0f;
    vectors.rotation[2] = 0.0f;

    if (motion->next + 1 < motion->count) {
        int next = motion->targets[motion->next + 1];
        if (targetId != next) {
            double diff;
            effect_target_get_pos(next, vectors.nextTarget, 0);
            vec3_dir_to_pitch_yaw(vectors.nextRotation, vectors.pivot, vectors.nextTarget);
            vectors.nextRotation[1] = angle_unwrap_signed(vectors.rotation[1], vectors.nextRotation[1]);
            diff = (double)(vectors.nextRotation[1] - vectors.rotation[1]);
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff < 0.3490658700466156) {
                if (vectors.rotation[1] <= vectors.nextRotation[1]) {
                    motion->side = 0;
                } else {
                    motion->side = 1;
                }
            } else {
                if (vectors.rotation[1] <= vectors.nextRotation[1]) {
                    motion->side = 1;
                } else {
                    motion->side = 0;
                }
            }
        } else if (motion->next == 0) {
            int r = MsRnd() & 1;
            if (r == 0) {
                motion->side = 1;
            } else {
                motion->side = 0;
            }
        }
    } else if (motion->next == 0) {
        if ((MsRnd() & 1) == 0) {
            motion->side = 1;
        } else {
            motion->side = 0;
        }
    }

    {
        float *position = vectors.position;
        /* DEBT(REG): Hold the working position in s7 across both side tests. */
        register float *approach __asm__("$23") = position;
        float *offset;
        /* DEBT(REG): Keep the center in s5 across distance queries. */
        register float *center __asm__("$21");
        /* DEBT(ORDER): Prepare the destination before loading the target position. */
        COPY_VEC4_B(approach, target);
        {
            float d = TargetClearance(effect_target_get_width(targetId));
            if (motion->side != 0) {
                d = -d;
            }
            vectors.offset[0] = d;
            {
                float one = 1.0f;
                /* DEBT(ORDER): Load the homogeneous coordinate before forming the offset address. */
                __asm__ volatile("" : "+r"(approach), "+f"(one));
                offset = vectors.offset;
                vectors.offset[1] = 0.0f;
                {
                    float *a0 = rotation;
                    /* DEBT(ORDER): Prepare rotation after offset[1]=0.0f before storing the homogeneous coordinate. */
                    __asm__("" : "+r"(a0) : "r"(offset), "m"(vectors.offset[1]));
                    vectors.offset[3] = one;
                    {
                        float *a1 = approach;
                        vectors.offset[2] = 0.0f;
                        /* DEBT(ORDER): Keep a1 and offset ordered after all offset components are stored. */
                        __asm__("" : "+r"(offset), "+r"(a1) :  : "memory");
                        vec3_add_rotated_offset(a0, a1, offset);
                    }
                }
            }
        }

        /* DEBT(ORDER): Separate the transform from the flag reset. */
        __asm__("");
        flag = 0;
        /* DEBT(ORDER): Reset the flag before fetching the center. */
        __asm__("");
        center = vectors.center;
        effect_get_map_center(center);
        {
            int limitRadius = motion->limitRadius;
            int _c1 = 1;
            /* DEBT(ORDER): Load the radius limit flag before comparing it with one. */
            __asm__("" : "+r"(_c1) : "r"(limitRadius));
            if (limitRadius == _c1 && vec3_distance_xz(center, position) > ArenaRadius()) {
                float f20;
                COPY_VEC4(position, target);
                {
                    float d = TargetClearance(effect_target_get_width(targetId));
                    if (motion->side == 0) {
                        d = -d;
                    }
                    vectors.offset[0] = d;
                    /* DEBT(ORDER): Write the reversed X offset before clearing Y and Z. */
                    __asm__("");
                    f20 = 1.0f;
                    vectors.offset[1] = 0.0f;
                    vectors.offset[2] = 0.0f;
                    vectors.offset[3] = f20;
                }
                vec3_add_rotated_offset(rotation, approach, FRAME_VECTOR(offset));
                if (vec3_distance_xz(center, approach) > 100.0f) {
                    COPY_VEC4(position, target);
                    {
                        /* DEBT(REG): Pass the target in a0 before clearing the offset. */
                        register int radiusTarget __asm__("$4") = targetId;
                        vectors.offset[0] = 0.0f;
                        vectors.offset[1] = 0.0f;
                        {
                            float r = effect_target_get_width(radiusTarget);
                            float s7 = 7.0f;
                            float *a0 = FRAME_VECTOR(rotation);
                            vectors.offset[3] = f20;
                            /* DEBT(ORDER): Keep the returned radius live while loading clearance and rotation. */
                            __asm__("" : "+r"(a0), "+f"(s7) : "f"(r) : "memory");
                            vectors.offset[2] = r + s7;
                            vec3_add_rotated_offset(a0, position, offset);
                        }
                    }
                    {
                        float *a0 = FRAME_VECTOR(center);
                        /* DEBT(ORDER): Materialize the center before passing position. */
                        __asm__("" : "+r"(position) : "r"(a0));
                        dist = vec3_distance_xz(a0, position);
                    }
                    if (dist > 100.0f) {
                        slice_dice_uw_intersect_arena(vectors.intersection, vectors.pivot, position);
                        vectors.position[0] = vectors.intersection[0];
                        vectors.position[2] = vectors.intersection[2];
                        vectors.offset[0] = 0.0f;
                        vectors.offset[1] = 0.0f;
                        vectors.offset[2] = 10.0f;
                        vectors.offset[3] = f20;
                        vec3_add_rotated_offset(rotation, position, offset);
                    } else if (dist > 90.0f) {
                        vectors.offset[0] = 0.0f;
                        vectors.offset[1] = 0.0f;
                        vectors.offset[2] = 10.0f;
                        vectors.offset[3] = f20;
                        vec3_add_rotated_offset(rotation, position, offset);
                    }
                    flag = 1;
                } else {
                    if (motion->side == 0) {
                        motion->side = 1;
                    } else {
                        motion->side = 0;
                    }
                }
            }
        }

        COPY_VEC4_B(motion->approach, approach);
        if (flag == 0) {
            float f20;
            {
                float *a0 = rotation;
                float *a2 = position;
                f20 = 1.0f;
                vec3_dir_to_pitch_yaw(a0, vectors.pivot, a2);
            }
            {
                float *destination;
                destination = motion->destination;
                {
                    float m32 = -32.0f;
                    {
                        float *a2 = vectors.offset;
                        *(float *)&vectors.offset[3] = f20;
                        {
                            float *a0 = rotation;
                            *(float *)&vectors.offset[2] = m32;
                            {
                                float *a1 = position;
                                vectors.rotation[0] = 0.0f;
                                vectors.rotation[2] = 0.0f;
                                vectors.offset[0] = 0.0f;
                                vectors.offset[1] = 0.0f;
                                vec3_add_rotated_offset(a0, a1, a2);
                            }
                        }
                    }
                }
                COPY_VEC4_B(destination, position);
                if (motion->limitRadius == 1) {
                    float h100 = 100.0f;
                    dist = vec3_distance_xz(center, position);
                    {
                        float *a0;
                        float *a1;
                        float *a2;
                        if (dist > h100) {
                            slice_dice_uw_intersect_arena(vectors.intersection, vectors.pivot, position);
                            {
                                float f2 = vectors.intersection[0];
                                float f1;
                                float ten;
                                a0 = FRAME_VECTOR(rotation);
                                f1 = vectors.intersection[2];
                                /* DEBT(ORDER): Read projected Z before preparing the destination. */
                                __asm__("" :  : "f"(f1));
                                a1 = destination;
                                ten = 10.0f;
                                a2 = offset;
                                /* DEBT(ORDER): Prepare the offset pointer before storing projected coordinates. */
                                __asm__ volatile("" : "+r"(a2) : "f"(ten));
                                motion->destination[0] = f2;
                                motion->destination[2] = f1;
                                vectors.offset[2] = ten;
                                vectors.offset[3] = f20;
                                goto do_6188; /* DEBT(GOTO): preserve ee-gcc CFG */
                            }
                        } else {
                            a0 = FRAME_VECTOR(rotation);
                            if (dist > 90.0f) {
                                float ten;
                                ten = 10.0f;
                                vectors.offset[3] = f20;
                                /* DEBT(ORDER): Write W before preparing the destination. */
                                __asm__("");
                                a1 = destination;
                                /* DEBT(ORDER): Prepare the destination before storing Z. */
                                __asm__("" : "+r"(a1));
                                vectors.offset[2] = ten;
                                a2 = offset;
                            do_6188:
                                vectors.offset[0] = 0.0f;
                                vectors.offset[1] = 0.0f;
                                vec3_add_rotated_offset(a0, a1, a2);
                            }
                        }
                    }
                }
            }
        } else {
            COPY_VEC4_B(motion->destination, position);
        }
    }

    motion->initialRotation[0] = 0.0f;
    motion->initialRotation[1] = effect_target_get_yaw(-1);
    {
        float *targetRotation = motion->targetRotation;
        motion->initialRotation[3] = 0.0f;
        motion->initialRotation[2] = 0.0f;
        COPY_VEC4_B(targetRotation, rotation);
    }
}
