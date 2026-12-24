/* tu_331 0x2b6b50-0x2cec08: medium; ~op (config/tu_map.tsv) */
/* Draws the 3D models and sprite shapes of the effects. One function picks one of seven model renderers by flags:
 * direct to the GS, into the ordering table by depth of each face, or by one depth for the whole model, each with or
 * without fog; the seventh clips. Others draw all meshes of a character model, a reflection map or a shape. The first
 * part changes texture addresses in models. Used by the effect scripts, particles, Sphere Grid and overlays. */
/* DEBT(NAME): module and names guessed: misc wrappers (see w10.h). */
#include "common.h"
#include "ffx/gs_regs.h"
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

extern s32 g_OpMdPrimSizeTable[];

/* OpMdDrawReq.flags */
enum {
    MODEL_REQ_PATH3 = 0x4,           /* send the packets directly over PATH3, without an ordering table */
    MODEL_REQ_MODEL_ZBUF = 0x8,      /* take ZBUF from g_OpMdGsEnvPacket, not from g_GsEnvInitPacket */
    MODEL_REQ_CULL_BACK = 0x10,      /* drop the triangles that show their back */
    MODEL_REQ_UNLIT = 0x20,          /* leave out the lighting of the normals */
    MODEL_REQ_POINT_LIGHTS = 0x40,   /* light every vertex with four point lights */
    MODEL_REQ_ORDERED = 0x80,        /* link every packet into the ordering table at its own depth */
    MODEL_REQ_FOG = 0x300,           /* two bits, each selects one fog curve */
    MODEL_REQ_FLOAT_VERTICES = 0x400, /* the vertices are floats, not s16; also a flag of the model */
    MODEL_REQ_CLIP = 0x2000          /* clip the primitives at the borders of the view */
};

/* OmdH.flag */
enum {
    OMD_TEXTURE_REPEAT = 0x4,        /* repeat the texture outside of its area, else clamp it */
    OMD_NORMAL_INDEX = 0x8,          /* op_md_vn_index has added the list of normals per vertex */
    OMD_REGION_CLAMP = 0x10          /* clamp to the area in the request */
};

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

/* PRIM register: the primitive and the attributes used here */
enum {
    GS_PRIM_TRIANGLE = 3, GS_PRIM_TRIANGLE_STRIP = 4, GS_PRIM_TRIANGLE_FAN = 5, GS_PRIM_SPRITE = 6,
    GS_PRIM_GOURAUD = 0x8, GS_PRIM_TEXTURED = 0x10, GS_PRIM_FOG = 0x20, GS_PRIM_BLEND = 0x40,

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
#define GIF_REGS_AD(n) (0xEEEEEEEEEEEEEEEEULL >> (64 - 4 * (n)))
#define MODEL_REGS_VERTEX 0x41ULL
#define MODEL_REGS_TRI 0x414141ULL
#define MODEL_REGS_QUAD 0x41414141ULL
#define MODEL_REGS_TEX_VERTEX 0x412ULL
#define MODEL_REGS_TEX_TRI 0x412412412ULL
#define MODEL_REGS_TEX_QUAD 0x412412412412ULL
#define MODEL_REGS_AFTER_AD(n, list) ((list) << (4 * (n)) | GIF_REGS_AD(n)) /* n A+D writes in front of the vertices */

/* TEX0 in two words: the texture base at bit 0 of the first, the palette base at bit 5 of the second */
#define TEX0_BASE_MASK 0x3FFF
#define TEX0_CBP_SHIFT 5
#define TEX0_CBP_MASK (TEX0_BASE_MASK << TEX0_CBP_SHIFT)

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
    np = (req)->geometry.tables.normals; \
    if (np == 0) { \
        np = (u8 *)(model) + (model)->na; \
    } \
    (req)->geometry.tables.points = vp; \
    (req)->geometry.tables.normals = np; \
}

s32 op_md_size_get(void *model)
{
    OmdH *hdr = model;
    OmdPrimH *group = hdr->prim;

    while (1) {
        s32 size;
        s32 type;
        s32 count;
        s32 bytes;

        switch (group->ptype & 0xF0) {
        case MDC_TRIANGLE_GROUP:
        case OMD_EXTENDED_G3:
            return 0;
        case 0xF0:
            group++;
            size = (u8 *)group - (u8 *)hdr;
            size += hdr->vc * 6;
            size += hdr->nc * 6;
            return (size + 0xF) & 0x7FFFFFF0;
        }
        type = (u8)group->ptype & 7;
        count = group->pc;
        type = g_OpMdPrimSizeTable[type];
        bytes = type * count;
        group = (OmdPrimH *)(bytes + (u8 *)group);
        group++;
    }
}

extern char g_OpMdCopyZeroSizeErrMsg[];
extern void func_002EA328(s32 status) __attribute__((noreturn));

void op_md_copy(u_long128 *src, u_long128 *dst)
{
    s32 n = op_md_size_get(src);
    u_long128 *s;
    u_long128 *d;

    if (n == 0)
    {
        DebugPrintf(g_OpMdCopyZeroSizeErrMsg);
        func_002EA328(1);
    }
    s = src;
    d = dst;
    n /= 16;
    while (n > 0)
    {
        *d++ = *s++;
        n--;
    }
}

/* DEBT(FAKE): tex0 split via a real-instruction asm. Every C form of the TBP/CBP
 * extraction either truncates the u64 (dsll32/dsra32 or andi 0xffff) before the
 * s16 subtraction or ties tbp to a1; the target does andi/dsrl32/andi straight on a1. */
void op_md_tex0_change_limit(OmdH *model, u64 tex0, s32 first, s32 last)
{
    u16 firstTbp = first;
    u16 lastTbp = last;
    OmdPrimH *group;
    OmdPrimH *firstGroup;
    int tbp;
    int cbp;
    s16 base;
    s16 minTbp;
    s16 minCbp;
    u8 type;
    u8 moveType;
    s32 recordSize;
    s32 records;

    OP_TEX0_BASES(tbp, cbp, tex0);
    group = model->prim;
    firstGroup = group;
    minCbp = TEX0_BASE_MASK;
    minTbp = TEX0_BASE_MASK;
    while (1) {
        type = (u8)group->ptype;
        if (group->ptype != -1) {
            if (type & 2) {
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
            recordSize = g_OpMdPrimSizeTable[type & 7];
            records = group->pc;
            group = (OmdPrimH *)(recordSize * records + (u8 *)group);
            group++;
        } else {
            break;
        }
    }

    group = firstGroup;
    while (1) {
        moveType = (u8)group->ptype;
        if (group->ptype == -1) {
            return;
        }
        if (moveType & 2) {
            base = group->tex0.halves[0] & TEX0_BASE_MASK;
            if (base >= firstTbp && base <= lastTbp) {
                base = base - minTbp;
                if (base < 0) {
                    base = 0;
                }
                group->tex0.words[0] = (group->tex0.words[0] & ~TEX0_BASE_MASK) | base;
                base = (group->tex0.words[1] >> TEX0_CBP_SHIFT) & TEX0_BASE_MASK;
                base = base - minCbp;
                if (base < 0) {
                    base = 0;
                }
                group->tex0.words[1] = (group->tex0.words[1] & ~TEX0_CBP_MASK) | (base << TEX0_CBP_SHIFT);
            }
        }
        recordSize = g_OpMdPrimSizeTable[moveType & 7];
        records = group->pc;
        group = (OmdPrimH *)(recordSize * records + (u8 *)group);
        group++;
    }
}

void op_md_tex0_change(OmdH *model, u64 tex0) {
    op_md_tex0_change_limit(model, tex0, 0, TEX0_BASE_MASK + 1);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void op_md_tex0_change_tbp_cbp(OmdH *model, u16 tbp, u16 cbp) {
    register u64 tbpBits __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 cbpBits __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 tex0 __asm__("$7"); /* DEBT(REG): stage TEX0 in a3 before moving it to a1 */

    tbpBits = tbp & TEX0_BASE_MASK;
    __asm__(""); /* DEBT(ORDER): mask the texture base before the palette base */
    cbpBits = cbp & TEX0_BASE_MASK;
    tex0 = tbpBits | (cbpBits << 37);
    __asm__("" : : "r"(tbp), "r"(cbp)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    op_md_tex0_change(model, tex0);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void op_md_tex0_change_limit_tbp_cbp(OmdH *model, u16 tbpArg, u16 cbpArg, u16 firstTbp, u16 lastTbp) {
    u64 tbp = tbpArg;
    u64 cbp = cbpArg;
    register u64 tbpBits __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 cbpBits __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 tex0 __asm__("$9"); /* DEBT(REG): stage TEX0 in t1 before moving it to a1 */

    __asm__("" : : "r"(cbp)); /* DEBT(ORDER): extend the palette base before the masks */
    tbpBits = tbp & TEX0_BASE_MASK;
    __asm__(""); /* DEBT(ORDER): mask the texture base before the palette base */
    cbpBits = cbp & TEX0_BASE_MASK;
    tex0 = tbpBits | (cbpBits << 37);
    __asm__("" : : "r"(tbp), "r"(cbp)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    op_md_tex0_change_limit(model, tex0, firstTbp, lastTbp);
}

void op_md_tex0_reset(void *model, u64 tex0)
{
    OmdPrimH *group = ((OmdH *)model)->prim;

    while (1) {
        register u8 type __asm__("$4"); /* DEBT(REG): keep the type in a0 across the TEX0 stores */
        u32 highWord;
        if (group->ptype == -1) {
            return;
        }
        type = (u8)group->ptype;
        /* DEBT(FAKE): reproduce the in-loop split and stores. EE GCC hoists both halves in C. */
        OP_STORE_TEX0(group, tex0, highWord);
        group = (OmdPrimH *)(g_OpMdPrimSizeTable[type & 7] * group->pc + (u8 *)group) + 1;
    }
}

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
        if (group->ptype == -1) {
            return;
        }
        type = (u8)group->ptype & 7;
        if (type & 2) {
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
        group = (OmdPrimH *)((u8 *)group + g_OpMdPrimSizeTable[type] * group->pc) + 1;
    }
}

s32 op_md_packet_size_check(OmdH *model, u8 *packet, int count) {
    return 0;
}

void op_md_vn_index_sub(MdcTriangle *triangle, MdcVertexNormals *work);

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

void op_ffxlight_to_omdlight(u8 *colors, u8 *directions, u32 *ambient)
{
    float color[4] __attribute__((aligned(16)));
    u32 oneBits;
    u32 packed;

    Sg_LightGetDir(0, directions);
    Sg_LightGetDir(1, directions + 0x10);
    Sg_LightGetDir(2, directions + 0x20);
    MMI_SQ_ZERO(0x30, directions);
    oneBits = 0x3F800000;
    op_light_flip_directions(directions);
    *(u32 *)(directions + 0x0C) = oneBits;
    *(u32 *)(directions + 0x1C) = oneBits;
    __asm__("");
    *(u32 *)(directions + 0x2C) = oneBits;
    Sg_LightGetColor(0, colors);
    Sg_LightGetColor(1, colors + 0x10);
    Sg_LightGetColor(2, colors + 0x20);
    MMI_SQ_ZERO(0x30, colors);
    EE_PROTO(int (*)(int, void *), Sg_LightGetColor)(3, color);
    __asm__("" : : "r"(0x70003F00));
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

void *op_oef2_entry_link(HeapCfg *resource, int index)
{
    uptr entryAddress;
    u32 value;

    entryAddress = resource->res;
    if (entryAddress > 0xFFFFF)
    {
        entryAddress += index * sizeof(T6_LtRes);
        /* DEBT(CAST): packed resources store target addresses as 32-bit words. */
        value = DISC_PTR(T6_LtRes, entryAddress)->shape;
        if (value == DISC_ADDR(resource))
        {
            value = 0;
        }
        return DISC_PTR(void, value);
    }

    entryAddress += index * sizeof(T6_LtRes);
    /* DEBT(CAST): unresolved table and target words are relative to this resource. */
    entryAddress += (uptr)resource;
    value = ((T6_LtRes *)entryAddress)->shape;
    if (value == 0)
    {
        return 0;
    }
    return (void *)((s32)value + (sptr)resource);
}

#if VU0_ASM
INCLUDE_HASM("game/op/op_2B6B50", op_md_spr_init);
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
    if (copy->geometry.tables.points == 0) {
        copy->geometry.tables.points = (void *)((u8 *)omd + omd->va);
    }
    if (copy->geometry.tables.normals == 0) {
        copy->geometry.tables.normals = (u8 *)omd + omd->na;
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
        draw->clamp.data = 0xA | (u64)(u16)req->left << 4 | (u64)(u16)req->right << 14 | (u64)(u16)req->top << 24
                           | (u64)(u16)req->bottom << 34;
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
extern u8 g_OpMdEtcLightColors[];

#define ETC_LIGHT_RADIANS(a) ((a) * 3.1415920257568359375f * 0.00048828125f)

typedef struct {
    u64 dma0;
    u64 dma1;
    u64 gif0;
    u64 gif1;
} EtcMarkerHeader;

void opu_md_etc_draw(void *model, void *matrix, void *local, void *transform, void *packet)
{
    u8 pad[0x80]; /* DEBT(FAKE): unused 0x80 bytes of frame below the request block */
    OpMdDrawBlock block;
    float *buffer; /* the light positions, then the packet, as in the original */
    u8 *marker;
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
    {
        EtcMarkerHeader *hdr = (EtcMarkerHeader *)buffer;
        hdr->gif0 = SCE_GIF_SET_TAG(4, 1, 1, GS_PRIM_SPRITE, 0, 3);
        hdr->gif1 = 0x441; /* RGBAQ and two corners (XYZF2) */
    }
    marker = (u8 *)buffer + 0x20;
    sceVu0RotTransPers((u8 *)buffer + 0x30, transform, light0, 0);
    sceVu0RotTransPers((u8 *)buffer + 0x60, transform, light1, 0);
    sceVu0RotTransPers((u8 *)buffer + 0x90, transform, light2, 0);
    sceVu0RotTransPers((u8 *)buffer + 0xC0, transform, light3, 0);
    markerColor = g_OpMdEtcLightMarkerColors;
    for (i = 3; i >= 0; i--) {
        *(u_long128 *)(marker + 0x20) = *(u_long128 *)(marker + 0x10);
        __asm__(""); /* DEBT(ORDER): keeps the copy ahead of the loads */
        *(s32 *)(marker + 0x10) -= 0x100;
        *(s32 *)(marker + 0x14) -= 0x80;
        *(s32 *)(marker + 0x20) += 0x100;
        *(s32 *)(marker + 0x24) += 0x80;
        *(u_long128 *)marker = *markerColor++;
        marker += 0x30;
    }
    op_packet_add_ot_after_ppp((u8 *)buffer, (marker - (u8 *)buffer) / 16, 0, 0);
    sceVu0InversMatrix((u_long128 *)local, (const u_long128 *)local);
    block.request.flags = MODEL_REQ_FLOAT_VERTICES | MODEL_REQ_CULL_BACK | MODEL_REQ_MODEL_ZBUF | MODEL_REQ_PATH3;
    block.request.workBuffer = packet;
    block.request.drawId = 0x88;
    block.request.textureOffsets.packed = 0;
    block.request.color.packed = 0x80808080;
    block.request.specular = 0x40404040;
    block.request.secondMatrix = matrix;
    block.request.matrix = matrix;
    block.request.lightColors = (Vec4 *)g_OpMdEtcLightColors;
    block.request.lightPositions = (Vec4 *)g_OpMdEtcLightPositions;
    block.request.localMatrix = local;
    block.request.packet = (u8 *)0x6C00000;
    block.request.geometry.packed = 0;
    block.request.x40 = 0;
    op_md_chara_path3(model, &block.request);
}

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
    req.geometry.packed = 0;
    req.x40 = 0;
    op_md_path3(model, &req);
}

extern s32 g_Op1MdDrawSavedRa;
extern u8 g_OpCameraMatrix[];
extern u8 g_OpScreenMatrix[];
void op_mul_m(void *a, void *b, void *c);
u8 *op_md_path3_clip(OmdH *a, OpMdDrawReq *req);
u8 *op_md_path3_fog(OmdH *a, OpMdDrawReq *req);
u8 *op_md_prim_ot_fog(OmdH *a, OpMdDrawReq *req);
u8 *op_md_prim_ot(OmdH *a, OpMdDrawReq *req);
u8 *op_md_one8_fog(OmdH *a, OpMdDrawReq *req);
u8 *op_md_one8(OmdH *a, OpMdDrawReq *req);

u8 *op1_md_draw(OmdH *omd, OpMdDrawReq *req)
{
    u32 flags;

    MIPS_STORE_RA(&g_Op1MdDrawSavedRa);
    flags = (u32)req->flags;
    if (flags & MODEL_REQ_CLIP) {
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

sptr op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *rootMatrix, void *cameraMatrix, void *screenMatrix, const Oef2Texture *envTex, float param, void *envRootMatrix)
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
        op_md_ref_nolight(mdcModel(part), req, envTex, param);
    }
    req->matrix = savedMatrix;
    req->localMatrix = savedLocalMatrix;
    return (sptr)req->packet;
}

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

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void op_md_list_bounds(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    int n;
    MdcModelEntry *part;

    min[0] = min[1] = min[2] = 16777216.0f;
    max[0] = max[1] = max[2] = -16777216.0f;
    VU0_LQC2(16, 0, min);
    VU0_LQC2(17, 0, max);
    n = model->count;
    part = model->entries;
    for (; n > 0; n--, part++) {
        register OmdH *mesh __asm__("$16") = (OmdH *)part->pkt; /* DEBT(REG): retain mesh in s0 across the matrix call setup. */
        Vec4 *v = (Vec4 *)(mesh->va + (sptr)mesh);
        int k = mesh->vc;

        op_mul_m(m, view, part->mat);
        OP_MD_BBOX_TRANSFORM_VERTS(m, v, k);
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
extern void op_md_ref_uv_make(void *omd, void *req, void *spr, void *envBuf, int param, int w, int h);
void op_md_normal_light4_plus_ffx(void *omd, void *req, void *spr);
void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
void func_002EA328(int code);

/* DEBT(ORDER): scalar pointers keep the texture and UV reads ahead of
 * packet stores on EE GCC. Direct union reads change the schedule. */
static inline u16 opTextureBase(const u16 *base) { return *base; }
static inline u32 opUvOffset(const s32 *offset) { return *offset; }
static inline u32 opTex0Word(const u32 *words, int index) { return words[index]; }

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
        register u32 col __asm__("$6") = (reqBuf)->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */ \
        OP_MD_UNPACK_COLOR_SPECULAR(reqBuf, col, spr2); \
    }

#define OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, texTab, reqBuf) \
    { \
        register u32 scrollU __asm__("$9") = opUvOffset(&(reqBuf)->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */ \
        register u32 scrollV __asm__("$8") = opUvOffset(&(reqBuf)->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */ \
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV); \
    }

#define OP_MD_ADD_STAT_S8(field, cnt) \
    { \
        register OpDrawStats *stats __asm__("$8") = &g_OpDrawStats; /* DEBT(REG): retain the counter base in $8 during primitive setup. */ \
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
    u8 *reqPtr = (u8 *)reqArg;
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
    __asm__("");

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

    opMdCopyRequest(reqBuf, reqPtr);
    reqPtr = (u8 *)reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.tables.points);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        s32 vertexCount = omd->vc;
        u8 *vertices = reqBuf->workBuffer;
        u8 *normals = vertices + (vertexCount << 4);
        u32 flags;
        u8 *normalRows;
        u8 *vertexRows;
        s32 primOffset;
        register u32 blendOverride __asm__("$5");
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
                u8 *normalDst = MODEL_RENDER(spr)->normals;
                op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                {
                    u8 *normalSrc = reqBuf->geometry.tables.normals;

                    count = omd->nc;
                    if (count > 0) {
                        normalRows = MODEL_RENDER(spr)->normals;
                        vertexRows = MODEL_RENDER(spr)->vertices;
                        primOffset = omd->pa;
                        blendOverride = reqBuf->drawId;
                        do {
                            OP_MD_LIGHT_NORMAL_S16(normalSrc, normalDst);
                            normalDst += 0x10;
                            normalSrc += 6;
                            count--;
                        } while (count > 0);
                        goto gs_setup; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
            }
            normalRows = MODEL_RENDER(spr)->normals;
            vertexRows = MODEL_RENDER(spr)->vertices;
            primOffset = omd->pa;
            blendOverride = reqBuf->drawId;
        } else {
            op_md_vertex_point4_s16(omd, reqBuf, spr);
            normalRows = MODEL_RENDER(spr)->normals;
            vertexRows = MODEL_RENDER(spr)->vertices;
            primOffset = omd->pa;
            blendOverride = reqBuf->drawId;
        }

    gs_setup:
        {
            GsEnvPacket *initEnv;
            GsEnvPacket *packetEnv;
            u64 setupTag = MODEL_AD_TAG(5);
            u64 setupRegisters = GIF_REGS_AD(5);
            u64 tex0Register = GS_REG_TEX0_1;

            __asm__("" : "+r"(setupRegisters), "+r"(tex0Register), "+r"(primOffset) : "r"(setupTag)); /* DEBT(ORDER): build 3 constants before moves */
            vtxBuf = vertexRows;
            normBuf = normalRows;
            prim = (OmdPrimH *)((u8 *)omd + primOffset);
            initEnv = &g_GsEnvInitPacket;
            packetEnv = &g_OpMdGsEnvPacket;
            __asm__("" : "+r"(vtxBuf), "+r"(prim), "+r"(initEnv) : "r"(packetEnv), "r"(normBuf)); /* DEBT(ORDER): moves/addu before initEnv/packetEnv lo */
            MODEL_DRAW(spr)->gif[0] = setupTag;
            MODEL_DRAW(spr)->gif[1] = setupRegisters;
            MODEL_DRAW(spr)->tex0.reg = tex0Register;

            if (blendOverride != 0) {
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

    {
        u32 ptByte = (u8)prim->ptype;
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
            case OMD_G3:
            case OMD_G3L:
                MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(9);
                MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 8);
                MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_TRI);
                count = prim->pc;
                g_OpDrawStats.submittedTriangles += count;
                {
                    s32 type = prim->ptype;
                    prim++;
                    if (type == OMD_G3L) {
                        goto lit_tri_untex; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
                OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr2, vtxBuf);
                __asm__("" : : "m"(g_OpScratchStackIdx)); /* DEBT(ORDER): Weight the scratch index over the draw counters so its address stays in fp. */
                ptByte = (u8)prim->ptype;
                goto tail_0; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_GT3:
        case OMD_GT3L:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(13);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 12);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_TRI);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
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
            count = prim->pc;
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
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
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

        tail_0:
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
            if (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY) {
                goto tail_2; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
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
            if (DMA_FROM_SPR_CHCR & DMA_CHANNEL_BUSY) {
                goto tail_6; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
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
    volatile u32 savedPacket; /* volatile: the packet word is stored but never read back */
    u8 *reqPtr = (u8 *)reqArg;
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

    opMdCopyRequest(reqBuf, reqPtr);
    reqPtr = (u8 *)reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.tables.points);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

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
    {
        u32 ptByte = (u8)prim->ptype;
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
        case OMD_G3:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(9);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_FOG, 8);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_TRI);
            count = prim->pc;
            g_OpDrawStats.submittedTriangles += count;
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_0; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_GT3:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(13);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_TRI);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            g_OpDrawStats.submittedTriangles += count;
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_G4:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(11);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 10);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(2, MODEL_REGS_QUAD);
            count = prim->pc;
            g_OpDrawStats.submittedQuads += count;
            prim++;
            OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case OMD_GT4:
            MODEL_DRAW(spr)->dma[0] = DMA_TAG_NEXT(16);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 15);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_AFTER_AD(3, MODEL_REGS_TEX_QUAD);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = GS_REG_TEX0_1;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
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

/* Draws a model at once over PATH3, in the order of its groups. The settings are sent once per group, the faces follow
 * in batches from the scratchpad. Lights as in op_md_prim_ot; also draws the extended groups, of which OMD_EXTENDED_GT3
 * brings a second TEX0 and a PRIM value. Nothing goes to memory: request.packet is returned as it came. */
u8 *op_md_path3(OmdH *model, OpMdDrawReq *req)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* the lights relative to the model */
    u_long128 savedNormBuf; /* normBuf during func_002B37A0; OP_MD_DRAW_DIRECT_TRI_TEX_22 loads it again */
    uptr vertexCount;
    u8 *normalDst;
    OmdH *omd;
    register u32 *texTab __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 count;
    OmdPrimH *prim;
    register u8 *spr2 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *vtxBuf;
    register u8 *spr __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *normBuf __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    int spIdx;
    register s32 value __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation. Vertex count, offset, counters. */

    (void)stackPad;
    HOST_ONLY(reqBuf = req; omd = model;)
    __asm__("" : "=r"(reqBuf), "=r"(omd) : "0"(req), "1"(model)); /* DEBT(ORDER): keep prologue saves and jal 2b73d8 arg reloads */
    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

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

    {
        u8 *vertices = reqBuf->workBuffer;
        u8 *normals;
        u32 flags;
        register u8 *normalRows __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *vertexRows;
        value = omd->vc;
        vertexCount = (u16)omd->vc;
        normals = vertices + (value << 4);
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
                        u8 *normalSrc = reqBuf->geometry.tables.normals;
                        count = omd->nc;
                        if (count > 0) {
                            normalRows = MODEL_RENDER(spr)->normals;
                            vertexRows = MODEL_RENDER(spr)->vertices;
                            value = omd->pa;
                            do {
                                OP_MD_LIGHT_NORMAL_S16(normalSrc, normalDst);
                                normalDst += 0x10;
                                normalSrc += 6;
                                count--;
                            } while (count > 0);
                            __asm__("" : "+r"(value)); /* DEBT(ORDER): lw normalRows before lui $t2 and lw vertexRows */
                            prim = (OmdPrimH *)((u8 *)omd + value);
                            goto after_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                        }
                    }
                } else {
                    op_md_white_vectors(omd, (sptr)reqBuf, MODEL_RENDER(spr));
                }
            }
        } else {
            u32 modelFlags = omd->flag;
            u8 *vertexDst = vertices;
            normalDst = normals;
            if ((flags | modelFlags) & MODEL_REQ_FLOAT_VERTICES) {
                if (modelFlags & OMD_NORMAL_INDEX) {
                    OP_MD_SKIN_TRANSFORM_AND_LIGHT(reqBuf, omd, vertexCount, normalDst, vertexDst);
                    __asm__("" : "+r"(normalDst)); /* DEBT(ORDER): prevent gcse copy-prop of nb across skin asm */
                    normalRows = normalDst;
                    vertexRows = vertices;
                    __asm__(""); /* DEBT(ORDER): move a0 second */
                    value = omd->pa;
                    prim = (OmdPrimH *)((u8 *)omd + value);
                    goto after_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
                op_md_vertex_point4_float(omd, reqBuf, spr);
            } else {
                op_md_vertex_point4_s16(omd, reqBuf, spr);
            }
        }

        normalRows = MODEL_RENDER(spr)->normals;
        vertexRows = MODEL_RENDER(spr)->vertices;
        __asm__("" : "+r"(omd) : "r"(normalRows)); /* DEBT(ORDER): lw normalRows before lui $t2 and lw vertexRows */
        value = omd->pa;
        prim = (OmdPrimH *)((u8 *)omd + value);

    after_prim:
        vtxBuf = vertexRows;
        normBuf = normalRows;
        OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    }

    {
        register u64 registers __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
        register OpDrawStats *stats __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            u64 tag = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
            registers = MODEL_REGS_TRI;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        {
            s32 litType;
            s32 submitted;
            s32 type;
            count = prim->pc;
            stats = &g_OpDrawStats;
            litType = OMD_G3L;
            submitted = stats->submittedTriangles;
            stats->submittedTriangles = submitted + count;
            type = prim->ptype;
            prim++;
            if (type == litType) {
                goto lit_tri_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
    case OMD_GT3L:
        {
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            texTab = g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, texTab, reqBuf);
        }
        {
            s32 litType;
            s32 submitted;
            s32 type;
            count = prim->pc;
            stats = &g_OpDrawStats;
            litType = OMD_GT3L;
            submitted = stats->submittedTriangles;
            stats->submittedTriangles = submitted + count;
            type = prim->ptype;
            prim++;
            if (type == litType) {
                goto lit_tri_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
    case OMD_G4L:
        {
            u64 tag = MODEL_PRIM_TAG(MODEL_QUAD, 8);
            registers = MODEL_REGS_QUAD;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        {
            s32 type = prim->ptype;
            prim++;
            if (type == OMD_G4L) {
                goto lit_quad_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
    case OMD_GT4L:
        {
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            texTab = g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, texTab, reqBuf);
        }
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        {
            s32 type = prim->ptype;
            prim++;
            if (type == OMD_GT4L) {
                goto lit_quad_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_EXTENDED_G3:
        {
            register s32 records __asm__("$9") = prim->pc; /* DEBT(REG): carry the extended group count over the empty-group branch in $9. */
            if (records == 0) {
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            {
                u64 tag = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
                registers = MODEL_REGS_TRI;
                MODEL_RENDER(spr)->primitiveTag.control = tag;
                MODEL_RENDER(spr)->primitiveTag.registers = registers;
            }
            OP_MD_KICK_STATE(spr2);
            {
                count = records;
                stats = &g_OpDrawStats;
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                value = stats->submittedTriangles;
                stats->submittedTriangles = value + count;
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_EXTENDED_GT3:
        if (prim->pc == 0) {
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        {
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            u32 *sizeTable = g_OpTexSizeTable;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, sizeTable, scrollU, scrollV);
        }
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
        {
            /* Saves the EE register over the call below. */
            EE_ONLY(register u_long128 normBufQuad __asm__("$25");) /* DEBT(REG): pin to match ee-gcc register allocation */
            EE_ONLY(savedNormBuf = normBufQuad;)
        }
        func_002B37A0();
        OP_MD_KICK_STATE(spr2);
        {
            stats = &g_OpDrawStats;
            count = prim->pc;
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            value = stats->submittedTriangles;
            stats->submittedTriangles = value + count;
        }
        OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr2, vtxBuf, normBuf, savedNormBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    lit_tri_untex:
        OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    lit_tri_tex:
        OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    lit_quad_untex:
        OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    lit_quad_tex:
        OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    default:
        break;
    }
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    value = g_OpScratchStackIdx;
    g_OpScratchStackIdx = value - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

/* op_md_path3 with the fog of op_md_prim_ot_fog: only the four types without light, and no extended groups. */
u8 *op_md_path3_fog(OmdH *omd, OpMdDrawReq *req)
{
    u32 stackPad[40]; /* DEBT(PADDING): preserve original 0x130 leaf stack frame */
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *spr2 __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    s32 index; /* table offset, later the scratch stack index */
    register u64 registers __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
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
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *table = reqBuf->geometry.tables.points;
        void *points;
        void *normals;

        if (table == 0) {
            index = omd->va;
            points = (u8 *)omd + index;
        } else {
            points = table;
        }
        normals = reqBuf->geometry.tables.normals;
        if (normals == 0) {
            normals = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.points = points;
        reqBuf->geometry.tables.normals = normals;
    }
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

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
        registers = MODEL_REGS_TRI;
        MODEL_RENDER(spr)->primitiveTag.registers = registers;
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 8);
        registers = MODEL_REGS_QUAD;
        MODEL_RENDER(spr)->primitiveTag.registers = registers;
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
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
    register u8 *mvp __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation. Later the draw counters. */
    float *clipMtx;
    register u8 *vertSrc __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr2 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    register u32 reserved __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OmdPrimH *prim;
    u8 *rawVtxBuf;
    register u32 colorOrBias __asm__("$15"); /* DEBT(REG): pin to match ee-gcc register allocation. The colour, then the offset on z. */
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
        u8 *points = (void *)reqBuf->geometry.tables.points;
        vertSrc = points;
        if (points == 0) {
            index = omd->va;
            vertSrc = (u8 *)omd + index;
        }
    }
    {
        void *table = reqBuf->geometry.tables.normals;
        u8 *normSrc;

        if (table == 0) {
            normSrc = (u8 *)omd + omd->na;
        } else {
            normSrc = table;
        }
        reqBuf->geometry.tables.normals = normSrc;
    }
    reqBuf->geometry.tables.points = (T6_LtPt *)vertSrc;

    colorOrBias = reqBuf->color.packed;
    OP_MD_UNPACK_COLOR(colorOrBias);
    OP_MD_STORE_COLOR(spr2);
    specularOrRows = &reqBuf->specular;
    OP_MD_UNPACK_SPECULAR(specularOrRows, spr2);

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
        register u8 *scrBuf __asm__("$7") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        register sptr vertexCount __asm__("$14"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *clipBuf __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register sptr value __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        mvp = reqBuf->matrix;
        colorOrBias = 0;

        MODEL_RENDER(spr)->normals = scrBuf;
        {
            u_long128 row0;
            u_long128 row1;
            register s32 clipOffset __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            row0 = *(u_long128 *)(mvp + 0x00);
            vertexCount = omd->vc;
            /* DEBT(CAST): Direct member writes move the third row ahead of the model header load. */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[0])) = row0;
            value = vertexCount << 4;
            clipOffset = vertexCount << 5;
            row1 = *(u_long128 *)(mvp + 0x10);
            specularOrRows = scrBuf + value;
            clipBuf = scrBuf + clipOffset;
            MODEL_RENDER(spr)->vertices = specularOrRows;
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[1])) = row1;
            MODEL_RENDER(spr)->clip = clipBuf;
        }
        __asm__(""); /* DEBT(ORDER): finish buffer ptrs */
        *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[2])) = *(u_long128 *)(mvp + 0x20);
        {
            u32 requestFlags = reqBuf->flags;
            u32 modelFlags = omd->flag;
            register u8 *src __asm__("$13"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstScr __asm__("$12"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstClip __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstRaw __asm__("$10"); /* DEBT(REG): pin to match ee-gcc register allocation */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[3])) = *(u_long128 *)(mvp + 0x30);
            if ((requestFlags | modelFlags) & MODEL_REQ_FLOAT_VERTICES) {
                s32 remaining;
                value = (sptr)clipMtx;
                src = vertSrc;
                dstScr = scrBuf;
                dstClip = clipBuf;
                dstRaw = specularOrRows;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)value, colorOrBias);
                remaining = vertexCount;
                if (vertexCount > 0) {
                    for (; remaining > 0; remaining--) {
                        OP_MD_TRANSFORM_CLIP_VERT_F32(src, dstScr, dstRaw, dstClip);
                        src += 0x10;
                        dstScr += 0x10;
                        dstRaw += 0x10;
                        dstClip += 0x10;
                    }
                }
            } else {
                value = (sptr)clipMtx;
                src = vertSrc;
                dstScr = scrBuf;
                dstClip = clipBuf;
                dstRaw = specularOrRows;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)value, colorOrBias);
                value = vertexCount;
                if (value > 0) {
                    __asm__("" : "+r"(specularOrRows)); /* DEBT(ORDER): the row pointer is copied from dstRaw in front of this loop */
                    do {
                        OP_MD_TRANSFORM_CLIP_VERT_S16(src, dstScr, dstRaw, dstClip);
                        src += 0x6;
                        dstScr += 0x10;
                        dstRaw += 0x10;
                        dstClip += 0x10;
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
            rawVtxBuf = MODEL_RENDER(spr)->vertices;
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

    {
        register u64 registers __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            u64 tag = MODEL_VERTEX_TAG(MODEL_TRIANGLE, 2);
            u64 clipTag = MODEL_VERTEX_TAG(MODEL_CLIPPED, 2);
            registers = MODEL_REGS_VERTEX;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->clipTag.control = clipTag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
            MODEL_RENDER(spr)->clipTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 submitted;
            mvp = (u8 *)&g_OpDrawStats;
            submitted = ((OpDrawStats *)mvp)->submittedTriangles;
            prim++;
            ((OpDrawStats *)mvp)->submittedTriangles = submitted + count;
        }
        OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
    case OMD_GT3L:
        {
            u64 registerList = MODEL_REGS_TEX_VERTEX;
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 3);
            MODEL_RENDER(spr)->primitiveTag.registers = registerList;
            MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED | GS_PRIM_TEXTURED, 3);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_RENDER(spr)->clipTag.registers = registerList;
            count = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        }
        count = prim->pc;
        {
            s32 submitted;
            mvp = (u8 *)&g_OpDrawStats;
            submitted = ((OpDrawStats *)mvp)->submittedTriangles;
            prim++;
            ((OpDrawStats *)mvp)->submittedTriangles = submitted + count;
        }
        OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
    case OMD_G4L:
        {
            u64 tag = MODEL_VERTEX_TAG(MODEL_QUAD, 2);
            u64 clipTag = MODEL_VERTEX_TAG(MODEL_CLIPPED, 2);
            registers = MODEL_REGS_VERTEX;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->clipTag.control = clipTag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
            MODEL_RENDER(spr)->clipTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
    case OMD_GT4L:
        {
            u64 registerList = MODEL_REGS_TEX_VERTEX;
            MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = MODEL_VERTEX_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 3);
            MODEL_RENDER(spr)->primitiveTag.registers = registerList;
            MODEL_RENDER(spr)->clipTag.control = MODEL_VERTEX_TAG(MODEL_CLIPPED | GS_PRIM_TEXTURED, 3);
            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_RENDER(spr)->clipTag.registers = registerList;
            count = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        }
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(reserved));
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
    register u8 *spr2 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): the drawing blocks read it once each, too little weight for this register */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *normBuf;
    s32 count;
    OmdPrimH *prim;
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
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *points = reqBuf->geometry.tables.points;

        reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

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
                u8 *source;
                u8 *normal = normals;

                op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                source = reqBuf->geometry.tables.normals;
                for (count = omd->nc; count > 0; count--) {
                    OP_MD_LIGHT_NORMAL_S16(source, normal);
                    normal += 0x10;
                    source += 6;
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

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        count = prim->pc;
        g_OpDrawStats.submittedTriangles += count;
        if (prim->ptype == OMD_G3L) {
            goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = prim->pc;
        g_OpDrawStats.submittedTriangles += count;
        if (prim->ptype == OMD_GT3L) {
            goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
    case OMD_G4L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD, 8);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        if (prim->ptype == OMD_G4L) {
            goto prim_err; /* DEBT(GOTO): the error call is shared by four cases; written out in each case gcc does not merge them */
        }
        prim++;
        OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        if (prim->ptype != OMD_GT4L) {
            prim++;
            OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
            goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
    prim_err:
        DebugPrintf(g_OpMdOne8LightErrMsg);
        func_002EA328(1);
        break;

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_FLUSH_ONE8_OT(spr2);
    {
        s32 idx = g_OpScratchStackIdx;
        g_OpScratchStackIdx = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

/* op_md_one8 with the fog of op_md_prim_ot_fog, and without the lighting of normals. */
u8 *op_md_one8_fog(OmdH *omd, OpMdDrawReq *req)
{
    u32 stackPad[32]; /* DEBT(PADDING): preserve original 0x120 stack frame */
    register OmdPrimH *prim __asm__("$19"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $19. */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *spr2 __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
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
    opMdCopyRequest(reqBuf, (u8 *)req);
    req = reqBuf;
    MODEL_CLEAR_COUNTERS(spr2);
    {
        void *points = reqBuf->geometry.tables.points;
        reqBuf->packet = (u8 *)(((uptr)reqBuf->packet + 0x3F) & (EE_ADDRESS_MASK & ~(uptr)0x3F));
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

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

    initEnv = &g_GsEnvInitPacket;
    packetEnv = &g_OpMdGsEnvPacket;
    {
        register s32 offset __asm__("$2") = omd->pa; /* DEBT(REG): hold the header offset in $2. */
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
        count = prim->pc;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = prim->pc;
        g_OpDrawStats.submittedTriangles += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_FOG, 8);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_QUAD;
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED | GS_PRIM_FOG, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        OP_MD_OT_UV_SCROLL(spr2, g_OpTexSizeTable, opUvOffset(&reqBuf->uv.offset.u), opUvOffset(&reqBuf->uv.offset.v));
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        DebugPrintf(g_OpMdOnefLightErrMsg);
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
    u8 *reqPtr = (u8 *)reqArg;
    u8 *spr2;
    u8 *spr;
    register OpMdDrawReq *reqBuf __asm__("$22"); /* DEBT(REG): without the pin it swaps with spr2 */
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
    OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, reqBuf->geometry.tables.points);

    {
        register u32 color __asm__("$7") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(color);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        u32 fog = op_ffxambient_to_omdambient();
        u32 *specular = &reqBuf->specular;
        u32 level = reqBuf->baseLevel;

        OP_MD_INIT_FOG_SPECULAR(specular, level, fog, spr2);
    }

    {
        s32 vertexCount = omd->vc;
        u8 *vertices = reqBuf->workBuffer;
        register u32 flags __asm__("$13"); /* DEBT(REG): pin to match ee-gcc register allocation */

        MODEL_RENDER(spr)->vertices = vertices;
        MODEL_ROWS(spr)->normals = vertices + (vertexCount << 5);
        flags = reqBuf->flags;
        if (!(flags & MODEL_REQ_POINT_LIGHTS)) {
            OP_MD_TRANSFORM_VERTS(omd, reqPtr, spr2);
            {
                register s32 normalCount __asm__("$12") = omd->nc; /* DEBT(REG): pin to match ee-gcc register allocation */

                if (normalCount != 0 && !(value = flags & MODEL_REQ_UNLIT)) {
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
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD, 6);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TRI;
        DebugPrintf(g_OpMdCharaPath3Fmt, prim);
        func_002EA328(1);
        break;

    case MDC_TRIANGLE_GROUP:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED | GS_PRIM_FOG, 9);
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        {
            register u32 palette __asm__("$3") = opTextureBase(&reqBuf->textureOffsets.base.palette); /* DEBT(REG): the texture offset gets $4 */

            MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (palette << 5);
        }
        OP_MD_UNPACK_PRIM_COLOR(prim, spr2);
        OP_MD_UV_SCROLL_AND_KICK_STATE(reqBuf, spr2);
        count = prim->pc;
        {
            register OpDrawStats *stats __asm__("$4") = &g_OpDrawStats; /* DEBT(REG): keep the submitted triangle counter base in a0. */
            stats->submittedTriangles += count;
        }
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

/* Draws a model over PATH3 with the reflection map envTex in place of its own textures. op_md_ref_uv_make computes the
 * coordinates per normal, so the groups need normals: textured types with L, and the triangles of a character model.
 * No lighting and no fog; repeats the texture from now on, also for later drawers of the model. */
void op_md_ref_nolight(OmdH *omd, OpMdDrawReq *reqBuf, const Oef2Texture *envTex, float param)
{
    s32 count;
    u8 *spr;
    u8 *normBuf;
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *vtxBuf __asm__("$25"); /* DEBT(REG): hold vertex buffer for VU setup. */
    u8 *envBuf;
    register s64 tex0 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u32 *texTab __asm__("$8"); /* DEBT(REG): keep the UV table base live across packet writes. */
    register u32 scrollV __asm__("$9"); /* DEBT(REG): preserve the UV input register across packet stores. */

    __asm__(""); /* DEBT(ORDER): keep prologue save order before spr alloc */
    spr = (u8 *)op_spr_alloc(MODEL_SCRATCH_SIZE);
    omd->flag |= OMD_TEXTURE_REPEAT;
    reqBuf = op_md_spr_init(omd, reqBuf, spr);

    {
        tex0 = (s32)reqBuf->color.packed;
        OP_MD_UNPACK_COLOR(tex0);
    }
    OP_MD_STORE_COLOR(spr);
    {
        register u32 *specular __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specular, spr);
    }

    {
        register s32 normalCount __asm__("$4") = omd->nc; /* DEBT(REG): pass normal count in the first argument register. */
        envBuf = MODEL_RENDER(spr)->normals + (normalCount << 4);
        *(u8 **)(spr + 0x400) = envBuf;
    }

    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr);
    op_md_ref_uv_make(omd, reqBuf, spr, envBuf, (int)param, envTex->bufferWidth << 4, envTex->b0B << 4);

    prim = omdPrimitives(omd);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        tex0 = envTex->header.tex0;
        texTab = g_OpTexSizeTable;
        count = opUvOffset(&reqBuf->uv.offset.u);
        scrollV = opUvOffset(&reqBuf->uv.offset.v);
        ((ModelPackedTex *)spr)->tex0.data = tex0;
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, count, scrollV);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_ENV_TRI_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        tex0 = envTex->header.tex0;
        texTab = g_OpTexSizeTable;
        count = opUvOffset(&reqBuf->uv.offset.u);
        scrollV = opUvOffset(&reqBuf->uv.offset.v);
        ((ModelPackedTex *)spr)->tex0.data = tex0;
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, count, scrollV);
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        prim++;
        OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case MDC_TRIANGLE_GROUP:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        tex0 = envTex->header.tex0;
        texTab = g_OpTexSizeTable;
        count = opUvOffset(&reqBuf->uv.offset.u);
        scrollV = opUvOffset(&reqBuf->uv.offset.v);
        ((ModelPackedTex *)spr)->tex0.data = tex0;
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, count, scrollV);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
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

/* Like gsEnvQuad: single words of an A+D pair through a pointer of their own type. */
static inline u64 gsEnvRegister(const GsEnvEntry *entry)
{
    const u64 *reg = &entry->ad.reg;
    return *reg;
}

static inline u32 gsEnvLowWord(const GsEnvEntry *entry)
{
    const u32 *word = (const u32 *)entry->words;
    return *word;
}

/* Draws a model over PATH3 with every vertex at the depth zValue, whatever the depth buffer holds: a packet in front
 * sets TEST, FRAME (with frameMask as write mask) and ZBUF, one behind it restores them. Only the types without light. */
u8 *op_md_draw_zbuf(OmdH *omdArg, OpMdDrawReq *reqArg, s32 zValueArg, u32 frameMaskArg)
{
    OmdH *omd;
    OpMdDrawReq *reqBuf;
    s32 zValue;
    u32 frameMask;
    register u8 *spr2 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    u8 *vtxBuf;
    register u8 *normBuf __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. Also holds the texture size table. */
    OmdPrimH *prim;
    GsEnvPacket *env;
    u16 vertexCount;
    int spIdx;
    int value; /* the size of a row of vertices, then the depth of the scratch stack */
    s32 work; /* the flags of the request, then the number of vertices */

    HOST_ONLY(reqBuf = reqArg; frameMask = frameMaskArg; zValue = zValueArg; omd = omdArg;)
    __asm__("" : "=r"(reqBuf), "=r"(frameMask), "=r"(zValue), "=r"(omd)
            : "0"(reqArg), "1"(frameMaskArg), "2"(zValueArg), "3"(omdArg)); /* DEBT(ORDER): copy the arguments in this order */
    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

    work = reqBuf->flags | MODEL_REQ_MODEL_ZBUF;
    reqBuf->flags = work;
    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spTab[spIdx] = spr + MODEL_SCRATCH_SIZE;
    }
    reqBuf = op_md_spr_init(omd, reqBuf, spr);
    spr2 = spr;
    MODEL_CLEAR_COUNTERS(spr2);
    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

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
        s32 limit = vertexCount << 16;
        Vec4 *vertex = (Vec4 *)MODEL_RENDER(spr)->vertices;

        for (count = 0; count < (work = limit >> 16); count++, vertex++) {
            vertex->z = z;
            __asm__("" : "+r"(limit), "+r"(vertex)); /* DEBT(ORDER): shift limit in every pass, after the store */
        }
    }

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
    sceDmaSend(g_OpDmaGif, (void *)((uptr)spr + (0x80000000U + offsetof(ModelGsScratch, setup))));

    prim = omdPrimitives(omd);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

    {
        register u32 reserved __asm__("$7"); /* DEBT(REG): ee-gcc 2.9 picks $7 over $8 for %hi(g_OpDrawStats) after OP_MD_KICK_STATE */
        register s64 registers __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag = MODEL_PRIM_TAG(MODEL_TRIANGLE, 6);
            registers = MODEL_REGS_TRI;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_TRIANGLE | GS_PRIM_TEXTURED, 9);
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_TRI;
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G4:
        {
            u64 tag = MODEL_PRIM_TAG(MODEL_QUAD, 8);
            registers = MODEL_REGS_QUAD;
            MODEL_RENDER(spr)->primitiveTag.control = tag;
            MODEL_RENDER(spr)->primitiveTag.registers = registers;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            prim++;
            g_OpDrawStats.submittedQuads += count;
            __asm__("" : : "r"(reserved)); /* DEBT(ORDER): reserve $7 so %hi(g_OpDrawStats) uses $8 */
        }
        OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = MODEL_PRIM_TAG(MODEL_QUAD | GS_PRIM_TEXTURED, 12);
        MODEL_DRAW(spr)->tex0.words[0] = opTex0Word(prim->tex0.words, 0) + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = MODEL_REGS_TEX_QUAD;
        MODEL_DRAW(spr)->tex0.words[1] = opTex0Word(prim->tex0.words, 1) + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        {
            prim++;
            g_OpDrawStats.submittedQuads += count;
            __asm__("" : : "r"(reserved), "r"(normBuf)); /* DEBT(ORDER): reserve $7 for %hi(g_OpDrawStats) and retain dead normBuf load in s7 */
        }
        OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        DebugPrintf(g_OpMdDrawZbufLightErrMsg);
        func_002EA328(1);
        break;

    default:
        break;
    }
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    op_gif_dma_wait();
    sceDmaSend(g_OpDmaGif, (void *)((uptr)spr + (0x80000000U + offsetof(ModelGsScratch, restore))));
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

/* The standard chain sets CLAMP before the primitives. With TEST or ZBUF
 * overrides the setup grows by two A+D entries and a restore follows the draw. */
typedef struct {
    s64 dma;
    u64 reserved;
    ShapeGifTag setup;
    u64 clamp[2]; /* Only the low half of this packed GIF register is written. */
    union {
        ShapeGifTag draw;
        struct {
            GsAdPacket test;
            GsAdPacket zbuf;
            ShapeGifTag draw;
        } override;
    } body;
} ShapeChainHeader;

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
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x80 stack frame */
    u8 *pkt;
    register OpShapePacket *shape __asm__("$17") = shapeArg; /* DEBT(REG): retain the shape in s1 through VU setup. */
    register ShapeChainHeader *hdr __asm__("$18"); /* DEBT(REG): retain the packet header in s2 across VU calls */
    u16 flags;
    u16 shapeFlags;
    s16 *verts;
    union {
        u8 *attrs;
        u32 count;
    } stream; /* DEBT(TYPE): one register for the attributes of the VU0 blocks, then the number of primitives drawn */
    union {
        u32 count;
        ShapeRestore *restore;
    } drawn; /* DEBT(TYPE): one register for the count from the VU0 blocks, then the packet that restores the GS state */
    u32 total; /* tells whether the packet changes the GS state, then the number of shapes drawn so far */
    u32 primFog;
    s32 qwc;
    s32 otIdx;

    (void)stackPad;
    flags = draw->flags;
    if (!(flags & SHAPE_DRAW_PATH3)) {
        uptr address = (uptr)draw->packet + 0xF;
        uptr mask = ~(uptr)0xF;
        pkt = (u8 *)(address & mask);
    } else {
        pkt = (u8 *)op_spr_alloc(SHAPE_SCRATCH_SIZE);
        flags = draw->flags;
    }

    {
        OpDrawStats *stats = &g_OpDrawStats;
        s32 shapeCount = shape->count;
        register s32 attrOffset __asm__("$4"); /* DEBT(REG): load the attribute offset in a0 before the previous count */
        s32 submitted;
        s32 newSubmitted;
        ModelClipData *clipBounds;
        attrOffset = shape->attrOffset;
        submitted = stats->submittedShapes;
        stream.attrs = (u8 *)shape + attrOffset;
        clipBounds = &g_OpClipBounds;
        newSubmitted = submitted + shapeCount;
        hdr = (ShapeChainHeader *)pkt;
        stats->submittedShapes = newSubmitted;
        verts = shape->vertices;
        OP_VU0_LOAD_CLIP_BOUNDS(clipBounds);
    }

    pkt += offsetof(ShapeChainHeader, body.draw) + sizeof(ShapeGifTag);
    shapeFlags = shape->flags;
    {
        u8 *overridePkt;

        total = flags & (SHAPE_DRAW_ALPHA_ONLY | SHAPE_DRAW_Z_WRITE);
        overridePkt = pkt + 2 * sizeof(GsAdPacket);
        if (total) {
            pkt = overridePkt;
        }
    }

    if (!(shapeFlags & SHAPE_QUADS)) {
        if (!(flags & SHAPE_DRAW_FOG)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_SPRITE(shape, draw, verts, stream.attrs, pkt, drawn.count);
            } else {
                OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, verts, stream.attrs, pkt, drawn.count);
            }
        } else {
            OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, verts, stream.attrs, pkt, drawn.count);
        }
    } else {
        if (!(flags & SHAPE_DRAW_FOG)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_QUAD(shape, draw, verts, stream.attrs, pkt, drawn.count);
            } else {
                OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, verts, stream.attrs, pkt, drawn.count);
            }
        } else {
            OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, verts, stream.attrs, pkt, drawn.count);
        }
    }
    __asm__("" : "+r"(flags), "+r"(shapeFlags)); /* DEBT(ORDER): recompute flag tests after VU0 loop */

    {
        stream.count = drawn.count;
        total = g_OpDrawStats.drawnShapes + stream.count;
        g_OpDrawStats.drawnShapes = total;
        primFog = (flags & SHAPE_DRAW_FOG_VALUE) ? GS_PRIM_FOG : 0;
        if (stream.count != 0) {
            if (flags & (SHAPE_DRAW_ALPHA_ONLY | SHAPE_DRAW_Z_WRITE)) {
                GsEnvPacket *env = &g_GsEnvInitPacket;

                drawn.restore = (ShapeRestore *)pkt;
                hdr->setup.control = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
                hdr->setup.registers = GIF_REGS_AD(2) << 4 | GS_REG_CLAMP_1;
                hdr->clamp[0] = GS_CLAMP_EDGE;
                hdr->body.override.test.reg = GS_REG_TEST_1;
                if (flags & SHAPE_DRAW_ALPHA_ONLY) {
                    hdr->body.override.test.data = GS_TEST_ALPHA_ONLY;
                } else {
                    hdr->body.override.test.data = env->test.ad.data;
                }
                hdr->body.override.zbuf.reg = GS_REG_ZBUF_1;
                if (flags & SHAPE_DRAW_Z_WRITE) {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data & 0xFFFFFFFEFFFFFFFFULL;
                } else {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data;
                }

                if (shapeFlags & SHAPE_QUADS) {
                    u64 tagLow = (u64)(u16)stream.count | 0xE000000000000000ULL;
                    u64 tagHigh = ((u64)(primFog | SHAPE_QUAD) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = SHAPE_REGS_QUAD;
                    hdr->body.override.draw.control = tagLow | tagHigh;
                } else {
                    u64 tagLow = (u64)(u16)stream.count | 0x7000000000000000ULL;
                    u64 tagHigh = ((u64)(primFog | SHAPE_SPRITE) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = SHAPE_REGS_SPRITE;
                    hdr->body.override.draw.control = tagLow | tagHigh;
                }

                drawn.restore->setup.control = MODEL_AD_TAG(2);
                drawn.restore->test = gsEnvQuad(&env->test);
                drawn.restore->setup.registers = GIF_REGS_AD(2);
                drawn.restore->zbuf = gsEnvQuad(&env->zbuf);
                pkt += sizeof(ShapeRestore);
            } else {
                hdr->setup.control = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
                hdr->setup.registers = GS_REG_CLAMP_1;
                hdr->clamp[0] = GS_CLAMP_EDGE;
                if (shapeFlags & SHAPE_QUADS) {
                    u64 tagLow = (((u64)stream.count | 0x8000ULL) & 0xFFFFULL) | 0xE000000000000000ULL;
                    u64 tagHigh = ((u64)(primFog | SHAPE_QUAD) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = tagLow | tagHigh;
                    hdr->body.draw.registers = SHAPE_REGS_QUAD;
                } else {
                    u64 tagLow = (((u64)stream.count | 0x8000ULL) & 0xFFFFULL) | 0x7000000000000000ULL;
                    u64 tagHigh = ((u64)(primFog | SHAPE_SPRITE) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = tagLow | tagHigh;
                    hdr->body.draw.registers = SHAPE_REGS_SPRITE;
                }
            }
            __asm__("" :  : "r"(stream.count), "r"(primFog));

            qwc = (s32)(pkt - (u8 *)hdr) / 16;
            if (flags & SHAPE_DRAW_PATH3) {
                hdr->dma = qwc + 0x6FFFFFFF; /* DMA_TAG_END(qwc - 1): the tag itself does not count */
                EE_PROTO(int (*)(void), op_gif_dma_wait)();
                sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(hdr));
                op_gif_dma_wait();
                op_spr_free(SHAPE_SCRATCH_SIZE);
                return draw->packet;
            }

            if (flags & SHAPE_DRAW_MAIN_OT) {
                otIdx = draw->params.otIndex;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= SHAPE_MAIN_BUCKETS) {
                    otIdx = SHAPE_MAIN_BUCKETS - 1;
                }
                OP_OT_LINK_PACKET(g_OpOtBucketMain, hdr, otIdx, qwc);
                return pkt;
            } else {
                /* z of the last corner; behind a ShapeRestore it is the register number of ZBUF, which gives bucket 0 */
                otIdx = *(s32 *)(pkt - 8) / 0x3000;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= SHAPE_MODEL_BUCKETS) {
                    otIdx = SHAPE_MODEL_BUCKETS - 1;
                }
                OP_OT_LINK_PACKET(g_OpModelOrderingTable, hdr, otIdx, qwc);
                return pkt;
            }
        } else {
            if (flags & SHAPE_DRAW_PATH3) {
                op_spr_free(SHAPE_SCRATCH_SIZE);
            }
            return pkt;
        }
    }
}
