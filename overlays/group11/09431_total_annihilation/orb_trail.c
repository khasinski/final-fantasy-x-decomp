/* Draws a trail along four recorded positions, interpolating sprites at decreasing intervals. */
#include "vu0.h"
#include "orb_trail.h"
#include "ffx/shape_animation.h"
#include "shared/ego/node/node_visit.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"

typedef float Vector[4];
/* ShapeDrawParams, but the original clears its texture offset as one word. */
typedef struct {
    u16 pad00, drawFlags;
    u8 color[4];
    u32 textureOffset;
    s16 orderIndex;
    u16 field0e;
    void *matrix, *packet;
    u8 field18, pad19[3];
    void *secondMatrix;
    u8 pad20[16];
} TrailSpriteDraw;

extern u8 g_ego_visit_mark;
extern Vector g_root_world_mtx[4], g_ego_camera_mtx[4], g_ego_screen_mtx[4];
extern void *g_ego_packet_ptr;
extern void sceVu0SubVector(void *, void *, void *), sceVu0DivVector(void *, void *, float);
extern float KeVu0VecLen(void *);
extern void *op_shape_draw(void *, TrailSpriteDraw *);

static __inline__ void copy_vector(float *dst, float *src)
{
    VU0_KE_COPY_XYZW(dst, src);
}

void total_annihilation_orb_trail_task(EgoTaskCall *task)
{
    struct {
        u8 pad00[0x80];
        Vector basis[4], matrix[4], current, previous, difference, next, color, colorStep;
        TrailSpriteDraw draw;
        EgoIter visit;
    } work;
    PositionTrail *trail = task->context;
    Vector *history;
    int index, stop, copies;
    float scale, spacing, remaining, distance, length;
    u8 *image;
    int firstSample;
    EgoVisitCallback update;

    work.visit.cur = &trail->source->node;
    work.visit.mark = g_ego_visit_mark;
    update = work.visit.cur->klass->methods[EGO_NODE_VISIT].visit;
    update(&work.visit);
    switch (trail->state) {
    case 0:
        trail->state++;
        trail->frame = 0;
    case 1:
        index = trail->frame % 4;
        index = 3 - index;
        firstSample = index;
        /* A negative frame can select slots 4..6 in the adjacent position node
         * before the signed frame check. The copy still lies within the trail. */
        sceVu0CopyVector(trail->history[index], &trail->source->worldMatrix[3]);
        trail->frame = (s32)((u32)trail->frame + 1u);
        if (trail->frame < 2)
            return;
        {
            float fade;
            work.color[0] = 128;
            work.color[1] = 110;
            work.color[2] = 60;
            work.color[3] = 64;
            work.current[0] = 128;
            work.current[1] = 0;
            work.current[2] = 0;
            work.current[3] = 0;

            copies = 16;
            scale = 1.0f;
            fade = 0.046666667f;
            sceVu0SubVector(work.previous, work.color, work.current);
            history = trail->history;
            spacing = scale;
            remaining = spacing;
            sceVu0DivVector(work.colorStep, work.previous, 15);
            work.draw.field18 = 0;
            work.draw.drawFlags = 0x80;
            work.draw.matrix = work.matrix;
            work.draw.textureOffset = 0;
            work.draw.field0e = work.draw.orderIndex = 0;
            work.draw.secondMatrix = 0;
            image = trail->animation + ((ShapeAnimation *)trail->animation)->frames[0].offset;
            sceVu0CopyMatrix(work.basis, g_root_world_mtx);
            work.basis[0][0] *= 0.2f;
            work.basis[1][1] *= 0.2f;
            work.basis[2][2] *= 0.2f;
            sceVu0UnitMatrix(work.matrix);
            stop = trail->frame < 5 ? 0 : index;

            sceVu0CopyVector(work.current, history[index]);
            sceVu0CopyVector(work.previous, work.current);
            index = firstSample == 3 ? 0 : index + 1;
            sceVu0CopyVector(work.next, history[index]);
            sceVu0SubVector(work.difference, work.next, work.previous);
            distance = KeVu0VecLen(work.difference);
            length = distance;

            for (;;) {
                VU0_KE_FTOI0_SB4(work.draw.color, work.color);
                VU0_KE_SCALE_XYZ(work.matrix[0], work.basis[0], scale);
                VU0_KE_SCALE_XYZ(work.matrix[1], work.basis[1], scale);
                VU0_KE_APPLY_MATRIX(work.matrix[3], g_ego_camera_mtx, work.current);
                VU0_MUL_MATRIX(work.matrix, g_ego_screen_mtx, work.matrix);
                /* The sprite builder returns the next write cursor for this packet. */
                work.draw.packet = g_ego_packet_ptr;
                g_ego_packet_ptr = op_shape_draw(image, &work.draw);
                if (--copies == 0)
                    return;
                VU0_KE_SUB_XYZW(work.color, work.color, work.colorStep);
                spacing -= fade;
                scale -= fade;
                if (spacing <= 0)
                    return;
                for (;;) {
                    if (spacing <= distance) {
                        VU0_KE_SCALE_XYZW(work.current, work.difference, remaining / length);
                        VU0_KE_ADD_XYZW(work.current, work.previous, work.current);
                        remaining += spacing;
                        distance -= spacing;
                        break;
                    }
                    {
                        int previousIndex = index;
                        index = previousIndex + 1;
                        if (previousIndex == 3)
                            index = 0;
                    }
                    if (index == stop)
                        return;
                    copy_vector(work.previous, work.next);
                    copy_vector(work.next, history[index]);
                    VU0_KE_SUB_XYZW(work.difference, work.next, work.previous);
                    remaining -= length;
                    length = VU0_KE_LENGTH_XYZ(work.difference);
                    distance += length;
                }
            }
        }
    case 0x1000:
        copies = trail->part.flags & 4;
        if (copies) {
            ego_vec_detach(&trail->position);
            ego_vec_free(&trail->position);
            ego_vec_detach(&trail->scale);
            ego_vec_free(&trail->scale);
            ego_ivec_detach(&trail->rotation);
            ego_ivec_free(&trail->rotation);
            ego_std_mat_detach(&trail->transform);
            ego_std_mat_free(&trail->transform);
            ego_task_unlink(task->task);
            ego_task_free(task->task);
            trail->state = 0x2000;
        }
        break;
    }
}
