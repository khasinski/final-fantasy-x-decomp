#include "scene.h"
#include "shared/ego/node/node_visit.h"
#include "shared/draw/sprite_animation.h"
#include "shared/battle/resident_api.h"

extern int g_update_paused;                  /* paused */
extern void *g_ego_packet_ptr;                /* end of the draw packets */
extern EgoFloat4 g_ego_camera_mtx[4];
extern EgoFloat4 g_ego_screen_mtx[4];

extern void EgoLzrMv_visit(EgoIter *);
extern void trail_draw_three_vertex_ribbon(void *, int);
extern void EgoRing_get_spans(PointSpans *);

/* In every frame a sprite moves along the beam, and the point of the beam below it loses some of its w. */
static __inline__ void draw_beam(EgoIter *visit)
{
    PointSpans spans;
    EgoFloat4 matrix[4];
    EgoFloat4 screenMatrix[4];
    EgoFloat4 pad_mat[2];
    EgoFloat4 position;
    EgoFloat4 point;
    EgoFloat4 pad_vec;
    EgoFloat4 direction;
    SpriteDraw draw;
    EgoIter emitterVisit;

    EgoVisitChildren(visit);

    if (visit->done & 1) {
        EgoLzr *beam = (EgoLzr *)visit->cur;
        SpriteFrameCursor *cursor;
        int i, count, placed;
        int step;                       /* first new sprite, then 1 while the animation runs */

        emitterVisit.cur = &beam->emitter->ring.node;
        emitterVisit.mark = visit->mark;
        EgoLzrMv_visit(&emitterVisit);
        trail_draw_three_vertex_ribbon(beam, 0);
        spans.ring = &beam->emitter->ring;
        EgoRing_get_spans(&spans);

        placed = beam->placedCount;
        if (placed < beam->spriteCount && beam->spriteCount < 48) {
            if (beam->spriteCount > 48) {
                beam->spriteCount = 48;
            }
            step = placed;
            count = beam->spriteCount - step;
            cursor = &beam->animation[step];
            for (i = 0; i < count; i++) {
                beam->offsets[placed + i].x = frnd() * 6.0f + -9.0f;
                beam->offsets[placed + i].y = frnd() * 6.0f + -12.0f;
                beam->offsets[placed + i].z = frnd() * 6.0f + -9.0f;
                beam->offsets[placed + i].w = frnd() * 0.15f + 0.08999999f;
                cursor->frame = 0;
                cursor->timer = 512 / count * i;
                cursor++;
            }
            beam->placedCount = beam->spriteCount;
        }

        matrix[0].y = 0.0f;
        matrix[0].z = 0.0f;
        matrix[0].w = 0.0f;
        matrix[1].x = 0.0f;
        matrix[1].z = 0.0f;
        matrix[1].w = 0.0f;
        matrix[2].x = 0.0f;
        matrix[2].y = 0.0f;
        matrix[2].w = 0.0f;
        draw.flags = 0x80;
        draw.secondMatrix = screenMatrix;
        draw.matrix = screenMatrix;
        draw.color = 0x80808080;
        draw.packedParams = 0;
        draw.field18 = 0;
        draw.packet = g_ego_packet_ptr;

        step = g_update_paused == 0;
        cursor = beam->animation;
        count = beam->spriteCount < spans.count[0] ? beam->spriteCount : spans.count[0];
        for (i = 0; i < count; i++) {
            ShapeAnimation *sprite = beam->sprite;

            if (cursor->frame < sprite->packetCount) {
                ShapeFrame *frame;

                if (i + 1 == spans.count[0]) {
                    sceVu0SubVector(&direction, spans.points[0] + i - 1, spans.points[0] + i);
                } else {
                    sceVu0SubVector(&direction, spans.points[0] + i, spans.points[0] + i + 1);
                }
                sceVu0Normalize(&direction, &direction);
                sceVu0ScaleVector(&direction, &direction, 4.0f);
                beam->offsets[i].x += direction.x;
                beam->offsets[i].y += direction.y;
                beam->offsets[i].z += direction.z;
                frame = &sprite->frames[cursor->frame];
                spans.points[0][i].w -= 0.2f;
                if (spans.points[0][i].w <= 0.0f) {
                    spans.points[0][i].w = 0.0f;
                }
                sceVu0CopyVector(&point, &spans.points[0][i]);
                matrix[0].x = matrix[1].y = matrix[2].z = beam->offsets[i].w;
                sceVu0AddVector(&position, &point, &beam->offsets[i]);
                position.w = 1.0f;
                sceVu0ApplyMatrix(&matrix[3], g_ego_camera_mtx, &position);
                matrix[3].z -= 10.0f;
                sceVu0MulMatrix(screenMatrix, g_ego_screen_mtx, matrix);
                draw.packet = op_shape_draw((u8 *)sprite + frame->offset, &draw);
                cursor->timer += step << 9;
                if (cursor->timer >= frame->duration) {
                    cursor->timer -= frame->duration;
                    cursor->frame++;
                }
            }
            cursor++;
        }
        g_ego_packet_ptr = draw.packet;
    }
}

void EgoLzr_visit(EgoIter *visit)
{
    draw_beam(visit);
}
