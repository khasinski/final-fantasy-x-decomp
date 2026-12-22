/* tu_151 0x194f80-0x195378: high; rcbgModel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/yi_image.h"
#include "ffx/battle_fx_ext.h"

void *rcbgModelNew(void) {
    void *p = _rcAlloc(sizeof(S2Vt), g_RcbgModelSrcFileName, 0x1C);

    rcbgModelInit(p);
    return p;
}

void rcbgModelDelete(void *p) {
    rcbgModelFini(p);
    _rcFree(p);
}

void rcbgModelInit(void *p) {
    S2Vt *o = p;

    o->id = 0x20001;
    o->destroy = rcbgModelDelete;
    o->update = rcbgModelProcStub;
    o->draw = rcbgModelDraw;
    o->flags = 0;
    o->data = 0;
    func_002EF0D0(o->drawState.bytes, 0, 0x70);
    rcBBoxInit(&o->v90);
    o->fB0 = o->fB4 = o->fB8 = o->fBC = 0.0f;
    sceVu0UnitMatrix(o->matC0);
    sceVu0UnitMatrix(o->mat100);
}

void rcbgModelFini(void *p) {
    S2Vt *o = p;

    if (o->data != 0) {
        _rcFree(o->data);
        o->data = 0;
    }
}

void rcbgModelCreate(S2Vt *o, RcModelDesc *desc) {
    s32 i;
    s32 total_prims = 0;
    s32 prim_size = 0;
    s32 vtx_size;
    s32 nrm_size;
    s32 total_size;
    RcModelHdr *hdr;
    u8 *ptr;
    RcDrawSetup *sub;
    register uptr v0_tmp __asm__("$2");

    for (i = 0; i < desc->num_parts; i++) {
        s32 off;
        u8 *tbl;
        register uptr a0_tmp __asm__("$4"); /* DEBT(REG): load the descriptor through a0 before reusing it for the count */
        s32 type;
        v0_tmp = sizeof(RcModelPartDesc);
        off = i * (s32)v0_tmp;
        tbl = g_rcbgPrimSizeTable;
        a0_tmp = (uptr)off + (uptr)desc->parts;
        __asm__("" : "+r"(a0_tmp)); /* DEBT(ORDER): keep the address calculation ahead of the type and count loads */
        type = ((RcModelPartDesc *)a0_tmp)->type;
        a0_tmp = ((RcModelPartDesc *)a0_tmp)->count;
        prim_size += *(u8 *)((uptr)type + (uptr)tbl) * (s32)a0_tmp + 0x10;
        total_prims += (s32)a0_tmp;
    }
    prim_size += 0x10;
    if (prim_size & 0xF) {
        prim_size = (prim_size & ~0xF) + 0x10;
    }
    vtx_size = desc->num_vtx * 6;
    if (vtx_size & 0xF) {
        vtx_size = (vtx_size & ~0xF) + 0x10;
    }
    nrm_size = desc->num_nrm * 6;
    if (nrm_size & 0xF) {
        nrm_size = (nrm_size & ~0xF) + 0x10;
    }
    {
        s32 v = vtx_size + 0x20;
        total_size = prim_size + nrm_size + v;
    }
    ptr = _rcAlloc(total_size, g_RcbgModelSrcFileName, 0x63);
    func_002EF0D0(ptr, 0, total_size);

    hdr = (RcModelHdr *)ptr;
    {
        s32 ofs = prim_size + 0x20;
        hdr->w00 = 0;
        hdr->partsOffset = 0x20;
        hdr->verticesOffset = ofs;
        hdr->normalsOffset = ofs + vtx_size;
    }
    hdr->primitiveCount = total_prims;
    hdr->vertexCount = desc->num_vtx;
    hdr->normalCount = desc->num_nrm;
    hdr->b16 = 0x44;
    hdr->b17 = 0;
    hdr->h18 = 0;
    hdr->h1A = 0;
    hdr->w1C = 0;

    ptr += 0x20;
    {
        RcModelPartHdr *ph;
        for (i = 0; i < desc->num_parts; i++) {
            RcModelPartDesc *p = &desc->parts[i];
            ph = (RcModelPartHdr *)ptr;
            ph->b00 = 0;
            ph->type = p->type;
            ph->count = p->count;
            ph->flags = p->flags;
            ph->b05 = 0;
            ph->b06 = 0;
            ph->b07 = 0;
            ph->d08 = 0;
            ptr = (u8 *)ph + (g_rcbgPrimSizeTable[p->type] * p->count + 0x10);
        }
        ph = (RcModelPartHdr *)ptr;
        {
            s8 neg1 = -1;
            s32 c1c;
            void *p30;
            void *p20;
            register sptr p04 __asm__("$5"); /* DEBT(REG): keep the packet address in a1 through the color setup */
            u8 c44;
            u8 c80;
            ph->b00 = neg1;
            c1c = 0x1C;
            __asm__("" :  : "r"(c1c)); /* DEBT(ORDER): materialize the flags between the two sentinel stores */
            ph->type = neg1;
            sub = &o->drawState.setup;
            sub->w00 = c1c;
            p20 = g_RcbgScreenWorldMatrix;
            p04 = (sptr)g_SgPacketPtr;
            p30 = g_RcbgViewWorldMatrix;
            c44 = 0x44;
            o->data = hdr;
            c80 = 0x80;
            __asm__ volatile("" : "+r"(c44), "+r"(c80)); /* DEBT(ORDER): keep the packet and draw ID live across model publication */
            sub->p30 = p30;
            sub->p04 = p04;
            sub->b08 = c44;
            sub->b09 = 0;
            sub->b0A = 0;
            sub->h0C = 0;
            sub->h0E = 0;
            sub->w10 = 0;
            sub->w14 = 0;
            sub->c18[0] = sub->c18[1] = sub->c18[2] = sub->c18[3] = c80;
            sub->p20 = p20;
        }
    }
    sub->c1C[0] = sub->c1C[1] = sub->c1C[2] = sub->c1C[3] = 0;
    __asm__(""); /* DEBT(ORDER): finish clearing the four bytes before clearing the pointer */
    sub->w44 = 0;
}
