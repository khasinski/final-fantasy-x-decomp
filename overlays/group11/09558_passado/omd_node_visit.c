#include "character_overlay.h"
#include "shared/battle/resident_api.h"
#include "packet_state.h"
#include "shared/draw/mesh_draw_request.h"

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
        pkt.alphaBlend = mesh->alphaBlend;
        pkt.normals = (u8 *)mesh + mesh->normals;
        pkt.textureOffsets = 0;
        pkt.workBuffer = g_SgPacketPtr;
        pkt.color = draw->color;
        pkt.uv = 0;
        pkt.drawParams = 0;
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
