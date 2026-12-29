#include "character_overlay.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"

struct OmdH;
extern u8 *op1_md_draw(struct OmdH *, OpMdDrawReq *);

/* OpMdDrawReq as plain words; the texture offset (u, v) is one 64-bit word. */
typedef struct {
    s32 flags;
    void *workBuffer;
    u16 drawId, pad0A;
    u32 textureOffsets;
    unsigned long uv;
    u32 color, specular;
    void *matrix, *lightColors, *lightPositions, *localMatrix;
    void *viewMatrix;
    u8 *packet;
    void *positions, *normals;
    u32 x40;
    void *secondMatrix;
    u32 x48;
    u8 baseLevel, lightLevel;
    u8 pad4E[0x22];
} __attribute__((aligned(8))) MeshDrawRequest;

void EgoOmd_visit(EgoIter *visit)
{
    float mat[4][4];
    MeshDrawRequest pkt;

    EgoVisitChildren(visit);
    if (visit->done & 1) {
        MeshDraw *draw = (MeshDraw *)visit->cur;
        MeshData *mesh = draw->mesh;

        pkt.flags = 0x1C;
        pkt.specular = 0;
        pkt.positions = (u8 *)mesh + mesh->positions;
        pkt.drawId = mesh->drawId;
        pkt.normals = (u8 *)mesh + mesh->normals;
        pkt.textureOffsets = 0;
        pkt.workBuffer = g_SgPacketPtr;
        pkt.color = draw->color;
        pkt.uv = 0;
        pkt.x40 = 0;
        sceVu0MulMatrix(mat, g_ego_world_screen_mtx, draw->transform->worldMatrix);

        pkt.matrix = mat;
        pkt.packet = g_ego_packet_ptr;
        pkt.secondMatrix = 0;
        pkt.lightColors = mat;
        pkt.lightPositions = mat;
        pkt.localMatrix = mat;
        g_ego_packet_ptr = op1_md_draw((struct OmdH *)mesh, (OpMdDrawReq *)&pkt);
    }
}
