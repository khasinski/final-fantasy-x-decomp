#include "ffx/types.h"
#include "shared/ego/task_and_control_init.h"
#include "ffx/model_draw.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoOmd *node;
    u8 flags;
} EgoOmdVisit;

extern u8 *g_ego_packet_ptr;
extern u8 g_ego_world_screen_mtx[];
extern void *g_SgPacketPtr;
extern void EgoNode_visit(EgoOmdVisit *);

void EgoOmd_visit(register EgoOmdVisit *s0)
{
    EgoNode_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        Vec4 mat[4];
        OmdH *p;
        OpMdDrawBlock draw;

        p = s0->node->mesh;
        if (p->flag & 1) {
            draw.request.flags = 0x80;
        } else {
            draw.request.flags = 0;
        }
        if (!(p->flag & 2)) {
            draw.request.flags |= 0x10;
        }
        draw.request.alphaBlend = *(u16 *)&p->blend.bytes.alpha;
        draw.request.specular = 0;
        draw.request.geometry.points = (u8 *)p + p->va;
        draw.request.geometry.normals = (u8 *)p + p->na;
        draw.request.workBuffer = g_SgPacketPtr;
        draw.request.textureOffsets.packed = 0;
        draw.request.uv.packed = 0;
        draw.request.color.packed = *(u32 *)&s0->node->red;
        draw.request.drawParams = 0;
        sceVu0MulMatrix(mat, g_ego_world_screen_mtx, s0->node->transform->worldMatrix);
        draw.request.matrix = mat;
        draw.request.secondMatrix = 0;
        draw.request.lightColors = mat;
        draw.request.lightPositions = mat;
        draw.request.localMatrix = mat;
        draw.request.packet = g_ego_packet_ptr;
        g_ego_packet_ptr = op1_md_draw(p, &draw.request);
    }
}
