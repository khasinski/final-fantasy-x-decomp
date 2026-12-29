/* tu_331 0x2b6b50-0x2cec08: medium; ~op (config/tu_map.tsv) */
/* Draws the 3D models and sprite shapes of the effects. One function picks one of seven model renderers by flags:
 * direct to the GS, into the ordering table by depth of each face, or by one depth for the whole model, each with or
 * without fog; the seventh clips. Others draw all meshes of a character model, a reflection map or a shape. The first
 * part changes texture addresses in models. Used by the effect scripts, particles, Sphere Grid and overlays. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_prim.h"
#include "ffx/disc_ptr.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/menu_to_ext.h" /* SCE_GIF_SET_TAG, SCE_GS_SET_* */
#include "ffx/model_draw.h"
#include "ffx/oef2.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/particle_slot.h"
#include "ffx/platform_cd.h"
#include "op_vu0.h"
#include "op_md_scratch.h"
#ifdef FFX_TARGET_INTL
#include "op_deferred.h"
#endif

extern s32 g_OpMdPrimSizeTable[];

/* OmdH.flag */
enum {
    OMD_TEXTURE_REPEAT = 0x4,        /* repeat the texture outside of its area, else clamp it */
    OMD_NORMAL_INDEX = 0x8,          /* op_md_vn_index has added the list of normals per vertex */
    OMD_REGION_CLAMP = 0x10          /* clamp to the area in the request */
};

/* OmdPrimH.ptype: the types OMD_G3 to OMD_GT4L, or the mark behind the last group */
enum { OMD_PRIM_TEXTURED = 0x2 /* bit of the types with TEX0 */, OMD_PRIM_TYPE_MASK = 0x7, OMD_PRIM_END = -1 };

/* Types of the groups with a header of three quadwords (OmdExtendedGroup), besides MDC_TRIANGLE_GROUP */
enum { OMD_EXTENDED_G3 = 0x20, OMD_EXTENDED_GT3 = 0x22 };

/* Bytes of scratchpad for one drawer. The ordering table paths collect larger packets. */
#define MODEL_SCRATCH_SIZE 0x1800
#define MODEL_SCRATCH_SIZE_OT 0x2800
#define SHAPE_SCRATCH_SIZE 0x1800

#define MODEL_CLEAR_COUNTERS(spr) MMI_SQ_ZERO(0x1E0, spr) /* the quadword of triangles and quads */

/* DMA chain tags, for packets of qwc quadwords */
#define DMA_TAG_NEXT(qwc) (0x20000000ULL | (qwc))
#define DMA_TAG_END(qwc) (0x70000000ULL | (qwc))
#define DMA_CHANNEL_BUSY 0x100 /* STR of CHCR */

/* PRIM register: the primitives of the models */
enum {
    MODEL_TRIANGLE = GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_BLEND,
    MODEL_QUAD = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND,
    MODEL_CLIPPED = GS_PRIM_TRIANGLE_FAN | GS_PRIM_GOURAUD | GS_PRIM_BLEND
};

/* GIF tags: one primitive of nreg registers, the vertices of a primitive (the block fills in their number), and nreg
 * register writes in A+D form */
#define MODEL_PRIM_TAG(prim, nreg) SCE_GIF_SET_TAG(1, 1, 1, prim, 0, nreg)
#define MODEL_VERTEX_TAG(prim, nreg) SCE_GIF_SET_TAG(0, 1, 1, prim, 0, nreg)
#define MODEL_AD_TAG(nreg) SCE_GIF_SET_TAG(1, 1, 0, 0, 0, nreg)

/* Register lists of the tags, first register in the low nibble: 1 RGBAQ, 2 ST, 4 XYZF2, 0xE A+D */
#define MODEL_REGS_VERTEX 0x41ULL
#define MODEL_REGS_TRI 0x414141ULL
#define MODEL_REGS_QUAD 0x41414141ULL
#define MODEL_REGS_SPRITE 0x441ULL /* one colour, two corners */
#define MODEL_REGS_TEX_VERTEX 0x412ULL
#define MODEL_REGS_TEX_TRI 0x412412412ULL
#define MODEL_REGS_TEX_QUAD 0x412412412412ULL
#define MODEL_REGS_AFTER_AD(n, list) ((list) << (4 * (n)) | GIF_REGS_AD(n)) /* n A+D writes in front of the vertices */

/* TEX0 in two words: the texture base at bit 0 of the first, the palette base at bit 5 of the second */
#define TEX0_BASE_MASK 0x3FFF
#define TEX0_CBP_SHIFT 5
#define TEX0_CBP_SHIFT64 (32 + TEX0_CBP_SHIFT) /* in the whole register */
#define TEX0_CBP_MASK (TEX0_BASE_MASK << TEX0_CBP_SHIFT)

#define GS_ZBUF_ZMSK (1ULL << 32) /* do not write the depth */
#define GS_CLAMP_REPEAT 0ULL
#define GS_CLAMP_EDGE SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0) /* clamp s and t */
#define GS_TEST_ALPHA_ONLY SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1) /* pass every alpha above 0 at any depth */

/* Resolve the two optional table overrides independently. The point
 * pointer is read before the packet cursor is aligned. */
#define OP_MD_RESOLVE_GEOMETRY(req, model, pointsArg) { \
    void *vp; \
    void *np; \
    if ((pointsArg) == 0) { \
        s32 offset = (model)->va; \
        vp = (u8 *)(model) + offset; \
    } else { \
        vp = (pointsArg); \
    } \
    np = (req)->geometry.normals; \
    if (np == 0) { \
        np = (u8 *)(model) + (model)->na; \
    } \
    (req)->geometry.points = vp; \
    (req)->geometry.normals = np; \
}

/* The group behind prim: a header, then prim->pc records whose size depends on the type */
static inline OmdPrimH *omdNextPrim(OmdPrimH *prim, u8 type)
{
    return (OmdPrimH *)((u8 *)prim + g_OpMdPrimSizeTable[type & OMD_PRIM_TYPE_MASK] * prim->pc) + 1;
}

/* Size of a model in bytes, rounded up to 16: the groups up to the end mark, then the s16 vertices and normals behind it.
 * 0 for the models with a longer group header. */
s32 op_md_size_get(void *model)
{
    OmdH *hdr = model;
    OmdPrimH *group = hdr->prim;

    while (1) {
        s32 size;
        s32 type; /* then the size of one record of the type */
        s32 count;
        s32 bytes;

        switch (group->ptype & 0xF0) {
        case MDC_TRIANGLE_GROUP:
        case OMD_EXTENDED_G3:
            return 0;
        case OMD_PRIM_END & 0xF0:
            group++;
            size = (u8 *)group - (u8 *)hdr;
            size += hdr->vc * 6;
            size += hdr->nc * 6;
            return (size + 0xF) & 0x7FFFFFF0;
        }
        type = (u8)group->ptype & OMD_PRIM_TYPE_MASK;
        count = group->pc;
        type = g_OpMdPrimSizeTable[type];
        bytes = type * count;
        group = (OmdPrimH *)(bytes + (u8 *)group);
        group++;
    }
}

extern char g_OpMdCopyZeroSizeErrMsg[];
extern void func_002EA328(s32 status) __attribute__((noreturn));

/* Copies a whole model. Stops the game if its size is unknown. */
void op_md_copy(u_long128 *src, u_long128 *dst)
{
    s32 n = op_md_size_get(src);
    u_long128 *s;
    u_long128 *d;

    if (n == 0) {
        OpDebugPrintf(g_OpMdCopyZeroSizeErrMsg);
        func_002EA328(1);
    }
    s = src;
    d = dst;
    for (n /= 16; n > 0; n--) {
        *d++ = *s++;
    }
}

/* Moves the textures of a model that lie between the addresses first and last: the lowest texture base of the model goes
 * to the one in tex0, the lowest palette base likewise, and the distances between the textures stay.
 * DEBT(FAKE): tex0 split via a real-instruction asm. Every C form of the TBP/CBP
 * extraction either truncates the u64 (dsll32/dsra32 or andi 0xffff) before the
 * s16 subtraction or ties tbp to a1; the target does andi/dsrl32/andi straight on a1. */
OpTex0Result op_md_tex0_change_limit(OmdH *model, u64 tex0, s32 first, s32 last)
{
    u16 firstTbp = first;
    u16 lastTbp = last;
    OmdPrimH *group;
    OmdPrimH *firstGroup;
    int tbp;
    int cbp;
    s16 base;
#ifdef FFX_TARGET_INTL
    /* DEBT(REG): keep the signed offsets live in t5 and t6 for the return value. */
    register int minTbp __asm__("$13");
    register int minCbp __asm__("$14");
#else
    s16 minTbp;
    s16 minCbp;
#endif
    u8 type;
    u8 moveType;
    s32 recordSize;
    s32 records;

    OP_TEX0_BASES(tbp, cbp, tex0);
    /* the lowest bases, as distances from the ones in tex0 */
    group = model->prim;
    firstGroup = group;
    minCbp = TEX0_BASE_MASK;
    minTbp = TEX0_BASE_MASK;
    while (1) {
        type = (u8)group->ptype;
        if (group->ptype != OMD_PRIM_END) {
            if (type & OMD_PRIM_TEXTURED) {
                base = group->tex0.halves[0] & TEX0_BASE_MASK;
                base -= tbp;
                if (base < minTbp) {
                    minTbp = base;
                }
                base = (group->tex0.words[1] >> TEX0_CBP_SHIFT) & TEX0_BASE_MASK;
                base -= cbp;
                if (base < minCbp) {
                    minCbp = base;
                }
            }
            recordSize = g_OpMdPrimSizeTable[type & OMD_PRIM_TYPE_MASK];
            records = group->pc;
            group = (OmdPrimH *)(recordSize * records + (u8 *)group);
            group++;
        } else {
            break;
        }
    }

    /* take the distances off the textures between firstTbp and lastTbp */
    group = firstGroup;
    while (1) {
        moveType = (u8)group->ptype;
        if (group->ptype == OMD_PRIM_END) {
#ifdef FFX_TARGET_INTL
            u64 original;
            OP_TEX0_ORIGINAL(original, tex0, tbp, minTbp, cbp, minCbp);
            return original;
#else
            return;
#endif
        }
        if (moveType & OMD_PRIM_TEXTURED) {
            base = group->tex0.halves[0] & TEX0_BASE_MASK;
            if (base >= firstTbp && base <= lastTbp) {
                base -= minTbp;
                if (base < 0) {
                    base = 0;
                }
                group->tex0.words[0] = (group->tex0.words[0] & ~TEX0_BASE_MASK) | base;
                base = (group->tex0.words[1] >> TEX0_CBP_SHIFT) & TEX0_BASE_MASK;
                base -= minCbp;
                if (base < 0) {
                    base = 0;
                }
                group->tex0.words[1] = (group->tex0.words[1] & ~TEX0_CBP_MASK) | (base << TEX0_CBP_SHIFT);
            }
        }
        recordSize = g_OpMdPrimSizeTable[moveType & OMD_PRIM_TYPE_MASK];
        records = group->pc;
        group = (OmdPrimH *)(recordSize * records + (u8 *)group);
        group++;
    }
}

/* The same for all textures of the model. */
OpTex0Result op_md_tex0_change(OmdH *model, u64 tex0) {
#ifdef FFX_TARGET_INTL
    return op_md_tex0_change_limit(model, tex0, 0, TEX0_BASE_MASK + 1);
#else
    op_md_tex0_change_limit(model, tex0, 0, TEX0_BASE_MASK + 1);
#endif
}

/* op_md_tex0_change with the two bases as numbers instead of a TEX0. */
OpTex0Result op_md_tex0_change_tbp_cbp(OmdH *model, u16 tbp, u16 cbp) {
    u64 tex0;

    OP_TEX0_FROM_BASES(tex0, tbp, cbp);
#ifdef FFX_TARGET_INTL
    return op_md_tex0_change(model, tex0);
#else
    op_md_tex0_change(model, tex0);
#endif
}

/* The same for the textures between firstTbp and lastTbp. */
void op_md_tex0_change_limit_tbp_cbp(OmdH *model, u16 tbp, u16 cbp, u16 firstTbp, u16 lastTbp) {
    u64 tex0;

    OP_TEX0_FROM_BASES(tex0, tbp, cbp);
    op_md_tex0_change_limit(model, tex0, firstTbp, lastTbp);
}

/* Gives every group of the model the same TEX0. */
void op_md_tex0_reset(void *model, u64 tex0)
{
    OmdPrimH *group = ((OmdH *)model)->prim;

    while (1) {
        register u8 type __asm__("$4"); /* DEBT(REG): keep the type in a0 across the TEX0 stores */
        u32 highWord;
        if (group->ptype == OMD_PRIM_END) {
            return;
        }
        type = (u8)group->ptype;
        /* DEBT(FAKE): reproduce the in-loop split and stores. EE GCC hoists both halves in C. */
        OP_STORE_TEX0(group, tex0, highWord);
        group = omdNextPrim(group, type);
    }
}

/* Replaces one texture base and one palette base by another in all textured groups. */
void op_md_tex0_remap(void *model, u16 oldTbp, u16 oldCbp, u16 newTbp, u16 newCbp)
{
    u32 word;
    u32 base;
    u32 type;
    OmdPrimH *group;
    u32 oldCbpBits = oldCbp << TEX0_CBP_SHIFT;
    u32 newCbpBits = newCbp << TEX0_CBP_SHIFT;

    group = ((OmdH *)model)->prim;
    while (1) {
        if (group->ptype == OMD_PRIM_END) {
            return;
        }
        type = (u8)group->ptype & OMD_PRIM_TYPE_MASK;
        if (type & OMD_PRIM_TEXTURED) {
            word = group->tex0.words[0];
            base = word & TEX0_BASE_MASK;
            if (base == oldTbp) {
                group->tex0.words[0] = (word & ~TEX0_BASE_MASK) | newTbp;
            }
            word = group->tex0.words[1];
            base = word & TEX0_CBP_MASK;
            if (base == oldCbpBits) {
                group->tex0.words[1] = (word & ~TEX0_CBP_MASK) | newCbpBits;
            }
        }
        group = omdNextPrim(group, type);
    }
}

/* Not 0 would make the drawers leave the model out. Always 0 in this version. */
s32 op_md_packet_size_check(OmdH *model, u8 *packet, int count) {
    return 0;
}

void op_md_vn_index_sub(MdcTriangle *triangle, MdcVertexNormals *work);

/* Writes a list of the normals of each vertex to out: how many different ones its triangles use, then their indices. work
 * holds one fixed list per vertex. Returns the next free address behind the lists. */
sptr op_md_vn_index(OmdH *model, MdcNormalIndex *out, MdcVertexNormals *work)
{
    int i;
    MdcTriangleGroup *group;
    MdcTriangle *triangle;
    u16 *dst;
    u16 *src;
    s16 n;

    model->vna = (u8 *)out - (u8 *)model;
    model->flag |= OMD_NORMAL_INDEX;
    src = (u16 *)work;
    for (i = 0; i < model->vc; i++, src += sizeof(*work) / sizeof(*src)) {
        *src = 0;
    }
    group = mdcTriangleGroups(model);
    while (group->type != -1) {
        triangle = group->triangles;
        for (i = 0; i < group->count; i++, triangle++) {
            op_md_vn_index_sub(triangle, work);
        }
        group = (MdcTriangleGroup *)triangle;
    }
    dst = &out->normalCount;
    *dst = model->nc;
    dst = out->lists;
    for (i = 0; i < model->vc; i++) {
        src = (u16 *)(i * (int)sizeof(*work) + (uptr)work);
        n = *src++;
        *dst++ = n;
        for (; n > 0; n--) {
            *dst++ = *src++;
        }
    }
    return ((sptr)dst + 0xF) & (EE_ADDRESS_MASK & ~(uptr)0xF);
}

/* Adds the normals of one triangle to the lists of its three vertices. */
void op_md_vn_index_sub(MdcTriangle *triangle, MdcVertexNormals *work)
{
    MdcVertexNormals *list;
    s16 n;
    s16 *p;
    int i;

    /* Keep the first occurrence of each normal for this vertex. Unrolling
     * the three corners keeps their vertex and normal offsets constant. */
#define ADD_NORMAL(corner) \
    i = 0; \
    list = &work[(u16)triangle->vertex[corner]]; \
    n = list->count; \
    p = list->indices; \
    for (; i < n; i++, p++) { \
        if (*p == triangle->normal[corner]) goto next##corner; /* goto: normal already listed: skip the append */ \
    } \
    *p = triangle->normal[corner]; \
    list->count = n + 1; \
next##corner:
    ADD_NORMAL(0);
    ADD_NORMAL(1);
    ADD_NORMAL(2);
#undef ADD_NORMAL
}

/* Reads the three lights of the scene and the ambient light in the form the model drawers want: directions turned round,
 * w = 1, and the ambient colour as RGBA8. */
void op_ffxlight_to_omdlight(u8 *colors, u8 *directions, u32 *ambient)
{
    float color[4] __attribute__((aligned(16)));
    u32 packed;

    Sg_LightGetDir(0, directions);
    Sg_LightGetDir(1, directions + 0x10);
    Sg_LightGetDir(2, directions + 0x20);
    MMI_SQ_ZERO(0x30, directions);
    op_light_flip_directions(directions);
    Sg_LightGetColor(0, colors);
    Sg_LightGetColor(1, colors + 0x10);
    Sg_LightGetColor(2, colors + 0x20);
    MMI_SQ_ZERO(0x30, colors);
    EE_PROTO(int (*)(int, void *), Sg_LightGetColor)(3, color);
    __asm__("" : : "r"(0x70003F00)); /* DEBT(FAKE): the original loads the scratchpad base here and never uses it */
    OP_LIGHT_COLOR_RGBA(packed, color);
    *ambient = packed;
}

/* ambient light colour packed to RGBA8 */
u32 op_ffxambient_to_omdambient(void)
{
    float color[4] __attribute__((aligned(16)));
    u32 packed;

    EE_PROTO(int (*)(int, void *), Sg_LightGetColor)(3, color);
    __asm__("" : : "r"(0x70003F00)); /* DEBT(FAKE): the original loads the scratchpad base here and never uses it */
    OP_LIGHT_COLOR_RGB(packed, color);
    return packed;
}

/* Address of the model of entry index, or 0 if it has none. The resource holds addresses once it is relocated, before that
 * offsets from its start. */
void *op_oef2_entry_link(HeapCfg *resource, int index)
{
    T6_LtRes *entry = DISC_PTR(T6_LtRes, resource->res);
    OmdH *shape;

    if (DISC_ADDR(entry) > 0xFFFFF) {
        entry += index;
        shape = DISC_PTR(OmdH, entry->shape);
        if ((void *)shape == (void *)resource) {
            shape = 0;
        }
        return shape;
    }

    /* not relocated: both words are offsets from the resource */
    entry += index;
    entry = (T6_LtRes *)((u8 *)entry + (uptr)resource);
    shape = DISC_PTR(OmdH, entry->shape);
    if (shape == 0) {
        return 0;
    }
    return (u8 *)shape + (uptr)resource;
}

#if VU0_ASM
INCLUDE_HASM("game/op/op_md", op_md_spr_init);
#else
/* Prepares the scratchpad block at spr for one model: copies the request, resolves the vertex and normal tables, splits
 * the work buffer, and writes the constant part of the register packet at 0x100. Returns the copy of the request. */
OpMdDrawReq *op_md_spr_init(OmdH *omd, OpMdDrawReq *req, void *spr)
{
    ModelRenderScratch *scratch = MODEL_RENDER(spr);
    ModelCompactDraw *draw = MODEL_COMPACT(spr);
    OpMdDrawReq *copy = &scratch->state.request;
    u8 *work;

    __builtin_memcpy(copy, req, MODEL_REQUEST_PREFIX);
    vu0m_zero(&scratch->triangles, 16);
    if (copy->geometry.points == 0) {
        copy->geometry.points = (void *)((u8 *)omd + omd->va);
    }
    if (copy->geometry.normals == 0) {
        copy->geometry.normals = (u8 *)omd + omd->na;
    }
    work = copy->workBuffer;
    scratch->vertices = work;
    scratch->normals = work + omd->vc * 16;
    scratch->fog = scratch->normals + omd->nc * 16;

    draw->head.dma[0] = DMA_TAG_END(5);
    draw->head.dma[1] = 0;
    draw->head.gif[0] = MODEL_AD_TAG(4);
    draw->head.gif[1] = GIF_REGS_AD(8);
    draw->head.tex0.reg = GS_REG_TEX0_1;
    if (copy->drawId != 0) {
        draw->head.blend.alpha = MODEL_ALPHA(copy);
        draw->head.blend.fix = MODEL_ALPHA_FIX(copy);
    } else {
        draw->head.blend.alpha = omd->blend.bytes.alpha;
        draw->head.blend.fix = omd->blend.bytes.alphafix;
    }
    draw->head.blend.reg = GS_REG_ALPHA_1;
    draw->zbuf = copy->flags & MODEL_REQ_MODEL_ZBUF ? g_OpMdGsEnvPacket.zbuf.quad : g_GsEnvInitPacket.zbuf.quad;
    if (omd->flag & OMD_REGION_CLAMP) { /* clamp to the region of the request */
        draw->clamp.data = SCE_GS_SET_CLAMP(2, 2, (u16)req->left, (u16)req->right, (u16)req->top, (u16)req->bottom);
    } else {
        draw->clamp.data = omd->flag & OMD_TEXTURE_REPEAT ? GS_CLAMP_REPEAT : GS_CLAMP_EDGE;
    }
    draw->clamp.reg = GS_REG_CLAMP_1;
    return copy;
}
#endif

extern float g_OpMdEtcLightAngle0;
extern float g_OpMdEtcLightVec0[4];
extern float g_OpMdEtcLightAngle1;
extern float g_OpMdEtcLightVec1[4];
extern float g_OpMdEtcLightAngle2;
extern float g_OpMdEtcLightVec2[4];
extern float g_OpMdEtcLightAngle3;
extern float g_OpMdEtcLightVec3[4];
extern float g_OpMdEtcLightPositions[16];
extern u8 g_OpMdEtcPacket[];
extern u_long128 g_OpMdEtcLightMarkerColors[];
extern Vec4 g_OpMdEtcLightColors[4];

#define ETC_PACKETS ((u8 *)0x6C00000) /* fixed address, 108 MB: only the 128 MB of a development unit reach that far */
#define ETC_LIGHT_RADIANS(a) ((a) * 3.1415920257568359375f * 0.00048828125f)

/* a square on the screen where a light stands */
typedef struct {
    u_long128 color;
    s32 corner[2][4];
} EtcMarker;

typedef struct {
    u64 dma[2];
    u64 gif[2];
    EtcMarker markers[4];
} EtcMarkerPacket;

/* Draws a model lit by four lights that stand at the angles g_OpMdEtcLightAngle0 to 3 around it, and a square at each light. */
void opu_md_etc_draw(void *model, void *matrix, void *local, void *transform, void *packet)
{
    u8 pad[0x80]; /* DEBT(FAKE): unused 0x80 bytes of frame below the request block */
    OpMdDrawBlock block;
    float *buffer; /* the light positions, then the packet, as in the original */
    EtcMarkerPacket *chain;
    EtcMarker *marker;
    u_long128 *markerColor;
    int i;
    float component;
    float *light0 = g_OpMdEtcLightVec0;
    float *light1 = g_OpMdEtcLightVec1;
    float *light3;
    float *light2;

    light2 = g_OpMdEtcLightVec2;
    light3 = g_OpMdEtcLightVec3;
    buffer = g_OpMdEtcLightPositions;

    light0[0] = sin(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle0)) * 40.0;
    light0[1] = 0.0f;
    light0[2] = cos(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle0)) * 40.0;
    light1[0] = 0.0f;
    light1[1] = sin(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle1)) * 40.0;
    light1[2] = cos(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle1)) * 40.0;
    light2[0] = sin(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle2)) * 0.0;
    light2[1] = sin(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle2)) * 40.0;
    component = cos(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle2)) * 40.0;
    light2[2] = component;
    light3[0] = sin(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle3)) * 50.0;
    light3[1] = cos(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle3)) * 80.0;
    component = cos(ETC_LIGHT_RADIANS(g_OpMdEtcLightAngle3)) * 80.0;
    light3[2] = component;

    buffer[0] = -light0[0];
    buffer[1] = -light0[1];
    buffer[2] = -light0[2];
    buffer[3] = 1.0f;
    buffer[4] = -light1[0];
    buffer[5] = -light1[1];
    buffer[6] = -light1[2];
    buffer[7] = 1.0f;
    buffer[8] = -light2[0];
    buffer[9] = -light2[1];
    buffer[10] = -light2[2];
    buffer[11] = 1.0f;
    buffer[12] = -light3[0];
    buffer[13] = -light3[1];
    buffer[14] = -light3[2];
    buffer[15] = 1.0f;
    buffer = (float *)g_OpMdEtcPacket;
    chain = (EtcMarkerPacket *)buffer;
    chain->gif[0] = SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_SPRITE, 0, 3);
    chain->gif[1] = MODEL_REGS_SPRITE;
    marker = chain->markers;
    sceVu0RotTransPers(chain->markers[0].corner[0], transform, light0, 0);
    sceVu0RotTransPers(chain->markers[1].corner[0], transform, light1, 0);
    sceVu0RotTransPers(chain->markers[2].corner[0], transform, light2, 0);
    sceVu0RotTransPers(chain->markers[3].corner[0], transform, light3, 0);
    markerColor = g_OpMdEtcLightMarkerColors;
    for (i = 3; i >= 0; i--) {
        *(u_long128 *)marker->corner[1] = *(u_long128 *)marker->corner[0];
        __asm__(""); /* DEBT(ORDER): keeps the copy ahead of the loads */
        marker->corner[0][0] -= 0x100;
        marker->corner[0][1] -= 0x80;
        marker->corner[1][0] += 0x100;
        marker->corner[1][1] += 0x80;
        marker->color = *markerColor++;
        marker++;
    }
    op_packet_add_ot_after_ppp((OpChain10 *)buffer, ((u8 *)marker - (u8 *)buffer) / 16, 0, 0);
    sceVu0InversMatrix((u_long128 *)local, (const u_long128 *)local);
    block.request.flags = MODEL_REQ_FLOAT_VERTICES | MODEL_REQ_CULL_BACK | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_PATH3;
    block.request.workBuffer = packet;
    block.request.drawId = 0x88;
    block.request.textureOffsets.packed = 0;
    block.request.color.packed = 0x80808080;
    block.request.specular = 0x40404040;
    block.request.secondMatrix = matrix;
    block.request.matrix = matrix;
    block.request.lightColors = g_OpMdEtcLightColors;
    block.request.lightPositions = (Vec4 *)g_OpMdEtcLightPositions;
    block.request.localMatrix = local;
    block.request.packet = ETC_PACKETS;
    __builtin_memset(&block.request.geometry, 0, sizeof(ModelGeometry));
    block.request.x40 = 0;
    op_md_chara_path3(model, &block.request);
}

/* Draws a model with float vertices over PATH3 in a neutral colour, with default settings. */
void op_md_draw_map_test(OmdH *model, void *matrix, void *packet)
{
    OpMdDrawReq req;

    req.matrix = matrix;
    req.workBuffer = packet;
    req.drawId = 0x88;
    req.color.packed = 0x80808080;
    req.flags = MODEL_REQ_FLOAT_VERTICES | MODEL_REQ_CULL_BACK | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_PATH3;
    req.textureOffsets.packed = 0;
    req.uv.packed = 0;
    req.specular = 0;
    req.secondMatrix = 0;
    req.packet = 0;
    __builtin_memset(&req.geometry, 0, sizeof(ModelGeometry));
    req.x40 = 0;
    op_md_path3(model, &req);
}

extern s32 g_Op1MdDrawSavedRa;
extern u8 g_OpCameraMatrix[];
extern u8 g_OpScreenMatrix[];
void op_mul_m(void *a, void *b, void *c);
u8 *op_md_path3_clip(OmdH *omd, OpMdDrawReq *req);
u8 *op_md_path3_fog(OmdH *omd, OpMdDrawReq *req);
u8 *op_md_prim_ot_fog(OmdH *omd, OpMdDrawReq *req);
u8 *op_md_prim_ot(OmdH *omd, OpMdDrawReq *req);
u8 *op_md_one8_fog(OmdH *omd, OpMdDrawReq *req);
u8 *op_md_one8(OmdH *omd, OpMdDrawReq *req);

/* Draws one model with the renderer that the flags of the request ask for. Returns the next free address for packets. */
u8 *op1_md_draw(OmdH *omd, OpMdDrawReq *req)
{
    u32 flags;
#ifdef FFX_TARGET_INTL
    /* DEBT(REG): test PATH3 on the signed request word. Save the clip
     * test's input in a0 and its result in v0 for the normal draw. */
    s32 mode;
    register u32 clip __asm__("$4");
    register u32 doClip __asm__("$2");
#endif

    MIPS_STORE_RA(&g_Op1MdDrawSavedRa);
#ifdef FFX_TARGET_INTL
    clip = flags = mode = req->flags;
    if (!(mode & MODEL_REQ_PATH3) && (flags & OP_DRAW_DEFERRED)) {
        /* DEBT(REG): retain the packet and saved request across the
         * ordering table call. The transform stores use s0 as their base. */
        register OpDeferredPacket *pkt __asm__("$19");
        u_long128 header;
        register OpMdDrawReq *copy __asm__("$16");
        register OpMdDrawReq *saved __asm__("$20");
        void *secondMatrix;
        const u_long128 *in;
        s32 scale;
        s32 depth;
        u8 *next;

        /* Queue eight quadwords of request data after the packet header. */
        in = (const u_long128 *)req;
        header = in[0];
        pkt = (OpDeferredPacket *)req->packet;
        secondMatrix = req->secondMatrix;
        pkt->request[0] = header;
        /* DEBT(ORDER): write the first quadword relative to pkt before
         * deriving the two request pointers for the remaining stores. */
        __asm__ volatile("" : "+r"(pkt));
        copy = (OpMdDrawReq *)pkt->request;
        saved = copy;
        __asm__ volatile("" : "+r"(copy), "+r"(saved));
        ((u_long128 *)copy)[1] = in[1];
        ((u_long128 *)copy)[2] = in[2];
        ((u_long128 *)copy)[3] = in[3];
        ((u_long128 *)copy)[4] = in[4];
        ((u_long128 *)copy)[5] = in[5];
        ((u_long128 *)copy)[6] = in[6];
        ((u_long128 *)copy)[7] = in[7];
        OP_SAVE_TRANSFORMS(copy, req, secondMatrix, 128, 192, 32, 68);
        /* The original cursor is relative to pkt even when a second
         * transform extends past that offset. */
        next = (u8 *)pkt + 256;
        __asm__ volatile("" : "+r"(next)); /* DEBT(ORDER): advance before projecting the origin. */
        scale = 0x3000;
        OP_DRAW_DEPTH(depth, saved, scale);
        op_packet_add_ot_deferred(pkt, depth / scale, 0, 0, 0);
        pkt->object = omd;
        saved->flags |= MODEL_REQ_PATH3;
        saved->flags &= ~(OP_DRAW_DEFERRED | MODEL_REQ_ORDERED);

        if (omd->nc != 0) {
            /* DEBT(REG): keep the final row of light positions in v1. */
            register u_long128 last __asm__("$3");
            Vec4 *pos = (Vec4 *)(next + 64);
            void *local = next + 128;
            u_long128 *out = (u_long128 *)next;

            in = (const u_long128 *)req->lightColors;
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            out[3] = in[3];

            in = (const u_long128 *)req->lightPositions;
            out[4] = in[0];
            out[5] = in[1];
            out[6] = in[2];
            __asm__ volatile("" : "+r"(saved)); /* DEBT(ORDER): defer updating the saved pointers. */
            last = in[3];
            out[7] = last;

            in = (const u_long128 *)req->localMatrix;
            out[8] = in[0];
            out[9] = in[1];
            out[10] = in[2];
            out[11] = in[3];

            saved->lightColors = (Vec4 *)next;
            saved->lightPositions = pos;
            saved->localMatrix = local;
            next += 192;
        }
        if (req->flags & MODEL_REQ_CLIP) {
            u_long128 *out = (u_long128 *)next;

            in = (const u_long128 *)req->viewMatrix;
            out[0] = in[0];
            out[1] = in[1];
            out[2] = in[2];
            out[3] = in[3];
            saved->viewMatrix = next;
            next += 64;
        }
        return next;
    }
    doClip = clip & MODEL_REQ_CLIP;
    if (doClip) {
#else
    flags = req->flags;
    if (flags & MODEL_REQ_CLIP) {
#endif
        return op_md_path3_clip(omd, req);
    } else if (flags & MODEL_REQ_PATH3) {
        if (flags & MODEL_REQ_FOG) {
            return op_md_path3_fog(omd, req);
        } else {
            return op_md_path3(omd, req);
        }
    } else if (flags & MODEL_REQ_ORDERED) {
        if (flags & MODEL_REQ_FOG) {
            return op_md_prim_ot_fog(omd, req);
        } else {
            return op_md_prim_ot(omd, req);
        }
    } else {
        if (flags & MODEL_REQ_FOG) {
            return op_md_one8_fog(omd, req);
        } else {
            return op_md_one8(omd, req);
        }
    }
}

/* Draws all parts of a character model, each with its own matrix below rootMatrix. Without cameraMatrix or screenMatrix the
 * ones of the current view are used. */
u8 *op1_mdc_draw(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix)
{
    u8 cameraScreen[0x40];
    u8 partScreen[0x40];
    u8 partLocal[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *savedMatrix;
    void *savedLocalMatrix HOST_ONLY(= req->localMatrix); /* never set in the original: a wrong pointer is restored */
    MdcModelEntry *part;
    int i;
    u8 *ret;

    savedMatrix = req->matrix;
    req->matrix = partScreen;
    req->localMatrix = partLocal;
    if (cameraMatrix == 0) {
        cameraMatrix = g_OpCameraMatrix;
    }
    if (screenMatrix == 0) {
        screenMatrix = g_OpScreenMatrix;
    }
    op_mul_m(cameraScreen, screenMatrix, cameraMatrix);
    part = mdc->entries;
    i = mdc->count;
    ret = req->packet;
    for (; i > 0; i--, part++) {
        op_mul_m(partLocal, rootMatrix, part->mat);
        op_mul_m(partScreen, cameraScreen, partLocal);
        op_md_chara_path3(mdcModel(part), req);
    }
    req->matrix = savedMatrix;
    req->localMatrix = savedLocalMatrix;
    return ret;
}

/* The same for a reflection map (op_md_ref_nolight). envRootMatrix turns the normals that select the place in envTex. */
sptr op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, const Oef2Texture *envTex, float scale, void *envRootMatrix)
{
    u8 cameraScreen[0x40];
    u8 partScreen[0x40];
    u8 partLocal[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *savedMatrix;
    void *savedLocalMatrix HOST_ONLY(= req->localMatrix); /* never set in the original: a wrong pointer is restored */
    MdcModelEntry *part;
    int i;

    savedMatrix = req->matrix;
    req->matrix = partScreen;
    req->localMatrix = partLocal;
    if (cameraMatrix == 0) {
        cameraMatrix = g_OpCameraMatrix;
    }
    if (screenMatrix == 0) {
        screenMatrix = g_OpScreenMatrix;
    }
    op_mul_m(cameraScreen, screenMatrix, cameraMatrix);
    part = mdc->entries;
    for (i = mdc->count; i > 0; i--, part++) {
        op_mul_m(partLocal, rootMatrix, part->mat);
        op_mul_m(partScreen, cameraScreen, partLocal);
        op_mul_m(partLocal, envRootMatrix, part->mat);
        op_md_ref_nolight(mdcModel(part), req, envTex, scale);
    }
    req->matrix = savedMatrix;
    req->localMatrix = savedLocalMatrix;
    return (sptr)req->packet;
}

/* Number of triangles in the triangle groups of all parts. */
int op_mdc_triangle_count(MdcHdr *mdc)
{
    int total = 0;
    int i;
    MdcModelEntry *part = mdc->entries;
    MdcTriangleGroup *group;

    for (i = 0; i < mdc->count; part++, i++) {
        group = mdcTriangleGroups(mdcModel(part));
        while (group->type == MDC_TRIANGLE_GROUP) {
            total += group->count;
            group = (MdcTriangleGroup *)((u8 *)group + group->count * sizeof(MdcTriangle));
            group++;
        }
    }
    return total;
}

/* Sets min and max (xyz) to the box around all vertices of all parts, each vertex transformed by its part's matrix and then by
 * matrix. The box is kept in $vf16 and $vf17; it starts inside out, at +-2^24. */
void op_md_list_bounds(MdcHdr *mdc, void *matrix, float *min, float *max)
{
    float partMatrix[4][4];
    int i;
    MdcModelEntry *part;

    min[0] = min[1] = min[2] = 16777216.0f;
    max[0] = max[1] = max[2] = -16777216.0f;
    VU0_LQC2(16, 0, min);
    VU0_LQC2(17, 0, max);
    part = mdc->entries;
    for (i = mdc->count; i > 0; i--, part++) {
        register OmdH *mesh __asm__("$16") = (OmdH *)part->pkt; /* DEBT(REG): retain mesh in s0 across the matrix call setup. */
        Vec4 *vertices = (Vec4 *)(mesh->va + (sptr)mesh);
        int vertexCount = mesh->vc;

        op_mul_m(partMatrix, matrix, part->mat);
        OP_MD_BBOX_TRANSFORM_VERTS(partMatrix, vertices, vertexCount);
    }
    VU0_SQC2(16, 0, min);
    VU0_SQC2(17, 0, max);
}

extern u8 g_OpModelOrderingTable[];
extern u8 g_OpFogParam[];
extern u32 g_OpTexSizeTable[];
extern char g_OpMdOne8LightErrMsg[];
extern char g_OpMdOnefLightErrMsg[];
extern char g_OpMdCharaPath3Fmt[];
extern char g_OpMdDrawZbufLightErrMsg[];
extern void op_matrix_light4_vector(void *, void *, void *);
extern void op_md_vertex_point4_s16(void *, void *, void *);
extern void op_md_vertex_point4_float(void *, void *, void *);
extern OpMdDrawReq *op_md_spr_init(OmdH *omd, OpMdDrawReq *req, void *spr);
extern void op_md_ref_uv_make(OmdH *omd, OpMdDrawReq *request, u8 *unused, Vec4 *uv, int scale, u32 width, u32 height);
void op_md_normal_light4_plus_ffx(void *omd, void *req, void *spr);
void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
void func_002EA328(int code);

/* DEBT(ORDER): scalar pointers keep the texture and UV reads ahead of
 * packet stores on EE GCC. Direct union reads change the schedule. */
static inline u16 opTextureBase(const u16 *base) { return *base; }
static inline u32 opUvOffset(const s32 *offset) { return *offset; }
static inline u32 opTex0Word(const u32 *words, int index) { return words[index]; }

/* Faces of a group. A function of its own only because the bytes of op_md_path3_clip ask for it: its four calls there decide the
 * order of two loads far in front of them (the size of gcse's table). op_md_chara_path3 reads the member itself: there the bytes
 * do not allow the call. */
static inline s16 omdPrimCount(const OmdPrimH *prim) { return prim->pc; }

/* The two words of TEX0 for a group: its own TEX0, with the texture and palette base moved by the offsets of the request */
#define MODEL_TEX0_LOW(prim, request) \
    (opTex0Word((prim)->tex0.words, 0) + opTextureBase(&(request)->textureOffsets.base.texture))
#define MODEL_TEX0_HIGH(prim, request) \
    (opTex0Word((prim)->tex0.words, 1) + (opTextureBase(&(request)->textureOffsets.base.palette) << TEX0_CBP_SHIFT))

#include "op_md_vu0.h"

/* DEBT(CAST): The quad paths save a raw packet word on the stack.
 * Direct pointer loads change scheduling around the draw counters. */
static inline u32 modelPacketWord(const u8 *scratch)
{
    return *(const u32 *)(scratch + offsetof(ModelRenderScratch, state.request.packet));
}

/* Shared setup helpers for the duplicated OMD model renderer paths. */
#define OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2) \
    { \
        OP_MD_UNPACK_COLOR_STORE((reqBuf)->color.packed, spr2); \
        OP_MD_UNPACK_SPECULAR(&(reqBuf)->specular, spr2); \
    }

#define OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, texTab, reqBuf) \
    { \
        u32 scrollU = opUvOffset(&(reqBuf)->uv.offset.u); \
        u32 scrollV = opUvOffset(&(reqBuf)->uv.offset.v); \
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV); \
    }

#define OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, texTab, reqBuf) \
    { \
        u32 *sizeTable = (texTab); \
        u32 scrollU = opUvOffset(&(reqBuf)->uv.offset.u); \
        u32 scrollV = opUvOffset(&(reqBuf)->uv.offset.v); \
        OP_MD_OT_UV_SCROLL(spr2, sizeTable, scrollU, scrollV); \
    }

#define OP_MD_ADD_STAT_S8(field, cnt) \
    { \
        OpDrawStats *stats = &g_OpDrawStats; \
        s32 submitted = stats->field; \
        stats->field = submitted + (cnt); \
    }

#define OP_MD_KEEP_PTBYTE(v) __asm__ volatile("" : "+r"(v)) /* DEBT(ORDER): keep sll in b next_prim delay slot */

/* Header of the groups MDC_TRIANGLE_GROUP, OMD_EXTENDED_G3 and OMD_EXTENDED_GT3. Only the last one uses the two extra
 * registers here. */
typedef struct {
    OmdPrimH header;
    u64 tex0;
    u64 primitive;
} OmdExtendedGroup;

static inline void opMdCopyRequest(OpMdDrawReq *dst, const u8 *src)
{
    OP_MD_COPY_REQUEST(dst, src, 0);
    OP_MD_COPY_REQUEST(&dst->uv, src + 0x10, 1);
    OP_MD_COPY_REQUEST(&dst->matrix, src + 0x20, 2);
    OP_MD_COPY_REQUEST(&dst->viewMatrix, src + 0x30, 3);
    OP_MD_COPY_REQUEST(&dst->x40, src + 0x40, 4);
}

/* Draws a model through the ordering table: every face becomes a packet of its own, with DMA tag and settings, built in
 * the scratchpad, copied to request.packet and linked into g_OpModelOrderingTable at the depth of the face. Groups of the
 * types with L are lit, by four directional or four point lights. op_md_prim_ot_fog is the version with fog, op_md_one8
 * gives the whole model one depth. Returns the free memory behind the packets. */
u8 *op_md_prim_ot(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* the lights relative to the model */
    u32 savedPacket; /* address of the packets, for OP_MD_DRAW_OT_QUAD_TEX* */
    u8 *reqPtr = (u8 *)reqArg; /* the request as given, then its copy in the scratchpad */
    u8 *spr2;
    u8 *vtxBuf;
    register u8 *spr __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    u8 *normBuf;
    s32 count;
    OmdPrimH *prim;
    int spIdx;

    (void)stackPad;

    if (op_md_packet_size_check(omd, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        u8 *nextSpr;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        nextSpr = spr + MODEL_SCRATCH_SIZE_OT;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        spTab[spIdx] = nextSpr;
    }

    /* the request, copied to the scratchpad and completed */
    opMdCopyRequest(reqBuf, reqPtr);
    reqPtr = (u8 *)reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.points);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and lit normals in the work buffer, 16 bytes each */
    {
        s32 vertexCount = omd->vc;
        u8 *vertices = reqBuf->workBuffer;
        u8 *normals = vertices + (vertexCount << 4);
        u32 flags;

        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = normals;
        flags = reqBuf->flags;
        if (!(flags & MODEL_REQ_POINT_LIGHTS)) {
            if ((flags | omd->flag) & MODEL_REQ_FLOAT_VERTICES) {
                OP_MD_TRANSFORM_VERTS_DUAL(omd, reqPtr, spr2);
            } else {
                OP_MD_TRANSFORM_VERTS_ONE8(omd, reqPtr, spr2);
            }
            if (omd->nc != 0 && !(flags & MODEL_REQ_UNLIT)) {
                u8 *normalSrc;
                u8 *normalDst = MODEL_RENDER(spr)->normals;

                op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                normalSrc = reqBuf->geometry.normals;
                for (count = omd->nc; count > 0; count--) {
                    OP_MD_LIGHT_NORMAL_S16(normalSrc, normalDst);
                    normalDst += 0x10;
                    normalSrc += 6;
                }
            }
        } else {
            op_md_vertex_point4_s16(omd, reqBuf, spr);
        }

        /* the settings of the model, the same in every packet */
        {
            GsEnvPacket *initEnv;
            GsEnvPacket *packetEnv;
            u8 *vertexRows = MODEL_RENDER(spr)->vertices;
            u8 *normalRows = MODEL_RENDER(spr)->normals;
            s32 primOffset = omd->pa;
            vtxBuf = vertexRows;
            normBuf = normalRows;
            prim = (OmdPrimH *)((u8 *)omd + primOffset);
            initEnv = &g_GsEnvInitPacket;
            packetEnv = &g_OpMdGsEnvPacket;
            MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(5);
            MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(5);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;

            if (reqBuf->drawId != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
            MODEL_FULL(spr)->test = gsEnvQuad(&packetEnv->test);
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
            if (omd->flag & OMD_TEXTURE_REPEAT) {
                MODEL_FULL(spr)->clamp.data = GS_CLAMP_REPEAT;
            } else {
                MODEL_FULL(spr)->clamp.data = GS_CLAMP_EDGE;
            }
            MODEL_FULL(spr)->clamp.reg = GS_REG_CLAMP_1;
            OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
            MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
        }
    }

    /* one case per type of group, up to the end mark */
    {
        u32 ptByte = (u8)prim->ptype; /* type of the group, read before the wait for its predecessor */
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
        case OMD_G3:
        case OMD_G3L:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(9);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 8);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_TRI);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            {
                s32 type = prim->ptype;
                prim++;
                if (type == OMD_G3L) {
                    goto lit_tri_untex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr2, vtxBuf);
            ptByte = (u8)prim->ptype;
            goto tail_0; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_GT3:
        case OMD_GT3L:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(13);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 12);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_TRI);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            {
                s32 type = prim->ptype;
                prim++;
                if (type == OMD_GT3L) {
                    goto lit_tri_tex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_TRI_TEX(prim, count, spr2, vtxBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_G4:
        case OMD_G4L:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(11);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD, 10);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_QUAD);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            {
                s32 type = prim->ptype;
                prim++;
                if (type == OMD_G4L) {
                    goto lit_quad_untex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_QUAD_UNTEX(prim, count, spr2, vtxBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_GT4:
        case OMD_GT4L:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(16);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 15);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_QUAD);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            count = omdPrimCount(prim);
            {
                register s32 submitted __asm__("$3") = g_OpDrawStats.submittedQuads; /* DEBT(REG): keep the submitted count in $3 across the adjacent packet operations. */
                u32 *savePtr = &savedPacket;
                u32 packetWord;
                s32 type;
                __asm__("" : "+r"(savePtr)); /* DEBT(ORDER): compute &savedPacket before addu */
                g_OpDrawStats.submittedQuads = submitted + count;
                packetWord = modelPacketWord(spr2);
                *savePtr = packetWord;
                type = prim->ptype;
                __asm__(""); /* DEBT(ORDER): lb pt before li 7 */
                prim++;
                if (type == OMD_GT4L) {
                    goto lit_quad_tex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_QUAD_TEX(prim, count, spr2, vtxBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6; /* DEBT(GOTO): preserve ee-gcc CFG */

        tail_0: /* as in tail_4, a do loop like the one in tail_2 is 2 instructions longer here */
            if (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY) {
                goto tail_0; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        lit_tri_untex:
            OP_MD_DRAW_OT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_2:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        lit_tri_tex:
            OP_MD_DRAW_OT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_4:
            if (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY) {
                goto tail_4; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        lit_quad_untex:
            OP_MD_DRAW_OT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_6:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        lit_quad_tex:
            OP_MD_DRAW_OT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        default:
            break;
        }
    }

    {
        int depth;

        g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
        g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
        depth = g_OpScratchStackIdx;
        g_OpScratchStackIdx = depth - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

/* op_md_prim_ot with fog: each vertex gets a fog value for the GS and a scale for its colour, both from its depth and
 * g_OpFogParam. There is no lighting, and a group of a type with L ends the loop. */
u8 *op_md_prim_ot_fog(OmdH *omd, OpMdDrawReq *reqArg)
{
    volatile u32 savedPacket; /* DEBT(FAKE): volatile only keeps the store, the packet word is never read back */
    u8 *reqPtr = (u8 *)reqArg; /* the request as given, then its copy in the scratchpad */
    register u8 *spr2 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    register u8 *vtxBuf __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    u8 *fogBuf;
    s32 count;
    OmdPrimH *prim;
    int spIdx;

    if (op_md_packet_size_check(omd, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        u8 *nextSpr;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        nextSpr = spr + MODEL_SCRATCH_SIZE_OT;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        spTab[spIdx] = nextSpr;
    }

    /* the request, copied to the scratchpad and completed */
    opMdCopyRequest(reqBuf, reqPtr);
    reqPtr = (u8 *)reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.points);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and one fog value for each in the work buffer, 16 bytes each */
    {
        register u8 *vertices __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *fog __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */

        MODEL_RENDER(spr)->vertices = vertices;
        fog = vertices + (omd->vc << 4);
        MODEL_RENDER(spr)->fog = fog;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, g_OpFogParam);
        vtxBuf = vertices;
        fogBuf = fog;
    }

    /* the settings of the model, the same in every packet */
    {
        GsEnvPacket *initEnv;
        GsEnvPacket *packetEnv;

        MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(5);
        MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(5);
        MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
        initEnv = &g_GsEnvInitPacket;
        packetEnv = &g_OpMdGsEnvPacket;
        prim = omdPrimitives(omd);
        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
        MODEL_FULL(spr)->test = gsEnvQuad(&packetEnv->test);
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
        if (omd->flag & OMD_TEXTURE_REPEAT) {
            MODEL_FULL(spr)->clamp.data = GS_CLAMP_REPEAT;
        } else {
            MODEL_FULL(spr)->clamp.data = GS_CLAMP_EDGE;
        }
        MODEL_FULL(spr)->clamp.reg = GS_REG_CLAMP_1;
        OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
        MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
    }

    /* one case per type of group, up to the end mark */
    {
        u32 ptByte = (u8)prim->ptype; /* type of the group, read before the wait for its predecessor */
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
        case OMD_G3:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(9);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_FOG, 8);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_TRI);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_0; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_GT3:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(13);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_TRI);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_G4:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(11);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 10);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_QUAD);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            prim++;
            OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_GT4:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(16);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 15);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_QUAD);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            count = omdPrimCount(prim);
            {
                register s32 submitted __asm__("$3") = g_OpDrawStats.submittedQuads; /* DEBT(REG): the packet word below takes $2 */

                g_OpDrawStats.submittedQuads = submitted + count;
            }
            savedPacket = modelPacketWord(spr2);
            __asm__(""); /* DEBT(ORDER): sw $v0, 0($sp) before addiu prim */
            prim++;
            OP_MD_DRAW_OT_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        tail_0:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_2:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_4:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        tail_6:
            do {
            } while (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY);
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

        default:
            break;
        }
    }
    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    {
        int depth = g_OpScratchStackIdx;

        g_OpScratchStackIdx = depth - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

#ifdef FFX_TARGET_INTL
/* Group 8 contains one strip. The header counts vertices and completed triangles separately. */
enum { OMD_G3_STRIP = 8 };
typedef struct {
    u8 prefix[6];
    u16 triangles;
    u8 reserved[8];
} OmdStripGroup;

extern s32 g_OpMdStripVertexCount;
extern u_long128 g_OpMdStripEndPacket[2];
#endif

/* Draws a model at once over PATH3, in the order of its groups. The settings are sent once per group, the faces follow
 * in batches from the scratchpad. Lights as in op_md_prim_ot; also draws the extended groups, of which OMD_EXTENDED_GT3
 * brings a second TEX0 and a PRIM value. Nothing goes to memory: request.packet is returned as it came. */
u8 *op_md_path3(OmdH *omd, OpMdDrawReq *reqBuf)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* the lights relative to the model */
    uptr vertexCount;
    u8 *normalDst;
    s32 count;
    OmdPrimH *prim;
    s32 groupType;
    u8 *spr2;
    u8 *vtxBuf;
    u8 *spr;
    u8 *normBuf;
    s32 index; /* vertex count, later the scratch stack index */
    int spIdx;

    (void)stackPad;
    __asm__ volatile("" : : ); /* DEBT(ORDER): empty in retail; volatile with operand lists: the prologue stays apart and the call below gets its arguments moved again */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        spTab[spIdx] = spr + MODEL_SCRATCH_SIZE;
    }
    reqBuf = op_md_spr_init(omd, reqBuf, spr);
    MODEL_CLEAR_COUNTERS(spr2);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and lit normals in the work buffer, 16 bytes each */
    {
        u8 *vertices = reqBuf->workBuffer;
        u8 *normals;
        u32 flags;
        index = omd->vc;
        vertexCount = (u16)omd->vc;
        normals = vertices + (index << 4);
        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = normals;
        flags = reqBuf->flags;
        if (!(flags & MODEL_REQ_POINT_LIGHTS)) {
            if ((flags | omd->flag) & MODEL_REQ_FLOAT_VERTICES) {
                OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
            } else {
                OP_MD_TRANSFORM_VERTS_ONE8(omd, reqBuf, spr2);
            }
            if (omd->nc != 0) {
                if (!(flags & MODEL_REQ_UNLIT)) {
                    normalDst = MODEL_RENDER(spr)->normals;
                    op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                    OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                    {
                        u8 *normalSrc = reqBuf->geometry.normals;
                        for (count = omd->nc; count > 0; count--) {
                            OP_MD_LIGHT_NORMAL_S16(normalSrc, normalDst);
                            normalDst += 0x10;
                            normalSrc += 6;
                        }
                    }
                } else {
                    op_md_white_vectors(omd, (sptr)reqBuf, MODEL_RENDER(spr));
                }
            }
        } else {
            /* four point lights: the light depends on the position, so vertices and normals go together */
            u32 modelFlags = omd->flag;
            u8 *vertexDst = vertices;
            normalDst = normals;
            if ((flags | modelFlags) & MODEL_REQ_FLOAT_VERTICES) {
                if (modelFlags & OMD_NORMAL_INDEX) {
                    OP_MD_SKIN_TRANSFORM_AND_LIGHT(reqBuf, omd, vertexCount, normalDst, vertexDst);
                } else {
                    op_md_vertex_point4_float(omd, reqBuf, spr);
                }
            } else {
                op_md_vertex_point4_s16(omd, reqBuf, spr);
            }
        }

        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;
        prim = omdPrimitives(omd);
        OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    }

    /* One pass per group of primitives. The type is read once in front of the loop and once at the end of each pass; the end
     * mark goes to default, which closes the model. */
    groupType = prim->ptype;
    for (;;) {
        switch (groupType) {
        case OMD_G3:
        case OMD_G3L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
            OP_MD_KICK_STATE(spr2);
            {
                s32 type;
                count = omdPrimCount(prim);
                g_OpDrawStats.submittedTriangles += count;
                type = prim->ptype;
                prim++;
                if (type == OMD_G3L) {
                    goto lit_tri_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            }
            OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr2, vtxBuf);
            break;

        case OMD_GT3:
        case OMD_GT3L:
            {
                MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
                MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
                MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
                MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
                OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            }
            {
                s32 type;
                count = omdPrimCount(prim);
                g_OpDrawStats.submittedTriangles += count;
                type = prim->ptype;
                prim++;
                if (type == OMD_GT3L) {
                    goto lit_tri_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            }
            OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr2, vtxBuf);
            break;

        case OMD_G4:
        case OMD_G4L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD, 8);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
            OP_MD_KICK_STATE(spr2);
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            {
                s32 type = prim->ptype;
                prim++;
                if (type == OMD_G4L) {
                    goto lit_quad_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            }
            OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr2, vtxBuf);
            break;

        case OMD_GT4:
        case OMD_GT4L:
            {
                MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
                MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
                MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
                MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
                OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            }
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            {
                s32 type = prim->ptype;
                prim++;
                if (type == OMD_GT4L) {
                    goto lit_quad_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            }
            OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr2, vtxBuf);
            break;

#ifdef FFX_TARGET_INTL
        case OMD_G3_STRIP:
            MODEL_RENDER(spr)->primitiveTag.control = SCE_GIF_SET_TAG(1, 0, 1, MODEL_QUAD, 0, 2);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_VERTEX;
            /* Subsequent packets continue the same strip without setting PRIM again. */
            *(u64 *)(spr + 0x1D0) = SCE_GIF_SET_TAG(1, 0, 0, MODEL_QUAD, 0, 2);
            MMI_SQ_ZERO(0x1C0, spr2); /* clip history, restart and winding */
            OP_MD_KICK_STATE(spr2);
            count = prim->pc;
            if (g_OpMdStripVertexCount != 0) {
                /* DEBT(ORDER): ee-gcc replaces this branch with movn without the empty barrier. */
                __asm__ volatile("" : : );
                count = g_OpMdStripVertexCount;
            }
            goto draw_strip;
#endif

        case OMD_EXTENDED_G3:
            {
                s32 records = prim->pc;
                if (records == 0) {
                    prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                    break;
                }
                MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
                MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
                OP_MD_KICK_STATE(spr2);
                {
                    count = records;
                    prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                    g_OpDrawStats.submittedTriangles += count;
                }
            }
            OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr2, vtxBuf);
            break;

        case OMD_EXTENDED_GT3:
#ifdef FFX_TARGET_INTL
            count = omdPrimCount(prim);
            if (count == 0) {
#else
            if (prim->pc == 0) {
#endif
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                break;
            }
            {
                MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
                MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
                MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
                MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            }
            OP_MD_OT_UV_SCROLL_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
            {
                u64 secondTex0;
                MODEL_DRAW(spr)->dma[0] = DMA_TAG_END(6);
                MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(5);
                MODEL_EXTRA(spr)->primitive.data = ((OmdExtendedGroup *)prim)->primitive;
                secondTex0 = ((OmdExtendedGroup *)prim)->tex0;
                if (secondTex0 == 0) {
                    secondTex0 = ((ModelPackedTex *)spr)->tex0.data;
                }
                MODEL_EXTRA(spr)->tex0.data = secondTex0;
                MODEL_EXTRA(spr)->tex0.reg = GS_REG_TEX0_1;
            }
#ifndef FFX_TARGET_INTL
            func_002B37A0();
#endif
            OP_MD_KICK_STATE(spr2);
            {
#ifndef FFX_TARGET_INTL
                count = omdPrimCount(prim);
#endif
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                g_OpDrawStats.submittedTriangles += count;
            }
            OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr2, vtxBuf, normBuf);
            break;

        lit_tri_untex:
            OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            break;

        lit_tri_tex:
            OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            break;

        lit_quad_untex:
            OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            break;

        lit_quad_tex:
            OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            break;

#ifdef FFX_TARGET_INTL
        draw_strip:
            g_OpDrawStats.submittedTriangles += ((OmdStripGroup *)prim)->triangles;
            prim++;
            OP_MD_DRAW_DIRECT_STRIP(prim, count, spr2, vtxBuf, g_OpMdStripEndPacket);
            /* The strip terminates the model. */
#endif
        default:
            g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
            g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
            OP_MD_WAIT_GIF_DMA();
            index = g_OpScratchStackIdx;
            g_OpScratchStackIdx = index - 1;
            return MODEL_RENDER(spr)->state.request.packet;
        }
        groupType = prim->ptype;
    }
}

/* op_md_path3 with the fog of op_md_prim_ot_fog: only the four types without light, and no extended groups. */
u8 *op_md_path3_fog(OmdH *omd, OpMdDrawReq *req)
{
    u32 stackPad[40]; /* DEBT(PADDING): preserve original 0x130 leaf stack frame */
    s32 count;
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OmdPrimH *prim;
    u8 *spr2;
    u8 *spr;
    s32 index; /* table offset, later the scratch stack index */
    OpMdDrawReq *reqBuf;
    u8 *fogBuf;
    GsEnvPacket *initEnv;
    GsEnvPacket *packetEnv;

    (void)stackPad;
    __asm__(""); /* DEBT(ORDER): keep prologue saves before g_OpScratchStackIdx load */

    {
        int idx = g_OpScratchStackIdx;
        u8 **stack = g_OpScratchStack.cursor;

        spr = stack[idx];
        idx++;
        g_OpScratchStackIdx = idx;
        spr2 = spr;
        stack[idx] = spr + MODEL_SCRATCH_SIZE;
    }
    reqBuf = &MODEL_RENDER(spr)->state.request;
    /* the request, copied to the scratchpad and completed */
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *table = reqBuf->geometry.points;
        void *points;
        void *normals;

        if (table == 0) {
            index = omd->va;
            points = (u8 *)omd + index;
        } else {
            points = table;
        }
        normals = reqBuf->geometry.normals;
        if (normals == 0) {
            normals = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.points = points;
        reqBuf->geometry.normals = normals;
    }
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and one fog value for each in the work buffer, 16 bytes each */
    {
        register u8 *vertices __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *fog __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */

        MODEL_RENDER(spr)->vertices = vertices;
        fog = vertices + (omd->vc << 4);
        MODEL_RENDER(spr)->fog = fog;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, req, spr2, g_OpFogParam);
        vtxBuf = vertices;
        fogBuf = fog;
    }

    /* the settings of the model */
    initEnv = &g_GsEnvInitPacket;
    packetEnv = &g_OpMdGsEnvPacket;
    prim = (OmdPrimH *)((u8 *)omd + omd->pa);
    MODEL_DRAW(spr)->dma[0] = DMA_TAG_END(5);
    MODEL_DRAW(spr)->dma[1] = 0ULL;
    MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(4);
    MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(4);
    MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;

    if ((s16)reqBuf->drawId != 0) {
        MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
        MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
    } else {
        MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
        MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
    }
    MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
    if (reqBuf->flags & MODEL_REQ_MODEL_ZBUF) {
        MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&packetEnv->zbuf);
    } else {
        MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
    }
    if (omd->flag & OMD_TEXTURE_REPEAT) {
        MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_REPEAT;
    } else {
        MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_EDGE;
    }
    MODEL_COMPACT(spr)->clamp.reg = GS_REG_CLAMP_1;

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_FOG, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 8);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    index = g_OpScratchStackIdx;
    g_OpScratchStackIdx = index - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

/* op_md_path3 with clipping: a face that crosses an edge of the view is cut there and sent as a triangle fan, where the
 * other drawers send or drop whole faces. Needs request.viewMatrix for the clip matrix, and keeps three rows per vertex:
 * on the screen, as read, and in clip space. The colours are not lit. */
u8 *op_md_path3_clip(OmdH *omd, OpMdDrawReq *reqArg)
{
    register void *specularOrRows __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation. Then the rows of vertices as read. */
    u_long128 *mvp;
    float *clipMtx;
    u8 *vertSrc;
    s32 count;
    u8 *spr2;
    u8 *spr;
    OpMdDrawReq *reqBuf;
    register u32 reserved __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OmdPrimH *prim;
    u8 *rawRows;
    u32 colorOrBias; /* The colour, then the offset on z. */
    s32 index; /* table offset, later the scratch stack index */
    int spIdx;

    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **stack = g_OpScratchStack.cursor;
        spr = stack[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        stack[spIdx] = spr + MODEL_SCRATCH_SIZE;
    }

    opMdCopyRequest(reqBuf, (u8 *)reqArg);
    MODEL_CLEAR_COUNTERS(spr2);

    {
        u8 *points = (void *)reqBuf->geometry.points;
        if (points == 0) {
            vertSrc = (u8 *)omd + omd->va;
        } else {
            vertSrc = points;
        }
    }
    {
        void *table = reqBuf->geometry.normals;
        u8 *normSrc;

        if (table == 0) {
            normSrc = (u8 *)omd + omd->na;
        } else {
            normSrc = table;
        }
        reqBuf->geometry.normals = normSrc;
    }
    reqBuf->geometry.points = (T6_LtPt *)vertSrc;

    colorOrBias = reqBuf->color.packed;
    OP_MD_UNPACK_COLOR(colorOrBias);
    OP_MD_STORE_COLOR(spr2);
    specularOrRows = &reqBuf->specular;
    OP_MD_UNPACK_SPECULAR(specularOrRows, spr2);

    /* clip matrix: a projection behind request.viewMatrix */
    clipMtx = MODEL_RENDER(spr)->clipMatrix.values;
    {
        float one = 1.0f;
        op_unit_m(clipMtx);
        MODEL_RENDER(spr)->clipMatrix.values[0] = one;
        clipMtx[5] = one;
        clipMtx[11] = one;
        clipMtx[15] = 0.0f;
        clipMtx[10] = 1.000030517578125f;
        clipMtx[14] = -2.000030517578125f;
        op_mul_m(clipMtx, clipMtx, reqBuf->viewMatrix);
    }

    {
        register u8 *screenRows __asm__("$7") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        sptr vertexCount;
        register u8 *clipRows __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register sptr value __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        mvp = (u_long128 *)reqBuf->matrix;
        colorOrBias = 0;

        /* three rows per vertex in the work buffer: on the screen, as read, in clip space */
        MODEL_RENDER(spr)->normals = screenRows;
        {
            register s32 clipOffset __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            vertexCount = omd->vc;
            MODEL_RENDER(spr)->modelMatrix.row[0] = mvp[0];
            value = vertexCount << 4;
            clipOffset = vertexCount << 5;
            specularOrRows = screenRows + value;
            clipRows = screenRows + clipOffset;
            MODEL_RENDER(spr)->vertices = specularOrRows;
            MODEL_RENDER(spr)->modelMatrix.row[1] = mvp[1];
            MODEL_RENDER(spr)->clip = clipRows;
        }
        {
            u32 requestFlags = reqBuf->flags;
            u32 modelFlags;
            u8 *src;
            u8 *screenDst;
            u8 *clipDst;
            u8 *rawDst;
            MODEL_RENDER(spr)->modelMatrix.row[2] = mvp[2];
            modelFlags = omd->flag;
            MODEL_RENDER(spr)->modelMatrix.row[3] = mvp[3];
            if ((requestFlags | modelFlags) & MODEL_REQ_FLOAT_VERTICES) {
                s32 remaining;

                value = (sptr)clipMtx;
                src = vertSrc;
                screenDst = screenRows;
                clipDst = clipRows;
                rawDst = specularOrRows;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)value, colorOrBias);
                for (remaining = vertexCount; remaining > 0; remaining--) {
                    OP_MD_TRANSFORM_CLIP_VERT_F32(src, screenDst, rawDst, clipDst);
                    src += 0x10;
                    screenDst += 0x10;
                    rawDst += 0x10;
                    clipDst += 0x10;
                }
            } else {
                value = (sptr)clipMtx;
                src = vertSrc;
                screenDst = screenRows;
                clipDst = clipRows;
                rawDst = specularOrRows;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)value, colorOrBias);
                value = vertexCount;
                if (value > 0) {
                    __asm__("" : "+r"(specularOrRows)); /* DEBT(ORDER): the row pointer is copied from rawDst in front of this loop */
                    do {
                        OP_MD_TRANSFORM_CLIP_VERT_S16(src, screenDst, rawDst, clipDst);
                        src += 0x6;
                        screenDst += 0x10;
                        rawDst += 0x10;
                        clipDst += 0x10;
                        value--;
                    } while (value > 0);
                }
            }
        }

        {
            u64 dmaTag = DMA_TAG_END(5); /* set before prim: decides which of the two header loads gets $15 */
            GsEnvPacket *initEnv;
            GsEnvPacket *packetEnv;
            prim = omdPrimitives(omd);
            rawRows = MODEL_RENDER(spr)->vertices;
            initEnv = &g_GsEnvInitPacket;
            packetEnv = &g_OpMdGsEnvPacket;
            MODEL_DRAW(spr)->dma[0] = dmaTag;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
            MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(4);
            MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(4);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            if ((s16)reqBuf->drawId != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
            if (reqBuf->flags & MODEL_REQ_MODEL_ZBUF) {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&packetEnv->zbuf);
            } else {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
            }
            if (omd->flag & OMD_TEXTURE_REPEAT) {
                /* DEBT(ORDER): Four references raise the clip address priority above the scratch index. */
                __asm__ volatile("" : : "m"(g_OpClipBounds.vif[0]), "m"(g_OpClipBounds.vif[0]),
                                       "m"(g_OpClipBounds.vif[0]), "m"(g_OpClipBounds.vif[0]));
                /* DEBT(FAKE): 40 empty statements extend the live range so GCC assigns fp to the clip address. */
#define EMPTY10 __asm__(""); __asm__(""); __asm__(""); __asm__(""); __asm__(""); \
              __asm__(""); __asm__(""); __asm__(""); __asm__(""); __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                EMPTY10 EMPTY10 EMPTY10 EMPTY10 /* DEBT(ORDER): barrier to match ee-gcc scheduling */
#undef EMPTY10
                MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_REPEAT;
            } else {
                MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_EDGE;
            }
            MODEL_COMPACT(spr)->clamp.reg = GS_REG_CLAMP_1;
            OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
        }
    }

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_TRIANGLE, 2);
        MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED, 2);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_VERTEX;
        MODEL_RENDER(spr)->clipTag.registers = MODEL_REGS_VERTEX;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr2, rawRows);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
    case OMD_GT3L:
        {
            u64 registerList = MODEL_REGS_TEX_VERTEX;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 3);
            MODEL_RENDER(spr)->primitiveTag.registers = registerList;
            MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED | GS_PRIM_TEXTURED, 3);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_RENDER(spr)->clipTag.registers = registerList;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        }
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr2, rawRows);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
    case OMD_G4L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_QUAD, 2);
        MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED, 2);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_VERTEX;
        MODEL_RENDER(spr)->clipTag.registers = MODEL_REGS_VERTEX;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr2, rawRows);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
    case OMD_GT4L:
        {
            u64 registerList = MODEL_REGS_TEX_VERTEX;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 3);
            MODEL_RENDER(spr)->primitiveTag.registers = registerList;
            MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED | GS_PRIM_TEXTURED, 3);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            MODEL_RENDER(spr)->clipTag.registers = registerList;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        }
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr2, rawRows);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(reserved)); /* DEBT(REG): keeps $23 taken up to here, else the address of g_OpScratchStackIdx gets $fp */
    index = g_OpScratchStackIdx;
    g_OpScratchStackIdx = index - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

/* Draws a model through the ordering table as one unit: settings and faces are collected in one chain in request.packet,
 * which goes into the bucket for the depth of the origin of request.secondMatrix. The faces are not sorted among each
 * other. The normals are lit, but no block reads the result; a group of a type with L stops with an error message. */
u8 *op_md_one8(OmdH *omd, OpMdDrawReq *req)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x140 stack frame */
    u8 mtxBuf[0x80];
    u8 *spr2;
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): the drawing blocks read it once each, too little weight for this register */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *normBuf;
    s32 count;
    OmdPrimH *prim;
    s32 groupType;
    GsEnvPacket *initEnv;
    GsEnvPacket *packetEnv;

    (void)stackPad;

    if (op_md_packet_size_check(omd, req->packet, 1) != 0) {
        return req->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */
    {
        int idx = g_OpScratchStackIdx;
        u8 **stack = g_OpScratchStack.cursor;

        spr = stack[idx];
        idx++;
        g_OpScratchStackIdx = idx;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        stack[idx] = spr + MODEL_SCRATCH_SIZE_OT;
    }
    /* the request, copied to the scratchpad and completed */
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *points = reqBuf->geometry.points;

        reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and lit normals in the work buffer, 16 bytes each */
    {
        u8 *vertices = reqBuf->workBuffer;
        u8 *normals = vertices + (omd->vc << 4);
        u32 flags;

        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = normals;
        flags = reqBuf->flags;
        if (!(flags & MODEL_REQ_POINT_LIGHTS)) {
            OP_MD_TRANSFORM_VERTS_ONE8(omd, req, spr2);
            if (omd->nc != 0 && !(flags & MODEL_REQ_UNLIT)) {
                u8 *normalSrc;
                u8 *normalDst = normals;

                op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                normalSrc = reqBuf->geometry.normals;
                for (count = omd->nc; count > 0; count--) {
                    OP_MD_LIGHT_NORMAL_S16(normalSrc, normalDst);
                    normalDst += 0x10;
                    normalSrc += 6;
                }
            }
        } else {
            if (reqBuf->secondMatrix == 0) {
                reqBuf->secondMatrix = reqBuf->matrix;
            }
            op_md_vertex_point4_s16(omd, reqBuf, spr);
        }
    }

    {
        u8 *vertices = MODEL_RENDER(spr)->vertices;
        u8 *normals = MODEL_RENDER(spr)->normals;
        s32 primOffset = omd->pa;
        __asm__("" : "+r"(vertices)); /* DEBT(ORDER): keep the load apart from the pinned vtxBuf */
        vtxBuf = vertices;
        normBuf = normals;
        prim = (OmdPrimH *)((u8 *)omd + primOffset);
        initEnv = &g_GsEnvInitPacket;
        packetEnv = &g_OpMdGsEnvPacket;
    }
    /* the settings of the model */
    MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(0);
    MODEL_DRAW(spr)->dma[1] = 0ULL;
    MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(5);
    MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(5);
    MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;

    if (reqBuf->drawId != 0) {
        MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
        MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
    } else {
        MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
        MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
    }
    MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
    MODEL_FULL(spr)->test = gsEnvQuad(&packetEnv->test);
    if (reqBuf->flags & MODEL_REQ_MODEL_ZBUF) {
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&packetEnv->zbuf);
    } else {
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
    }
    if (omd->flag & OMD_TEXTURE_REPEAT) {
        MODEL_FULL(spr)->clamp.data = GS_CLAMP_REPEAT;
    } else {
        MODEL_FULL(spr)->clamp.data = GS_CLAMP_EDGE;
    }
    MODEL_FULL(spr)->clamp.reg = GS_REG_CLAMP_1;
    MODEL_RENDER(spr)->adTag.control = MODEL_AD_TAG(1);
    MODEL_RENDER(spr)->adTag.registers = GIF_REGS_AD(1);
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;

    OP_MD_INIT_ONE8_OT(spr2);

    /* One pass per group of primitives. The type is read once in front of the loop and once at the end of each pass; the end
     * mark goes to default, which closes the model. */
    groupType = prim->ptype;
    for (;;) {
        switch (groupType) {
        case OMD_G3:
        case OMD_G3L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            if (prim->ptype == OMD_G3L) {
                goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
            }
            prim++;
            OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
            break;

        case OMD_GT3:
        case OMD_GT3L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedTriangles += count;
            if (prim->ptype == OMD_GT3L) {
                goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
            }
            prim++;
            OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
            break;

        case OMD_G4:
        case OMD_G4L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD, 8);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            if (prim->ptype == OMD_G4L) {
                goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
            }
            prim++;
            OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
            break;

        case OMD_GT4:
        case OMD_GT4L:
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
            OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
            count = omdPrimCount(prim);
            g_OpDrawStats.submittedQuads += count;
            if (prim->ptype != OMD_GT4L) {
                prim++;
                OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
                break;
            }
        prim_err:
            OpDebugPrintf(g_OpMdOne8LightErrMsg);
            func_002EA328(1); /* does not return */

        default:
            g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
            g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
            OP_MD_FLUSH_ONE8_OT(spr2);
            {
                s32 idx = g_OpScratchStackIdx;
                g_OpScratchStackIdx = idx - 1;
            }
            return MODEL_RENDER(spr)->state.request.packet + 0x40;
        }
        groupType = prim->ptype;
    }
}

/* op_md_one8 with the fog of op_md_prim_ot_fog, and without the lighting of normals. */
u8 *op_md_one8_fog(OmdH *omd, OpMdDrawReq *req)
{
    u32 stackPad[32]; /* DEBT(PADDING): preserve original 0x120 stack frame */
    OmdPrimH *prim;
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr2;
    GsEnvPacket *initEnv;
    GsEnvPacket *packetEnv;
    u8 *fogBuf;
    u8 *spr;
    OpMdDrawReq *reqBuf;
    s32 count;

    (void)stackPad;

    if (op_md_packet_size_check(omd, req->packet, 1) != 0) {
        return req->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */

    {
        int idx = g_OpScratchStackIdx;
        u8 **stack = g_OpScratchStack.cursor;

        spr = stack[idx];
        idx++;
        g_OpScratchStackIdx = idx;
        spr2 = spr;
        stack[idx] = spr + MODEL_SCRATCH_SIZE_OT;
    }
    reqBuf = &MODEL_RENDER(spr)->state.request;
    /* the request, copied to the scratchpad and completed */
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *points = reqBuf->geometry.points;
        reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices and one fog value for each in the work buffer, 16 bytes each */
    {
        register u8 *vertices __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *fog __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */

        MODEL_RENDER(spr)->vertices = vertices;
        fog = vertices + (omd->vc << 4);
        MODEL_RENDER(spr)->fog = fog;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, req, spr2, g_OpFogParam);
        vtxBuf = vertices;
        fogBuf = fog;
    }

    /* the settings of the model */
    initEnv = &g_GsEnvInitPacket;
    packetEnv = &g_OpMdGsEnvPacket;
    {
        s32 offset = omd->pa;
        prim = (OmdPrimH *)((u8 *)omd + offset);
    }
    MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(0);
    MODEL_DRAW(spr)->dma[1] = 0ULL;
    MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(5);
    MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(5);
    MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;

    if ((s16)reqBuf->drawId != 0) {
        MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
        MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
    } else {
        MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
        MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
    }
    MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
    MODEL_FULL(spr)->test = gsEnvQuad(&packetEnv->test);
    if (reqBuf->flags & MODEL_REQ_MODEL_ZBUF) {
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&packetEnv->zbuf);
    } else {
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
    }
    if (omd->flag & OMD_TEXTURE_REPEAT) {
        MODEL_FULL(spr)->clamp.data = GS_CLAMP_REPEAT;
    } else {
        MODEL_FULL(spr)->clamp.data = GS_CLAMP_EDGE;
    }
    MODEL_FULL(spr)->clamp.reg = GS_REG_CLAMP_1;
    MODEL_RENDER(spr)->adTag.control = MODEL_AD_TAG(1);
    MODEL_RENDER(spr)->adTag.registers = GIF_REGS_AD(1);

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
    OP_MD_INIT_ONE8_OT(spr2);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_FOG, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 8);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        OpDebugPrintf(g_OpMdOnefLightErrMsg);
        func_002EA328(1);
        break;

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_FLUSH_ONE8_OT(spr2);
    {
        int idx = g_OpScratchStackIdx;
        g_OpScratchStackIdx = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

/* Draws one part of a character model (MDC) over PATH3. Only textured triangle groups with the colour in their header;
 * a plain triangle group stops with an error message. Unlike op_md_path3 it adds the light of the scene
 * (op_ffxambient_to_omdambient, op_md_normal_light4_plus_ffx) and always has fog. */
u8 *op_md_chara_path3(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0xC0 stack frame */
    u8 *reqPtr = (u8 *)reqArg; /* the request as given, then its copy in the scratchpad */
    u8 *spr2;
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *vtxBuf;
    u8 *normBuf;
    int value; /* the unlit flag, then the depth of the scratch stack */
    s32 count;
    OmdPrimH *prim;
    int spIdx;

    (void)stackPad;
    __asm__(""); /* DEBT(ORDER): keep prologue saves before g_OpScratchStackIdx load */
    spIdx = g_OpScratchStackIdx;
    {
        register u8 **spTab __asm__("$5") = g_OpScratchStack.cursor; /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *nextSpr;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        nextSpr = spr + MODEL_SCRATCH_SIZE;
        spr2 = spr;
        __asm__("" : "+r"(nextSpr) : "r"(spr2)); /* DEBT(ORDER): both copies of spr before reqBuf */
        reqBuf = &MODEL_RENDER(spr)->state.request;
        spTab[spIdx] = nextSpr;
    }

    opMdCopyRequest(reqBuf, reqPtr);
    reqPtr = (u8 *)reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    __asm__("" : "+r"(reqBuf)); /* DEBT(ORDER): the geometry is read through reqBuf, not through spr */
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.points);

    {
        u32 color = reqBuf->color.packed; /* then the light of the scene */
        u32 *specular;
        u32 level;

        OP_MD_UNPACK_COLOR_STORE(color, spr2);
        color = op_ffxambient_to_omdambient();
        specular = &reqBuf->specular;
        level = reqBuf->baseLevel;
        OP_MD_INIT_FOG_SPECULAR(specular, level, color, spr2);
    }

    /* two rows per vertex in the work buffer, the normals behind them */
    {
        s32 vertexCount = omd->vc;
        u8 *vertices = reqBuf->workBuffer;
        u32 flags;

        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = vertices + (vertexCount << 5);
        flags = reqBuf->flags;
        if (!(flags & MODEL_REQ_POINT_LIGHTS)) {
            OP_MD_TRANSFORM_VERTS(omd, reqPtr, spr2);
            if (omd->nc != 0) {
                value = flags & MODEL_REQ_UNLIT;
                if (value == 0) {
                    op_md_normal_light4_plus_ffx(omd, reqBuf, spr);
                }
            }
        } else {
            op_md_vertex_point4_plus_ffx_fog(omd, reqBuf, spr);
        }
    }

    {
        GsEnvPacket *initEnv = &g_GsEnvInitPacket;
        GsEnvPacket *packetEnv = &g_OpMdGsEnvPacket;

        MODEL_DRAW(spr)->dma[0] = DMA_TAG_END(5);
        MODEL_DRAW(spr)->dma[1] = 0ULL;
        MODEL_DRAW(spr)->gif[0] = MODEL_AD_TAG(4);
        MODEL_DRAW(spr)->gif[1] = GIF_REGS_AD(8);
        MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;

        prim = omdPrimitives(omd);
        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = GS_REG_ALPHA_1;
        if (reqBuf->flags & MODEL_REQ_MODEL_ZBUF) {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&packetEnv->zbuf);
        } else {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&initEnv->zbuf);
        }
        if (omd->flag & OMD_TEXTURE_REPEAT) {
            MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_REPEAT;
        } else {
            MODEL_COMPACT(spr)->clamp.data = GS_CLAMP_EDGE;
        }
        MODEL_COMPACT(spr)->clamp.reg = GS_REG_CLAMP_1;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    /* not expected in a character model: stop with a message */
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        OpDebugPrintf(g_OpMdCharaPath3Fmt, prim);
        func_002EA328(1);
        break;

    case MDC_TRIANGLE_GROUP:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_UNPACK_PRIM_COLOR(prim, spr2);
        OP_MD_UV_SCROLL_AND_KICK_STATE(reqBuf, spr2);
        g_OpDrawStats.submittedTriangles += prim->pc;
        count = prim->pc;
        prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
        if (reqBuf->flags & MODEL_REQ_UNLIT) {
            OP_MD_DRAW_TRI_UNLIT(prim, count, spr2, vtxBuf);
        } else {
            OP_MD_DRAW_TRI_LIT(prim, count, spr2, vtxBuf, normBuf);
        }
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    value = g_OpScratchStackIdx;
    g_OpScratchStackIdx = value - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

/* Where the drawing blocks of op_md_ref_nolight find the texture coordinates, behind the ModelRenderScratch */
#define MODEL_ENV_UV(spr) (*(Vec4 **)((spr) + 0x400))

/* Draws a model over PATH3 with the reflection map envTex in place of its own textures. op_md_ref_uv_make computes the
 * coordinates per normal, so the groups need normals: textured types with L, and the triangles of a character model.
 * scale is the size of the reflection, 4096 for 1.
 * No lighting and no fog; repeats the texture from now on, also for later drawers of the model. */
void op_md_ref_nolight(OmdH *omd, OpMdDrawReq *reqBuf, const Oef2Texture *envTex, float scale)
{
    s32 count;
    u8 *spr;
    u8 *normBuf;
    OmdPrimH *prim;
    u8 *vtxBuf;
    Vec4 *envUv; /* behind the normals: first two matrices, then the texture coordinates of each normal in their place */

    __asm__(""); /* DEBT(ORDER): keep prologue save order before spr alloc */
    spr = (u8 *)op_spr_alloc(MODEL_SCRATCH_SIZE);
    omd->flag |= OMD_TEXTURE_REPEAT;
    reqBuf = op_md_spr_init(omd, reqBuf, spr);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr);

    envUv = (Vec4 *)(MODEL_RENDER(spr)->normals + omd->nc * 16);
    MODEL_ENV_UV(spr) = envUv;

    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr);
    op_md_ref_uv_make(omd, reqBuf, spr, envUv, (int)scale, envTex->bufferWidth * 16, envTex->b0B * 16);

    prim = omdPrimitives(omd);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        ((ModelPackedTex *)spr)->tex0.data = envTex->header.tex0;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_ENV_TRI_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        ((ModelPackedTex *)spr)->tex0.data = envTex->header.tex0;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case MDC_TRIANGLE_GROUP:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        ((ModelPackedTex *)spr)->tex0.data = envTex->header.tex0;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
        OP_MD_DRAW_ENV_TRI_FLAT(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    op_spr_free(MODEL_SCRATCH_SIZE);
}

typedef struct {
    u32 low, high;
    u64 reg;
} ModelGsWrite;

typedef struct {
    u8 reserved[0x400];
    struct {
        u64 dma[2], gif[2];
        ModelGsWrite test, frame, zbuf;
    } setup;
    u8 pad450[0x30];
    struct {
        u64 dma[2], gif[2];
        u_long128 test, frame, zbuf;
    } restore;
} ModelGsScratch;

/* DEBT(CAST): a separate local pointer changes scheduling of the DMA setup. */
#define MODEL_GS(spr) ((ModelGsScratch *)(spr))

/* The number of vertices as the signed value of OmdH. A function of its own only because the bytes of op_md_draw_zbuf ask for it:
 * its loop repeats half of the sign extension in every pass, which a cast in place does not give. */
static inline s16 omdVertexCount(u16 count) { return count; }

/* Draws a model over PATH3 with every vertex at the depth zValue, whatever the depth buffer holds: a packet in front
 * sets TEST, FRAME (with frameMask as write mask) and ZBUF, one behind it restores them. Only the types without light. */
u8 *op_md_draw_zbuf(OmdH *omd, OpMdDrawReq *reqBuf, s32 zValue, u32 frameMask)
{
    u8 *spr2;
    u8 *spr;
    u8 *vtxBuf;
    u8 *normBuf; /* loaded, but no instruction uses it */
    s32 count;
    OmdPrimH *prim;
    GsEnvPacket *env;
    u16 vertexCount;
    int spIdx;
    int value; /* the size of a row of vertices, then the depth of the scratch stack */

    __asm__ volatile("" : : ); /* DEBT(ORDER): empty in retail; volatile with operand lists: the prologue stays apart and the call below gets its arguments moved again */

    reqBuf->flags |= MODEL_REQ_MODEL_ZBUF;
    spIdx = g_OpScratchStackIdx;
    {
        u8 **stack = g_OpScratchStack.cursor;
        spr = stack[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        stack[spIdx] = spr + MODEL_SCRATCH_SIZE;
    }
    reqBuf = op_md_spr_init(omd, reqBuf, spr);
    spr2 = spr;
    MODEL_CLEAR_COUNTERS(spr2);
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    /* transformed vertices in the work buffer, 16 bytes each; the place of the normals stays empty */
    {
        u8 *vertices = reqBuf->workBuffer;

        value = omd->vc;
        vertexCount = omd->vc;
        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = vertices + (value << 4);
    }
    if ((reqBuf->flags | omd->flag) & MODEL_REQ_FLOAT_VERTICES) {
        OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
    } else {
        OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, reqBuf, spr2);
    }

    /* the same depth for every vertex */
    {
        float z = (float)zValue;
        Vec4 *vertex = (Vec4 *)MODEL_RENDER(spr)->vertices;

        for (count = 0; count < omdVertexCount(vertexCount); count++, vertex++) {
            vertex->z = z;
        }
    }

    /* the packets around the model: setup changes TEST, FRAME and ZBUF, restore has the usual values */
    MODEL_GS(spr)->setup.dma[0] = DMA_TAG_END(4);
    MODEL_GS(spr)->setup.dma[1] = 0ULL;
    MODEL_GS(spr)->setup.gif[0] = MODEL_AD_TAG(3);
    MODEL_GS(spr)->setup.gif[1] = GIF_REGS_AD(8);
    env = &g_GsEnvInitPacket;
    MODEL_GS(spr)->setup.test.low = GS_TEST_ALPHA_ONLY;
    MODEL_GS(spr)->setup.test.reg = gsEnvRegister(&env->test);
    MODEL_GS(spr)->restore.test = gsEnvQuad(&env->test);
    MODEL_GS(spr)->setup.frame.low = gsEnvLowWord(&env->frame);
    MODEL_GS(spr)->setup.frame.high = frameMask;
    MODEL_GS(spr)->setup.frame.reg = gsEnvRegister(&env->frame);
    MODEL_GS(spr)->restore.frame = gsEnvQuad(&env->frame);
    MODEL_GS(spr)->setup.zbuf.low = gsEnvLowWord(&env->zbuf);
    MODEL_GS(spr)->setup.zbuf.high = 0;
    MODEL_GS(spr)->setup.zbuf.reg = gsEnvRegister(&env->zbuf);
    MODEL_GS(spr)->restore.dma[0] = DMA_TAG_END(4);
    MODEL_GS(spr)->restore.dma[1] = 0ULL;
    MODEL_GS(spr)->restore.gif[0] = MODEL_AD_TAG(3);
    MODEL_GS(spr)->restore.gif[1] = GIF_REGS_AD(8);
    MODEL_GS(spr)->restore.zbuf = gsEnvQuad(&env->zbuf);

    op_gif_dma_wait();
    sceDmaSend(g_OpDmaGif, (void *)((uptr)&MODEL_GS(spr)->setup + DMA_SCRATCHPAD_ADDR(0)));

    prim = omdPrimitives(omd);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD, 8);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
        OP_MD_KICK_STATE(spr2);
        count = omdPrimCount(prim);
        prim++;
        g_OpDrawStats.submittedQuads += count;
        OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_LOW(prim, reqBuf);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_HIGH(prim, reqBuf);
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, g_OpTexSizeTable, reqBuf);
        count = omdPrimCount(prim);
        prim++;
        g_OpDrawStats.submittedQuads += count;
        OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        OpDebugPrintf(g_OpMdDrawZbufLightErrMsg);
        func_002EA328(1);
        break;

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    op_gif_dma_wait();
    sceDmaSend(g_OpDmaGif, (void *)((uptr)&MODEL_GS(spr)->restore + DMA_SCRATCHPAD_ADDR(0)));
    op_gif_dma_wait();
    value = g_OpScratchStackIdx;
    value--;
    g_OpScratchStackIdx = value;
    return MODEL_RENDER(spr)->state.request.packet;
}

#include "op_shape_vu0.h"

extern u8 g_OpOtBucketMain[];

typedef struct {
    u64 control;
    u64 registers;
} ShapeGifTag;

/* Head of the packet: CLAMP is set in front of the primitives. */
typedef struct {
    s64 dma;
    u64 reserved;
    ShapeGifTag setup;
    u64 clamp[2]; /* Only the low half of this packed GIF register is written. */
    ShapeGifTag draw;
} ShapeHead;

/* The same with TEST and ZBUF in front of the primitives; a ShapeRestore follows them. */
typedef struct {
    s64 dma;
    u64 reserved;
    ShapeGifTag setup;
    u64 clamp[2];
    GsAdPacket test;
    GsAdPacket zbuf;
    ShapeGifTag draw;
} ShapeStateHead;

typedef struct {
    ShapeGifTag setup;
    u_long128 test;
    u_long128 zbuf;
} ShapeRestore;

/* ShapeDrawParams.flags */
enum {
    SHAPE_DRAW_PATH3 = 0x4,          /* send the packet directly over PATH3, without an ordering table */
    SHAPE_DRAW_Z_WRITE = 0x8,        /* clear ZMSK for this packet */
    SHAPE_DRAW_ALPHA_ONLY = 0x10,    /* test the alpha, but not the depth */
    SHAPE_DRAW_MAIN_OT = 0x20,       /* bucket given by the caller, in g_OpOtBucketMain */
    SHAPE_DRAW_FOG_VALUE = 0x800,    /* fog of the GS */
    SHAPE_DRAW_FOG = 0xC00           /* the same, or colours that fade with the distance */
};
enum { SHAPE_QUADS = 0x8 }; /* OpShapePacket.flags: quads with a colour per corner, else sprites */

enum {
    SHAPE_QUAD = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TEXTURED | GS_PRIM_BLEND,
    SHAPE_SPRITE = GS_PRIM_SPRITE | GS_PRIM_TEXTURED | GS_PRIM_BLEND
};
/* TEX0_1 and one A+D write, then ST, RGBAQ, XYZF2 per corner. The second corner of a sprite has no colour. */
#define SHAPE_REGS_QUAD 0x00412412412412E6ULL
#define SHAPE_REGS_SPRITE 0x042412E6ULL

#define SHAPE_MAIN_BUCKETS 0x103C  /* g_OpOtBucketMain */
#define SHAPE_MODEL_BUCKETS 0x1000 /* g_OpModelOrderingTable */

/* Draws the sprites or quads of a 2D shape as one packet: over PATH3 from the scratchpad, or built at draw->packet and
 * linked into an ordering table, at a bucket from the caller or at the depth of the last corner. SHAPE_DRAW_Z_WRITE and
 * SHAPE_DRAW_ALPHA_ONLY put TEST and ZBUF in front and restore them behind. Returns the free memory behind the packet,
 * over PATH3 draw->packet as it came. */
void *op_shape_draw(OpShapePacket *shapeArg, ShapeDrawParams *draw)
{
#ifndef FFX_TARGET_INTL
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x80 stack frame */
#endif
    u8 *cursor; /* end of the packet so far */
    register OpShapePacket *shape __asm__("$17") = shapeArg; /* DEBT(REG): shape gets s0 and cursor s1, retail has them the other way round */
    ShapeHead *hdr;
    s16 *vertices;
    u8 *attrs;
    u32 num; /* primitives drawn by the blocks, then the registers of the setup tag */
    u32 count;
    ShapeRestore *restore;
    u32 total; /* tells whether the packet changes the GS state, then the number of shapes drawn so far */
    u32 primFog;
    s32 qwc;
    s32 otIdx;

#ifdef FFX_TARGET_INTL
    s32 lastDepth;
#else
    (void)stackPad;
#endif
    if (!(draw->flags & SHAPE_DRAW_PATH3)) {
#ifdef FFX_TARGET_INTL
        if (draw->flags & OP_DRAW_DEFERRED) {
            /* DEBT(REG): pkt and copy must survive the bucket insertion.
             * The middle quadword uses v1 between the two transfers via v0. */
            register OpDeferredPacket *pkt __asm__("$18") = (OpDeferredPacket *)draw->packet;
            register ShapeDrawParams *copy __asm__("$16") = (ShapeDrawParams *)pkt->request;
            s32 scale;
            register u_long128 middle __asm__("$3");
            void *secondMatrix = draw->secondMatrix;
            /* The packet snapshots three quadwords, including 16 bytes
             * beyond the fixed fields of ShapeDrawParams on EE. */
            ((u_long128 *)copy)[0] = ((u_long128 *)draw)[0];
            middle = ((u_long128 *)draw)[1];
            ((u_long128 *)copy)[1] = middle;
            ((u_long128 *)copy)[2] = ((u_long128 *)draw)[2];
            OP_SAVE_TRANSFORMS(copy, draw, secondMatrix, 48, 112, 16, 28);
            scale = 0x3000;
            OP_DRAW_DEPTH(lastDepth, copy, scale);
            op_packet_add_ot_deferred(pkt, lastDepth / scale, 0, 1, 1);
            /* DEBT(CAST): a void pointer store delays the secondMatrix load. */
            *(OpShapePacket **)&pkt->object = shape;
            copy->flags |= SHAPE_DRAW_PATH3;
            copy->flags &= ~OP_DRAW_DEFERRED;
            if (draw->secondMatrix == 0) {
                return (u8 *)draw->packet + 144;
            }
            return (u8 *)draw->packet + 208;
        }
#endif
        cursor = (u8 *)(((uptr)draw->packet + 0xF) & ~(uptr)0xF);
    } else {
        cursor = (u8 *)op_spr_alloc(SHAPE_SCRATCH_SIZE);
    }

    {
        OpDrawStats *stats = &g_OpDrawStats;
        s32 shapeCount = shape->count;
        s32 attrOffset;
        s32 submitted;
        s32 newSubmitted;
        ModelClipData *clipBounds;
        attrOffset = shape->attrOffset;
        submitted = stats->submittedShapes;
        attrs = (u8 *)shape + attrOffset;
        clipBounds = &g_OpClipBounds;
        newSubmitted = submitted + shapeCount;
        hdr = (ShapeHead *)cursor;
        stats->submittedShapes = newSubmitted;
        vertices = shape->vertices;
        OP_VU0_LOAD_CLIP_BOUNDS(clipBounds);
    }

    cursor += sizeof(ShapeHead);
    /* room for TEST and ZBUF in front of the primitives */
    total = draw->flags & (SHAPE_DRAW_ALPHA_ONLY | SHAPE_DRAW_Z_WRITE);
    if (total) {
        cursor += 2 * sizeof(GsAdPacket);
    }

    /* the blocks write the corners at cursor, move it on, and count what they did not drop */
    if (!(shape->flags & SHAPE_QUADS)) {
        if (!(draw->flags & SHAPE_DRAW_FOG)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_SPRITE(shape, draw, vertices, attrs, cursor, num);
            } else {
                OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, vertices, attrs, cursor, num);
            }
        } else {
            OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, vertices, attrs, cursor, num);
        }
    } else {
        if (!(draw->flags & SHAPE_DRAW_FOG)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_QUAD(shape, draw, vertices, attrs, cursor, num);
            } else {
                OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, vertices, attrs, cursor, num);
            }
        } else {
            OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, vertices, attrs, cursor, num);
        }
    }

    {
        count = num;
        total = g_OpDrawStats.drawnShapes + count;
        g_OpDrawStats.drawnShapes = total;
        primFog = (draw->flags & SHAPE_DRAW_FOG_VALUE) ? GS_PRIM_FOG : 0;
        if (count != 0) {
            if (draw->flags & (SHAPE_DRAW_ALPHA_ONLY | SHAPE_DRAW_Z_WRITE)) {
                GsEnvPacket *env = &g_GsEnvInitPacket;
                ShapeStateHead *head = (ShapeStateHead *)hdr;

                restore = (ShapeRestore *)cursor;
                num = 3; /* DEBT(FAKE): the variable of the count is set again so that the copy `count` stays; that it holds the number of registers of the tag is a guess */
                head->setup.control = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, num);
                head->setup.registers = GIF_REGS_AD(2) << 4 | GS_REG_CLAMP_1;
                head->clamp[0] = GS_CLAMP_EDGE;
                head->test.reg = GS_REG_TEST_1;
                if (draw->flags & SHAPE_DRAW_ALPHA_ONLY) {
                    head->test.data = GS_TEST_ALPHA_ONLY;
                } else {
                    head->test.data = gsEnvData(&env->test);
                }
                head->zbuf.reg = GS_REG_ZBUF_1;
                if (draw->flags & SHAPE_DRAW_Z_WRITE) {
                    head->zbuf.data = gsEnvData(&env->zbuf) & ~GS_ZBUF_ZMSK;
                } else {
                    head->zbuf.data = gsEnvData(&env->zbuf);
                }

                if (shape->flags & SHAPE_QUADS) {
                    head->draw.registers = SHAPE_REGS_QUAD;
                    head->draw.control = SCE_GIF_SET_TAG((u16)count, 0, 1, primFog | SHAPE_QUAD, 0, 14);
                } else {
                    head->draw.registers = SHAPE_REGS_SPRITE;
                    head->draw.control = SCE_GIF_SET_TAG((u16)count, 0, 1, primFog | SHAPE_SPRITE, 0, 7);
                }

                restore->setup.control = MODEL_AD_TAG(2);
                restore->test = gsEnvQuad(&env->test);
                restore->setup.registers = GIF_REGS_AD(2);
                restore->zbuf = gsEnvQuad(&env->zbuf);
                cursor += sizeof(ShapeRestore);
            } else {
                num = 1; /* DEBT(FAKE): as num = 3 above */
                hdr->setup.control = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, num);
                hdr->setup.registers = GS_REG_CLAMP_1;
                hdr->clamp[0] = GS_CLAMP_EDGE;
                if (shape->flags & SHAPE_QUADS) {
                    hdr->draw.control = SCE_GIF_SET_TAG((u16)count, 1, 1, primFog | SHAPE_QUAD, 0, 14);
                    hdr->draw.registers = SHAPE_REGS_QUAD;
                } else {
                    hdr->draw.control = SCE_GIF_SET_TAG((u16)count, 1, 1, primFog | SHAPE_SPRITE, 0, 7);
                    hdr->draw.registers = SHAPE_REGS_SPRITE;
                }
            }

            qwc = (s32)(cursor - (u8 *)hdr) / 16;
            if (draw->flags & SHAPE_DRAW_PATH3) {
                hdr->dma = (s32)DMA_TAG_END(0) + (qwc - 1); /* the tag itself does not count */
                op_gif_dma_wait();
                sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(hdr));
                op_gif_dma_wait();
                op_spr_free(SHAPE_SCRATCH_SIZE);
                return draw->packet;
            }

            if (draw->flags & SHAPE_DRAW_MAIN_OT) {
                otIdx = draw->params.otIndex;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= SHAPE_MAIN_BUCKETS) {
                    otIdx = SHAPE_MAIN_BUCKETS - 1;
                }
                OP_OT_LINK_PACKET(g_OpOtBucketMain, hdr, otIdx, qwc);
                return cursor;
            } else {
                /* z of the last corner; behind a ShapeRestore it is the register number of ZBUF, which gives bucket 0 */
#ifdef FFX_TARGET_INTL
                lastDepth = *(s32 *)(cursor - 8);
                otIdx = lastDepth / 0x3000;
#else
                otIdx = *(s32 *)(cursor - 8) / 0x3000;
#endif
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= SHAPE_MODEL_BUCKETS) {
                    otIdx = SHAPE_MODEL_BUCKETS - 1;
                }
                OP_OT_LINK_PACKET(g_OpModelOrderingTable, hdr, otIdx, qwc);
                return cursor;
            }
        } else {
            if (draw->flags & SHAPE_DRAW_PATH3) {
                op_spr_free(SHAPE_SCRATCH_SIZE);
            }
            return cursor;
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* Draw and traversal both advance by pc records of the selected type. */
s32 g_OpMdPrimSizeTable[8] PAL_DATA("op_prim_sizes") = {
    [OMD_G3] = 0x14, [OMD_G3L] = 0x1C, [OMD_GT3] = 0x20, [OMD_GT3L] = 0x28,
    [OMD_G4] = 0x18, [OMD_G4L] = 0x20, [OMD_GT4] = 0x28, [OMD_GT4L] = 0x30
};

/* opu_md_etc_draw submits float colors for the model and integer RGBA
 * lanes for the four light markers, in blue, red, green, white order. */
Vec4 g_OpMdEtcLightColors[4] PAL_DATA("op_light_colors") = {
    { 0, 0, 1, 1 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 1, 0 }
};
u_long128 g_OpMdEtcLightMarkerColors[4] PAL_DATA("op_light_markers") = {
    U128(0000008000000080, 0000000000000000),
    U128(0000008000000000, 0000000000000080),
    U128(0000008000000000, 0000008000000000),
    U128(0000008000000080, 0000008000000080)
};
/* Angles use 4096 units per turn. The intervening floats are separate. */
float g_OpMdEtcLightVec0[4] PAL_DATA("op_light_vec0") = { 1, 0, 0, 1 };
float g_OpMdEtcLightAngle1 PAL_DATA("op_light_angle1") = -1024;
float g_OpMdEtcLightVec1[4] PAL_DATA("op_light_vec1") = { 0, -1, 0, 1 };
float g_OpMdEtcLightAngle2 PAL_DATA("op_light_angle2") = 2048;
float g_OpMdEtcLightVec2[4] PAL_DATA("op_light_vec2") = { 0, 0, 1, 1 };
float g_OpMdEtcLightAngle3 PAL_DATA("op_light_angle3") = 1024;
float g_OpMdEtcLightVec3[4] PAL_DATA("op_light_vec3") = { 0, 1, 0, 1 };
#endif
