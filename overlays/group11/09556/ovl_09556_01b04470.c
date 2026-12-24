/* Draw a fading trail of rotating sprites along the sixteen most recent source positions. */
#include "razzia.h"
#include "p6_short_visit.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "vu0_overlay.h"

typedef float Vector[4];
/* ShapeDrawParams, but the original clears its texture offset as one word. */
typedef struct {
    u16 pad00, drawFlags;
    u8 color[4];
    u32 textureOffset;
    u16 orderIndex, field0e;
    void *matrix, *packet;
    u8 field18, pad19[3];
    void *secondMatrix;
    u8 pad20[16];
} TrailDraw;

extern u8 g_ego_visit_mark;
extern Vector g_root_world_mtx[4], g_ego_camera_mtx[4], g_ego_screen_mtx[4];
extern void *g_ego_packet_ptr;
extern float eff_sin_t[4096];
extern void sceVu0SubVector(void *, void *, void *), sceVu0DivVector(void *, void *, float);
extern float KeVu0VecLen(void *);
extern void *op_shape_draw(void *, void *);

/* Tier 1.5: rotate the first two matrix rows by the sine (x) and cosine (y) in rotation. */
#define ROTATE_TRAIL_BASIS(matrix, rotation) \
    OVL_ROTATE_XY_M_FIRST(matrix, rotation)

void razzia_lance_trail_task(EgoTaskCall *call)
{
    struct {
        u8 pad00[0x80]; /* DEBT(PADDING): use unknown */
        Vector basis[4], matrix[4], current, previous, difference, next, color, colorStep, rotation;
        TrailDraw draw;
        EgoShortVisit visit;
    } work;
    RazziaLanceTrail *trail = call->context;
    EgoFloat4 *history;
    ShapeAnimation *shape;
    int index;
    int copies;
    int stop;
    unsigned int seed;
    int first;
    float opacity, scale, spacing, remaining, distance, length;

    work.visit.cur = &trail->source->node;
    work.visit.mark = g_ego_visit_mark;
    EgoVisitShortNode(work.visit.cur, &work.visit);
retry:
    switch (trail->state) {
    case 0:
        if (trail->timer > 0)
            break;
        trail->state++;
        trail->opacity = 1.0f;
        trail->timer = 20;
        trail->ticks = 0;
        trail->samples = 0;
        break;
    case 1:
        if (trail->timer <= 0) {
            trail->opacity -= 0.06666667f;
            if (trail->opacity <= 0) {
                trail->state = 0x1000;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            opacity = trail->opacity;
        } else {
            opacity = 1.0f;
        }
        index = trail->samples % 16;
        index = 15 - index;
        first = index;
        sceVu0CopyVector(&trail->history[index], &trail->source->mA0[3]);
        if (++trail->samples < 2)
            break;
        {
            int duration, frameCount;
            unsigned int clock;
            float fade = 0.003968254f;
            copies = 64;
            work.color[0] = 128;
            seed = 0;
            work.color[1] = 110;
            work.color[2] = 60;
            work.color[3] = opacity * 64.0f;
            work.current[0] = 128;
            work.current[1] = 0;
            work.current[2] = 0;
            work.current[3] = 0;

            sceVu0SubVector(work.previous, work.color, work.current);
            history = trail->history;
            sceVu0DivVector(work.colorStep, work.previous, 63);
            scale = 0.3f;
            work.draw.field18 = 0;
            work.draw.drawFlags = 0x80;
            work.draw.matrix = work.matrix;
            work.draw.textureOffset = 0;
            work.draw.field0e = work.draw.orderIndex = 0;
            work.draw.secondMatrix = 0;
            shape = trail->animation;
            sceVu0CopyMatrix(work.basis, g_root_world_mtx);
            work.basis[0][0] *= 0.2f;
            work.basis[1][1] *= 0.2f;
            work.basis[2][2] *= 0.2f;
            sceVu0UnitMatrix(work.matrix);
            stop = trail->samples < 17 ? 0 : first;
            sceVu0CopyVector(work.current, &history[index]);
            index++;
            sceVu0CopyVector(work.previous, work.current);
            if (first == 15)
                index = 0;
            sceVu0CopyVector(work.next, &history[index]);
            sceVu0SubVector(work.difference, work.next, work.previous);
            distance = KeVu0VecLen(work.difference);
            clock = trail->ticks;
            duration = shape->frames[0].duration;
            frameCount = shape->packetCount;
            length = distance;
            remaining = spacing = scale;
            for (;;) {
                unsigned int frame;
                u8 *image;
                seed = (seed * 2061 + 7) & 0xffff;
                frame = (clock + seed) / duration % frameCount;
                image = (u8 *)shape + shape->frames[frame].offset;
                VU0_KE_FTOI0_SB4(work.draw.color, work.color);
                VU0_KE_SCALE_XYZ(work.matrix[0], work.basis[0], scale);
                VU0_KE_SCALE_XYZ(work.matrix[1], work.basis[1], scale);
                VU0_KE_APPLY_MATRIX(work.matrix[3], g_ego_camera_mtx, work.current);
                work.rotation[0] = eff_sin_t[seed >> 4];
                work.rotation[1] = eff_sin_t[((seed + 0x4000) >> 4) & 0xfff];
                ROTATE_TRAIL_BASIS(work.matrix, work.rotation);
                VU0_MUL_MATRIX(work.matrix, g_ego_screen_mtx, work.matrix);
                work.draw.packet = g_ego_packet_ptr;
                g_ego_packet_ptr = op_shape_draw(image, &work.draw);
                if (--copies == 0)
                    goto endTrail; /* DEBT(GOTO): a `return` in total_annihilation_orb_trail_task (09431) */
                VU0_KE_SUB_XYZW(work.color, work.color, work.colorStep);
                spacing -= fade;
                scale -= fade;
                if (spacing <= 0)
                    goto endTrail; /* DEBT(GOTO): a `return` in total_annihilation_orb_trail_task (09431) */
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
                        if (previousIndex == 15)
                            index = 0;
                    }
                    if (index == stop)
                        goto endTrail; /* DEBT(GOTO): a `return` in total_annihilation_orb_trail_task (09431) */
                    VU0_KE_COPY_XYZW(work.previous, work.next);
                    VU0_KE_COPY_XYZW(work.next, (float *)(index * sizeof(EgoFloat4) + (uptr)history));
                    VU0_KE_SUB_XYZW(work.difference, work.next, work.previous);
                    remaining -= length;
                    length = VU0_KE_LENGTH_XYZ(work.difference);
                    distance += length;
                }
            }
        }
    endTrail:
        trail->ticks += 512;
        break;
    case 0x1000:
        ego_vec_detach(&trail->position);
        ego_vec_free(&trail->position);
        ego_vec_detach(&trail->scale);
        ego_vec_free(&trail->scale);
        ego_ivec_detach(&trail->rotation);
        ego_ivec_free(&trail->rotation);
        ego_std_mat_detach(&trail->transform);
        ego_std_mat_free(&trail->transform);
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        trail->state = 0x2000;
        break;
    }
    trail->timer--;
}
