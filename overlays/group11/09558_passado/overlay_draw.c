#include "character_overlay.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

extern u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);
extern void Ch_TextureLoadClut(struct Chr *, s32);

/* OpMdDrawReq as plain words. */
typedef struct {
    s32 flags;
    void *workBuffer;
    u16 alphaBlend, pad0A;
    u32 textureOffsets;
    s32 u, v;
    u32 color, specular;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    void *viewMatrix;
    u8 *packet;
    void *positions, *normals;
    u32 drawParams;
    void *secondMatrix;
    u32 unused48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) NodeDrawRequest;

/* Returns the vector that was written, like the other vector helpers. */
static __inline__ EgoFloat4 *vec_copy(EgoFloat4 *out, EgoFloat4 *in)
{
    sceVu0CopyVector(out, in);
    return out;
}

void EgoChrOvr_visit(EgoIter *visit)
{
    float matrix[4][4];
    EgoFloat4 colors[4];
    EgoFloat4 positions[5];     /* the renderer reads four, nothing uses the last */
    NodeDrawRequest pkt;
    EgoIter transformVisit;
    EgoIter lightVisit;

    EgoVisitChildren(visit);
    if (visit->done & 1) {
        CharacterDraw *draw = (CharacterDraw *)visit->cur;

        if (draw->delay-- <= 0) {
            if (((u8 *)&draw->color)[3] != 0) {
                transformVisit.cur = &draw->transform->node;
                transformVisit.mark = visit->mark;
                EgoVisitNode(&transformVisit);
                lightVisit.cur = &draw->light->node;
                lightVisit.mark = visit->mark;
                EgoVisitNode(&lightVisit);

                Ch_TextureLoadImage(((EgoChr *)draw->source)->chr, -1);
                Ch_TextureLoadClut(((EgoChr *)draw->source)->chr, -1);

                /* One point light. */
                colors[0].x = 255.0f;
                colors[0].y = 192.0f;
                colors[0].z = 128.0f;
                colors[0].w = 1.0f;
                vec_copy(&positions[0], &draw->light->v);
                pkt.specular = 0;
                pkt.flags = 0x5C;
                pkt.textureOffsets = 0;
                pkt.u = 0;
                pkt.v = 0;
                pkt.alphaBlend = 0x44;
                positions[0].w = 0.035f;
                pkt.workBuffer = g_SgPacketPtr;
                pkt.color = draw->color;
                colors[1].w = 0.0f;
                colors[1].z = 0.0f;
                colors[1].y = 0.0f;
                colors[1].x = 0.0f;
                colors[2].w = 0.0f;
                colors[2].z = 0.0f;
                colors[2].y = 0.0f;
                colors[2].x = 0.0f;
                colors[3].w = 0.0f;
                colors[3].z = 0.0f;
                colors[3].y = 0.0f;
                colors[3].x = 0.0f;
                pkt.positions = 0;
                pkt.normals = 0;
                pkt.drawParams = 0;
                sceVu0MulMatrix(matrix, g_ego_world_screen_mtx, draw->transform->worldMatrix);

                pkt.lightColors = colors;
                pkt.lightPositions = positions;
                pkt.matrix = matrix;
                pkt.secondMatrix = 0;
                pkt.localMatrix = matrix;
                pkt.baseLevel = draw->baseLevel;
                pkt.lightLevel = draw->lightLevel;
                pkt.packet = g_ego_packet_ptr;
                g_ego_packet_ptr = op1_mdc_draw(draw->model, (OpMdDrawReq *)&pkt, draw->transform->worldMatrix, 0, 0);
            }
            if (draw->flags & RESTORE_CHARACTER) {
                ego_node_detach(&draw->node);
                ego_chr_ovr_cleanup_norm(draw);
            }
        }
    }
}
