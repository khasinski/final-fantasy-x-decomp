#include "ffx/types.h"
#include "shared/ego/node/short_visit.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/draw/mesh_draw_request.h"
#include "shared/battle/resident_api.h"

extern EgoFloat4 g_ego_world_screen_mtx[4];
extern u8 *g_ego_packet_ptr;
extern void *g_SgPacketPtr;

void EgoOmd_free(void *msg)
{
}

void EgoOmd_visit(EgoShortVisit *visit)
{
    float screenMatrix[4][4];
    MeshDrawRequest draw;

    EgoVisitShortChildren(visit);

    if (visit->done & 1) {
        EgoOmd *omd = (EgoOmd *)visit->cur;
        OmdH *mesh = omd->mesh;

        draw.flags = 0x1C;
        draw.specular = 0;
        draw.positions = (u8 *)mesh + mesh->va;
        draw.alphaBlend = *(u16 *)&mesh->blend.bytes.alpha;
        draw.normals = (u8 *)mesh + mesh->na;
        draw.textureOffsets = 0;
        draw.workBuffer = g_SgPacketPtr;
        draw.color = *(u32 *)&omd->red;
        draw.uv = 0;
        draw.drawParams = 0;
        sceVu0MulMatrix(screenMatrix, g_ego_world_screen_mtx, omd->transform->worldMatrix);

        draw.matrix = screenMatrix;
        draw.packet = g_ego_packet_ptr;
        draw.secondMatrix = 0;
        draw.lightColors = screenMatrix;
        draw.lightPositions = screenMatrix;
        draw.localMatrix = screenMatrix;
        g_ego_packet_ptr = op1_md_draw(mesh, (OpMdDrawReq *)&draw);
    }
}
