/* tu_151 0x194f80-0x195378: high; rcbgModel (config/tu_map.tsv) */
/* The model object of the map background module: create, delete, set up its default matrices and callbacks, and build
 * an empty model with room for given numbers of primitives, vertices and normals. rcbgLoad.c loads such models from
 * the map data; the guide map and the particle simulation of rcbgPSim.c use them too. The functions that draw them
 * are in rcbgGuide.c. */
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
    memset(o->drawState.bytes, 0, 0x70);
    rcBBoxInit(&o->bounds);
    o->fB0 = o->fB4 = o->fB8 = o->fBC = 0.0f;
    sceVu0UnitMatrix(o->localMatrix);
    sceVu0UnitMatrix(o->worldMatrix);
}

void rcbgModelFini(void *p) {
    S2Vt *o = p;

    if (o->data != 0) {
        _rcFree(o->data);
        o->data = 0;
    }
}

void rcbgModelCreate(S2Vt *o, RcModelDesc *desc) {
    RcDrawSetup *ds;
    RcModelHdr *hdr;
    RcModelPartHdr *part;
    RcModelPartDesc *src;
    u8 *p;
    int nprim = 0;
    int psize = 0;
    int vsize;
    int nsize;
    int size;
    int i;

    for (i = 0; i < desc->num_parts; i++) {
        src = &desc->parts[i];
        nprim += src->count;
        psize += sizeof(RcModelPartHdr) + g_rcbgPrimSizeTable[src->type] * src->count;
    }
    psize += sizeof(RcModelPartHdr);
    if (psize & 0xF) {
        psize = (psize & ~0xF) + 0x10;
    }
    vsize = desc->num_vtx * 6;
    if (vsize & 0xF) {
        vsize = (vsize & ~0xF) + 0x10;
    }
    nsize = desc->num_nrm * 6;
    if (nsize & 0xF) {
        nsize = (nsize & ~0xF) + 0x10;
    }
    size = sizeof(RcModelHdr) + psize + vsize + nsize;
    p = _rcAlloc(size, g_RcbgModelSrcFileName, 99);
    memset(p, 0, size);
    hdr = (RcModelHdr *)p;
    p += sizeof(RcModelHdr);
    hdr->flags = 0;
    hdr->partsOffset = sizeof(RcModelHdr);
    hdr->verticesOffset = sizeof(RcModelHdr) + psize;
    hdr->normalsOffset = hdr->verticesOffset + vsize;
    hdr->primitiveCount = nprim;
    hdr->vertexCount = desc->num_vtx;
    hdr->normalCount = desc->num_nrm;
    hdr->alphaMode = 68;
    hdr->alphaFix = 0;
    hdr->reserved[0] = 0;
    hdr->reserved[1] = 0;
    hdr->vertexNormalsOffset = 0;
    for (i = 0; i < desc->num_parts; i++) {
        src = &desc->parts[i];
        part = (RcModelPartHdr *)p;
        part->flag = 0;
        part->type = src->type;
        part->count = src->count;
        part->textureNo = src->textureNo;
        part->textureX = 0;
        part->reserved[0] = 0;
        part->reserved[1] = 0;
        part->tex0 = 0;
        p += sizeof(RcModelPartHdr) + g_rcbgPrimSizeTable[src->type] * src->count;
    }
    part = (RcModelPartHdr *)p;
    part->flag = part->type = -1;
    o->data = hdr;
    ds = &o->drawState.setup;
    ds->flags = MODEL_REQ_PATH3 | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_CULL_BACK;
    ds->workBuffer = (sptr)g_SgPacketPtr;
    ds->alphaMode = 68;
    ds->alphaFix = 0;
    ds->unused0A = 0;
    ds->textureOffset = 0;
    ds->paletteOffset = 0;
    ds->u = 0;
    ds->v = 0;
    ds->color[0] = ds->color[1] = ds->color[2] = ds->color[3] = 0x80;
    ds->specular[0] = ds->specular[1] = ds->specular[2] = ds->specular[3] = 0;
    ds->secondMatrix = 0;
    ds->matrix = g_RcbgScreenWorldMatrix;
    ds->viewMatrix = g_RcbgViewWorldMatrix;
}

#ifndef FFX_PARTIAL_EE
/* Bytes per primitive after each RcModelPartHdr in rcbgModelCreate. */
u8 g_rcbgPrimSizeTable[8] PAL_DATA("rcbg_prim_sizes") = {
    [OMD_G3]   = sizeof(OmdG3),
    [OMD_G3L]  = sizeof(OmdG3L),
    [OMD_GT3]  = sizeof(OmdGT3),
    [OMD_GT3L] = sizeof(OmdGT3L),
    [OMD_G4]   = sizeof(OmdG4),
    [OMD_G4L]  = sizeof(OmdG4L),
    [OMD_GT4]  = sizeof(OmdGT4),
    [OMD_GT4L] = sizeof(OmdGT4L),
};
#endif
