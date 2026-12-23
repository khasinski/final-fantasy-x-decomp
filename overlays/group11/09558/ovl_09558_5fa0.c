#include "model_node.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);

extern void Ch_TextureLoadClut(struct Chr *, s32);
extern void EgoNode_detach(void *);

/* Returns the vector that was written, like the other vector helpers. */
static __inline__ EgoFloat4 *vec_copy(EgoFloat4 *out, EgoFloat4 *in)
{
    sceVu0CopyVector(out, in);
    return out;
}

void EgoChrOvr_visit(EgoIter *visit) {
    float matrix[4][4];
    float colors[4][4];
    EgoFloat4 positions[5];
    NodeDrawRequest pkt;
    EgoIter transformVisit;
    EgoIter lightVisit;
    CharacterDraw *detach[1];
    CharacterDraw *restore[1];
    CharacterDraw *draw;
    EgoVisitChildren(visit);
    if (visit->done & 1) {
        draw = (CharacterDraw *)visit->cur;
        if (draw->delay-- <= 0) {
            if (((u8 *)&draw->color)[3] != 0) {
                transformVisit.cur = &draw->transform->node;
                transformVisit.mark = visit->mark;
                EgoVisitNode(&transformVisit);

                lightVisit.cur = &draw->light->node;
                lightVisit.mark = visit->mark;
                EgoVisitNode(&lightVisit);

                Ch_TextureLoadImage(draw->source->chr, -1);
                Ch_TextureLoadClut(draw->source->chr, -1);

                colors[0][0] = 255.0f;
                colors[0][1] = 192.0f;
                colors[0][2] = 128.0f;
                colors[0][3] = 1.0f;
                vec_copy(&positions[0], &draw->light->v);

                pkt.x1C = 0;
                pkt.flags = 0x5C;
                pkt.x0C = 0;
                pkt.u = 0;
                pkt.v = 0;
                pkt.drawId = 0x44;
                positions[0].w = 0.035f;
                pkt.packetStart = g_SgPacketPtr;
                pkt.color = draw->color;
                colors[1][3] = 0.0f;
                colors[1][2] = 0.0f;
                colors[1][1] = 0.0f;
                colors[1][0] = 0.0f;
                colors[2][3] = 0.0f;
                colors[2][2] = 0.0f;
                colors[2][1] = 0.0f;
                colors[2][0] = 0.0f;
                colors[3][3] = 0.0f;
                colors[3][2] = 0.0f;
                colors[3][1] = 0.0f;
                colors[3][0] = 0.0f;
                pkt.points = 0;
                pkt.x3C = 0;
                pkt.x40 = 0;
                sceVu0MulMatrix(matrix, D_01B00B40, draw->transform->mA0);

                pkt.lightColors = colors;
                pkt.lightPositions = positions;
                pkt.matrix = matrix;
                pkt.x44 = 0;
                pkt.localMatrix = matrix;
                {
                    u8 *packet = D_01B00048;
                    pkt.baseLevel = draw->baseLevel;
                    pkt.lightLevel = draw->lightLevel;
                    pkt.packet = packet;
                }
                D_01B00048 = op1_mdc_draw(draw->model, nodeRequest(&pkt), draw->transform->mA0, 0, 0);
            }
            if (draw->flags & RESTORE_CHARACTER) {
                detach[0] = draw;
                EgoNode_detach(detach);
                restore[0] = draw;
                EgoChrOvr_cleanup_norm(restore);
            }
        }
    }
}
