#include "common.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

#include "shared/battle/resident_api.h"
#include "ffx/types.h"

#include "subdivided_faces.h"
#include "ffx/mdc_model.h"
#include "triangle_mesh_geometry.h"

void op_md_list_bounds(MdcHdr *model, void *view, float *min, float *max);

void opus_subdiv_mesh_build(OpusSubdivMesh *out, MdcHdr *list, void *mtx_arg)
{
    OpusSubdivTriangle *dst;
    MdcModelEntry *ent;
    s32 i;
    s32 total;
    OmdH *mesh;
    u8 *verts;
    P3MeshGroup *cur;
    s32 ntri;
    s32 k;
    P3MeshFace *tri;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *buf;

    buf = (u8 *)op_spr_alloc(0x100);
    __asm__(""); /* DEBT(ORDER): Keep the destination and counters out of the call to op_spr_alloc. */
    dst = out->ents;
    ent = list->entries;
    total = 0;

    for (i = 0; i < list->count; ent++, i++) {
        mesh = mdcModel(ent);
        verts = (u8 *)mesh + mesh->va;
        cur = (P3MeshGroup *)mesh->prim;

        op_mul_m(buf + 0x40, mtx_arg, ent->mat);
        OVL_LOAD_2_OFF(8, 0x40, 9, 0x50, buf);
        VU0_LQC2(10, 0x60, buf);
        VU0_LQC2(11, 0x70, buf);

        while (cur->type != -1) {
            *(u32 *)(buf + 0) = cur->tex0lo;
            *(u32 *)(buf + 4) = cur->tex0hi;
            ntri = cur->count;
            tri = (P3MeshFace *)(cur + 1);
            for (k = 0; k < ntri; k++) {
                p0 = verts + (tri->vertex[0] << 4);
                p1 = verts + (tri->vertex[1] << 4);
                p2 = verts + (tri->vertex[2] << 4);

                OVL_SPLIT_TRIANGLE_6(p0, p1, p2, (const u8 *)tri, (u8 *)dst, buf);

                dst += 6;
                total += 6;
                tri++;
            }
            cur = (P3MeshGroup *)tri;
        }
    }
    out->count = total;
    op_md_list_bounds(list, mtx_arg, out->min, out->max);
    op_spr_free(0x100);
}
