#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"

#include "ovl_resident.h"
typedef unsigned long u_long64;

typedef struct F4aEntry {
    u8 *mesh;
    void *mtx;
    u32 pad08;
    u32 pad0C;
} F4aEntry;

typedef struct F4aList {
    u32 pad00;
    u16 count;
    u8 pad06[10];
    F4aEntry ents[1];
} F4aList;

typedef struct F4aOut {
    u16 count;
    u8 pad02[0x1E];
    u8 v20[0x10];
    u8 v30[0x10];
    u8 data[1];
} F4aOut;

void op_md_list_bounds(void *a0, void *a1, void *a2, void *a3);

void opus_subdiv_mesh_build(F4aOut *out, F4aList *list, void *mtx_arg)
{
    u8 *dst;
    F4aEntry *ent;
    s32 i;
    s32 total;
    u8 *mesh;
    u8 *verts;
    u8 *cur;
    s32 ntri;
    s32 k;
    u8 *tri;
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u8 *buf;

    buf = (u8 *)op_spr_alloc(0x100);
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    dst = out->data;
    ent = list->ents;
    total = 0;

    for (i = 0; i < list->count; ent++, i++) {
        mesh = ent->mesh;
        verts = mesh + *(u32 *)(mesh + 8);
        cur = mesh + 0x20;

        op_mul_m(buf + 0x40, mtx_arg, ent->mtx);
        OVL_LOAD_2_OFF(8, 0x40, 9, 0x50, buf);
        VU0_LQC2(10, 0x60, buf);
        VU0_LQC2(11, 0x70, buf);

        while (*(s8 *)(cur + 1) != -1) {
            *(u32 *)(buf + 0) = *(u32 *)(cur + 8);
            *(u32 *)(buf + 4) = *(u32 *)(cur + 12);
            ntri = *(s16 *)(cur + 2);
            tri = cur + 0x20;
            for (k = 0; k < ntri; k++) {
                p0 = verts + (*(u16 *)(tri + 0) << 4);
                p1 = verts + (*(u16 *)(tri + 2) << 4);
                p2 = verts + (*(u16 *)(tri + 4) << 4);

                OVL_SPLIT_TRIANGLE_6(p0, p1, p2, tri, dst, buf);

                dst += 0x300;
                total += 6;
                tri += 0x1C;
            }
            cur = tri;
        }
    }
    out->count = total;
    op_md_list_bounds(list, mtx_arg, out->v20, out->v30);
    op_spr_free(0x100);
}
