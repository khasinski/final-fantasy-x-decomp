#include "ffx/types.h"
#include "ego_init.h"
#include "ffx/model_draw.h"
#include "ovl_resident.h"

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
        draw.request.drawId = *(u16 *)((u8 *)p + 0x16); /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
        draw.request.specular = 0;
        draw.request.geometry.points = (u8 *)p + p->va;
        draw.request.geometry.normals = (u8 *)p + p->na;
        draw.request.workBuffer = g_SgPacketPtr;
        draw.request.textureOffsets.packed = 0;
        draw.request.uv.packed = 0;
        draw.request.color.packed = *(u32 *)((u8 *)s0->node + 0x24); /* DEBT(CAST): -O0 requires explicit addiu; direct member access shrinks .text by 4B */
        draw.request.x40 = 0;
        sceVu0MulMatrix(mat, g_ego_world_screen_mtx, s0->node->transform->mA0);
        draw.request.matrix = mat;
        draw.request.secondMatrix = 0;
        draw.request.lightColors = mat;
        draw.request.lightPositions = mat;
        draw.request.localMatrix = mat;
        draw.request.packet = g_ego_packet_ptr;
        g_ego_packet_ptr = op1_md_draw(p, &draw.request);
    }
}
