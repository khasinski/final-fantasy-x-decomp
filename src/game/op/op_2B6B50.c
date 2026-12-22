/* tu_331 0x2b6b50-0x2cec08: medium; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc wrappers (see w10.h). */
#include "common.h"
#include "ffx/disc_ptr.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "ffx/oef2.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/platform_cd.h"

extern s32 D_004F4140[];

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
        case 0x10:
        case 0x20:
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
        type = D_004F4140[type];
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
void op_md_tex0_change_limit(OmdH *a, u64 tex0, s32 c, s32 e)
{
    u16 lo = c;
    u16 hi = e;
    OmdPrimH *p;
    OmdPrimH *start;
    int tbp;
    int cbp;
    s16 d;
    s16 tmin;
    s16 cmin;
    u8 flag;
    u8 flag2;
    s32 k;
    s32 n;

    __asm__ volatile("andi %0,%2,0x3fff\n\tdsrl32 %1,%2,5\n\tandi %1,%1,0x3fff"
                     : "=&r"(tbp), "=&r"(cbp) : "r"(tex0));
    p = a->prim;
    start = p;
    cmin = 0x3FFF;
    tmin = 0x3FFF;
    while (1) {
        flag = (u8)p->ptype;
        switch (p->ptype) {
        case -1:
            goto done1; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (flag & 2) {
            d = p->tex0.halves[0] & 0x3FFF;
            d -= tbp;
            if (d < tmin) {
                tmin = d;
            }
            d = (p->tex0.words[1] >> 5) & 0x3FFF;
            d -= cbp;
            if (d < cmin) {
                cmin = d;
            }
        }
        k = D_004F4140[flag & 7];
        n = p->pc;
        p = (OmdPrimH *)(k * n + (u8 *)p);
        p++;
    }

done1:
    p = start;
    while (1) {
        flag2 = (u8)p->ptype;
        switch (p->ptype) {
        case -1:
            return;
        }
        if (flag2 & 2) {
            d = p->tex0.halves[0] & 0x3FFF;
            if (d >= lo && d <= hi) {
                d = d - tmin;
                if (d < 0) {
                    d = 0;
                }
                p->tex0.words[0] = (p->tex0.words[0] & 0xFFFFC000) | d;
                d = (p->tex0.words[1] >> 5) & 0x3FFF;
                d = d - cmin;
                if (d < 0) {
                    d = 0;
                }
                p->tex0.words[1] = (p->tex0.words[1] & 0xFFF8001F) | (d << 5);
            }
        }
        k = D_004F4140[flag2 & 7];
        n = p->pc;
        p = (OmdPrimH *)(k * n + (u8 *)p);
        p++;
    }
}

void op_md_tex0_change(OmdH *a, u64 b) {
    op_md_tex0_change_limit(a, b, 0, 0x4000);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void op_md_tex0_change_tbp_cbp(OmdH *a0, u16 a1, u16 a2) {
    u32 _a1 = a1;
    register u32 _a2 __asm__("$6") = a2; /* DEBT(REG): keep the extended palette base in a2 */
    register u64 t0 __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 t1 __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 res __asm__("$7"); /* DEBT(REG): stage TEX0 in a3 before moving it to a1 */
    t0 = _a1 & 0x3FFF;
    __asm__("" :  : "r"(_a1)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__("" :  : "r"(res)); /* DEBT(ORDER): finish packing before the tail call argument moves */
    op_md_tex0_change(a0, res);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void op_md_tex0_change_limit_tbp_cbp(OmdH *a0, u16 a1, u16 a2, u16 a3, u16 a4) {
    register u32 _a1 __asm__("$5") = a1; /* DEBT(REG): keep the extended texture base in a1 */
    register u32 _a2 __asm__("$6") = a2; /* DEBT(REG): keep the extended palette base in a2 */
    register u64 t0 __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 t1 __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 res __asm__("$9"); /* DEBT(REG): stage TEX0 in t1 before moving it to a1 */
    __asm__("" :  : "r"(_a2)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    t0 = _a1 & 0x3FFF;
    __asm__(""); /* DEBT(ORDER): mask the texture base before the palette base */
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__("" :  : "r"(res)); /* DEBT(ORDER): finish packing before the tail call argument moves */
    op_md_tex0_change_limit(a0, res, a3, a4);
}

void op_md_tex0_reset(void *p, u64 v)
{
    OmdPrimH *q = ((OmdH *)p)->prim;

    while (1) {
        register u8 flags __asm__("$4"); /* DEBT(REG): keep the type in a0 across the TEX0 stores */
        u32 hi;
        if (q->ptype == -1) {
            return;
        }
        flags = (u8)q->ptype;
        /* DEBT(FAKE): reproduce the in-loop split and stores. EE GCC hoists both halves in C. */
        __asm__ volatile("dsrl32 %0, %1, 0\n\tsw %1, 0x8(%2)\n\tsw %0, 0xC(%2)"
                         : "=&r"(hi) : "r"(v), "r"(q) : "memory");
        q = (OmdPrimH *)(D_004F4140[flags & 7] * q->pc + (u8 *)q) + 1;
    }
}

void op_md_tex0_remap(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    register u32 word __asm__("$2"); /* DEBT(REG): reuse v0 for both TEX0 loads and masked stores */
    u32 type;
    OmdPrimH *group;
    u32 s2 = arg2 << 5;
    u32 s4 = arg4 << 5;

    group = ((OmdH *)arg0)->prim;
    while (1) {
        if (group->ptype == -1) {
            return;
        }
        type = (u8)group->ptype & 7;
        if (type & 2) {
            word = group->tex0.words[0];
            if ((word & 0x3FFF) == arg1) {
                group->tex0.words[0] = (word & 0xFFFFC000) | arg3;
            }
            word = group->tex0.words[1];
            if ((word & 0x7FFE0) == s2) {
                group->tex0.words[1] = (word & 0xFFF8001F) | s4;
            }
        }
        group = (OmdPrimH *)((u8 *)group + D_004F4140[type] * group->pc) + 1;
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
    model->flag |= 8;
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

void op_ffxlight_to_omdlight(u8 *a0, u8 *a1, u32 *a2)
{
    float col[4] __attribute__((aligned(16)));
    u32 one;
    u32 t;
    u32 k;
    u32 res;

    Sg_LightGetDir(0, a1);
    Sg_LightGetDir(1, a1 + 0x10);
    Sg_LightGetDir(2, a1 + 0x20);
    MMI_SQ_ZERO(0x30, a1);
    one = 0x3F800000;
    VU0_LQC2(28, 0x0, a1);
    VU0_LQC2(29, 0x10, a1);
    VU0_LQC2(30, 0x20, a1);
    VU0_OP("vsub.xyzw $vf28, $vf0, $vf28");
    VU0_OP("vsub.xyzw $vf29, $vf0, $vf29");
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf30");
    VU0_OP("vmove.w $vf28, $vf0");
    VU0_OP("vmove.w $vf29, $vf0");
    VU0_OP("vmove.w $vf30, $vf0");
    VU0_SQC2(28, 0x0, a1);
    VU0_SQC2(29, 0x10, a1);
    VU0_SQC2(30, 0x20, a1);
    *(u32 *)(a1 + 0x0C) = one;
    *(u32 *)(a1 + 0x1C) = one;
    __asm__("");
    *(u32 *)(a1 + 0x2C) = one;
    Sg_LightGetColor(0, a0);
    Sg_LightGetColor(1, a0 + 0x10);
    Sg_LightGetColor(2, a0 + 0x20);
    MMI_SQ_ZERO(0x30, a0);
    Sg_LightGetColor(3, col);
    __asm__("" : : "r"(0x70003F00));
    t = 0xFFFFFFFF;
    MMI_OP2Z("pextlb", t, t);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(30, t);
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    k = 0x43800000;
    VU0_QMTC2_NI(29, k);
    VU0_LQC2(31, 0, col);
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vmini.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(t, 31);
    MMI_OP2Z("ppach", t, t);
    MMI_OP2Z("ppacb", res, t);
    *a2 = res;
}

/* ambient light colour packed to RGBA8 */
u32 op_ffxambient_to_omdambient(void)
{
    float col[4] __attribute__((aligned(16)));
    u32 t;
    u32 k;
    u32 res;

    Sg_LightGetColor(3, col);
    __asm__("" : : "r"(0x70003F00)); /* DEBT(FAKE): the original loads the scratchpad base here and never uses it */
    t = 0xFFFFFFFF;
    MMI_OP2Z("pextlb", t, t);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(30, t);
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    k = 0x43800000;
    VU0_QMTC2_NI(29, k);
    VU0_LQC2(31, 0, col);
    VU0_OP("vsub.w $vf31, $vf0, $vf0");
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vmini.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(t, 31);
    MMI_OP2Z("ppach", t, t);
    MMI_OP2Z("ppacb", res, t);
    return res;
}

void *op_oef2_entry_link(W10PackedResource *resource, int index)
{
    uptr entryAddress;
    u32 value;

    entryAddress = resource->entries;
    if (entryAddress > 0xFFFFF)
    {
        entryAddress += index * sizeof(W10PackedResourceEntry);
        /* DEBT(CAST): packed resources store target addresses as 32-bit words. */
        value = DISC_PTR(W10PackedResourceEntry, entryAddress)->value;
        if (value == DISC_ADDR(resource))
        {
            value = 0;
        }
        return DISC_PTR(void, value);
    }

    entryAddress += index * sizeof(W10PackedResourceEntry);
    /* DEBT(CAST): unresolved table and target words are relative to this resource. */
    entryAddress += (uptr)resource;
    value = ((W10PackedResourceEntry *)entryAddress)->value;
    if (value == 0)
    {
        return 0;
    }
    return (void *)((s32)value + (sptr)resource);
}

INCLUDE_HASM("game/op/op_2B6B50", op_md_spr_init);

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
double _b7590_cos(double) __asm__("func_002E8278");
double _b7590_sin(double) __asm__("func_002E7B28");
void sceVu0RotTransPers(void *, void *, void *, int);
void _b7590_op_packet_add_ot_after_ppp(void *, int, int, int) __asm__("op_packet_add_ot_after_ppp");
void _b7590_sceVu0InversMatrix(volatile u_long128 *dst, const volatile u_long128 *src) __asm__("sceVu0InversMatrix"); /* DEBT(FAKE): qualifiers only steer the call site */

#define B7590_RAD(a) ((a) * 3.1415920257568359375f * 0.00048828125f)

typedef struct {
    u64 dma0;
    u64 dma1;
    u64 gif0;
    u64 gif1;
} B7590PktHdr;

void opu_md_etc_draw(void *model, void *matrix, void *local, void *transform, void *packet)
{
    u8 pad[0x80]; /* DEBT(FAKE): unused 0x80 bytes of frame below the request block */
    OpMdDrawBlock block;
    float *m;
    u8 *q;
    u_long128 *src;
    int i;
    float r;
    /* m is deliberately reused for the matrix and then the packet, as the original does (one register, $s2) */
    float *v0 = g_OpMdEtcLightVec0;
    float *v1 = g_OpMdEtcLightVec1;
    float *v3;
    float *v2;

    v2 = g_OpMdEtcLightVec2;
    v3 = g_OpMdEtcLightVec3;
    m = g_OpMdEtcLightPositions;

    v0[0] = _b7590_cos(B7590_RAD(g_OpMdEtcLightAngle0)) * 40.0;
    v0[1] = 0.0f;
    v0[2] = _b7590_sin(B7590_RAD(g_OpMdEtcLightAngle0)) * 40.0;
    v1[0] = 0.0f;
    v1[1] = _b7590_cos(B7590_RAD(g_OpMdEtcLightAngle1)) * 40.0;
    v1[2] = _b7590_sin(B7590_RAD(g_OpMdEtcLightAngle1)) * 40.0;
    v2[0] = _b7590_cos(B7590_RAD(g_OpMdEtcLightAngle2)) * 0.0;
    v2[1] = _b7590_cos(B7590_RAD(g_OpMdEtcLightAngle2)) * 40.0;
    r = _b7590_sin(B7590_RAD(g_OpMdEtcLightAngle2)) * 40.0;
    v2[2] = r;
    v3[0] = _b7590_cos(B7590_RAD(g_OpMdEtcLightAngle3)) * 50.0;
    v3[1] = _b7590_sin(B7590_RAD(g_OpMdEtcLightAngle3)) * 80.0;
    r = _b7590_sin(B7590_RAD(g_OpMdEtcLightAngle3)) * 80.0;
    v3[2] = r;

    m[0] = -v0[0];
    m[1] = -v0[1];
    m[2] = -v0[2];
    m[3] = 1.0f;
    m[4] = -v1[0];
    m[5] = -v1[1];
    m[6] = -v1[2];
    m[7] = 1.0f;
    m[8] = -v2[0];
    m[9] = -v2[1];
    m[10] = -v2[2];
    m[11] = 1.0f;
    m[12] = -v3[0];
    m[13] = -v3[1];
    m[14] = -v3[2];
    m[15] = 1.0f;
    m = (float *)g_OpMdEtcPacket;
    {
        B7590PktHdr *hdr = (B7590PktHdr *)m;
        hdr->gif0 = 0x3003400000008004ULL;
        hdr->gif1 = 0x441;
    }
    q = (u8 *)m + 0x20;
    sceVu0RotTransPers((u8 *)m + 0x30, transform, v0, 0);
    sceVu0RotTransPers((u8 *)m + 0x60, transform, v1, 0);
    sceVu0RotTransPers((u8 *)m + 0x90, transform, v2, 0);
    sceVu0RotTransPers((u8 *)m + 0xC0, transform, v3, 0);
    src = g_OpMdEtcLightMarkerColors;
    for (i = 3; i >= 0; i--) {
        *(u_long128 *)(q + 0x20) = *(u_long128 *)(q + 0x10);
        __asm__(""); /* DEBT(ORDER): keeps the copy ahead of the loads */
        *(s32 *)(q + 0x10) -= 0x100;
        *(s32 *)(q + 0x14) -= 0x80;
        *(s32 *)(q + 0x20) += 0x100;
        *(s32 *)(q + 0x24) += 0x80;
        *(u_long128 *)q = *src++;
        q += 0x30;
    }
    _b7590_op_packet_add_ot_after_ppp((u8 *)m, (q - (u8 *)m) / 16, 0, 0);
    _b7590_sceVu0InversMatrix((u_long128 *)local, (const u_long128 *)local);
    block.request.flags = 0x41C;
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
    req.flags = 0x41C;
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

u8 *op1_md_draw(OmdH *a, OpMdDrawReq *req)
{
    u32 flags;

    MIPS_STORE_RA(&g_Op1MdDrawSavedRa);
    flags = (u32)req->flags;
    if (flags & 0x2000) {
        return op_md_path3_clip(a, req);
    } else if (flags & 4) {
        if (flags & 0x300) {
            return op_md_path3_fog(a, req);
        } else {
            return op_md_path3(a, req);
        }
    } else if (flags & 0x80) {
        if (flags & 0x300) {
            return op_md_prim_ot_fog(a, req);
        } else {
            return op_md_prim_ot(a, req);
        }
    } else {
        if (flags & 0x300) {
            return op_md_one8_fog(a, req);
        } else {
            return op_md_one8(a, req);
        }
    }
}


u8 *op1_mdc_draw(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4)
{
    u8 m0[0x40];
    u8 m40[0x40];
    u8 m80[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *saved_20;
    void *saved_2C;
    MdcModelEntry *e;
    int i;
    u8 *ret;

    saved_20 = req->matrix;
    req->matrix = m40;
    req->localMatrix = m80;
    if (m3 == 0) {
        m3 = g_OpCameraMatrix;
    }
    if (m4 == 0) {
        m4 = g_OpScreenMatrix;
    }
    op_mul_m(m0, m4, m3);
    e = mdc->entries;
    i = mdc->count;
    ret = req->packet;
    for (; i > 0; i--, e++) {
        op_mul_m(m80, m2, e->mat);
        op_mul_m(m40, m0, m80);
        op_md_chara_path3(mdcModel(e), req);
    }
    req->matrix = saved_20;
    req->localMatrix = saved_2C;
    return ret;
}

sptr op1_mdc_ref_nolight(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4, const Oef2Texture *envTex, float f, void *m6)
{
    u8 m0[0x40];
    u8 m40[0x40];
    u8 m80[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *saved_20;
    void *saved_2C;
    MdcModelEntry *e;
    int i;

    saved_20 = req->matrix;
    req->matrix = m40;
    req->localMatrix = m80;
    if (m3 == 0) {
        m3 = g_OpCameraMatrix;
    }
    if (m4 == 0) {
        m4 = g_OpScreenMatrix;
    }
    op_mul_m(m0, m4, m3);
    e = mdc->entries;
    for (i = mdc->count; i > 0; i--, e++) {
        op_mul_m(m80, m2, e->mat);
        op_mul_m(m40, m0, m80);
        op_mul_m(m80, m6, e->mat);
        op_md_ref_nolight(mdcModel(e), req, envTex, f);
    }
    req->matrix = saved_20;
    req->localMatrix = saved_2C;
    return (sptr)req->packet;
}

int op_mdc_triangle_count(MdcHdr *mdc)
{
    int n = mdc->count;
    int i = 0;
    MdcModelEntry *e = mdc->entries;
    register int total __asm__("$6") = 0; /* DEBT(REG): accumulate triangle counts in a2 */

    if (n != 0) {
        int count = n;
        int triangleType = MDC_TRIANGLE_GROUP;
        int stride = sizeof(MdcTriangle);

        do {
            MdcTriangleGroup *p = mdcTriangleGroups(mdcModel(e));
            register int tag __asm__("$3"); /* DEBT(REG): test the primitive type through v1 */

            e++;
            tag = p->type;
            if (tag == triangleType) {
                int next_i = i + 1;

                do {
                    int k = p->count;

                    total += k;
                    n = k * stride;
                    p = (MdcTriangleGroup *)((u8 *)p + n);
                    p++;
                } while (p->type == triangleType);
                i = next_i;
            } else {
                tag = i + 1;
                __asm__("" :  : "r"(tag)); /* DEBT(ORDER): finish the index increment on the skipped group path */
                i = tag;
            }
        } while (i < count);
    }
    return total;
}

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
/* INLINE_ASM: Load 4x4 matrix m into $vf28-$vf31 and update min/max ($vf16/$vf17) across k vertices at v.
 * Evidence (docs/ASM_POLICY.md §6 rule 2): COP2 macro-mode instructions, .set noreorder with trapping
 * `addi %1, %1, -1` in the `blez` delay slot, and explicit alignment nop after the loop.
 * Consumes: m (float[4][4]), v (Vec4 *, advanced in place), k (int, decremented in place).
 * Produces: updated $vf16 (min xyz) and $vf17 (max xyz). */
#define OP_MD_BBOX_TRANSFORM_VERTS(m, v, k) \
    __asm__ volatile( \
        ".set noreorder\n\t" \
        "lqc2 $vf28, 0x0(%2)\n\t" \
        "lqc2 $vf29, 0x10(%2)\n\t" \
        "lqc2 $vf30, 0x20(%2)\n\t" \
        "lqc2 $vf31, 0x30(%2)\n" \
        "1:\n\t" \
        "blez %1, 2f\n\t" \
        "addi %1, %1, -1\n\t" \
        "lqc2 $vf24, 0(%0)\n\t" \
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t" \
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t" \
        "vmaddaz.xyzw ACC, $vf30, $vf24z\n\t" \
        "vmaddw.xyzw $vf24, $vf31, $vf0w\n\t" \
        "vmini.xyz $vf16, $vf16, $vf24\n\t" \
        "vmax.xyz $vf17, $vf17, $vf24\n\t" \
        "b 1b\n\t" \
        "addiu %0, %0, 0x10\n\t" \
        "nop\n" \
        "2:\n\t" \
        ".set reorder" \
        : "+r"(v), "+r"(k) \
        : "r"(m) \
        : "memory")

void op_md_list_bounds(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    int n;
    MdcModelEntry *part;

    min[2] = 16777216.0f;
    min[1] = 16777216.0f;
    min[0] = 16777216.0f;
    max[2] = -16777216.0f;
    max[1] = -16777216.0f;
    max[0] = -16777216.0f;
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
extern void op_md_white_vectors(void *, void *, void *);
extern void op_md_vertex_point4_s16(void *, void *, void *);
extern void op_md_vertex_point4_float(void *, void *, void *);
extern void op_unit_m(void *);
extern int op_gif_dma_wait(void); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */
extern OpMdDrawReq *op_md_spr_init(OmdH *omd, OpMdDrawReq *req, void *spr);
extern void op_md_ref_uv_make(void *omd, void *req, void *spr, void *envBuf, int param, int w, int h);
void op_md_normal_light4_plus_ffx(void *omd, void *req, void *spr);
void op_md_vertex_point4_plus_ffx_fog(void *omd, void *req, void *spr);
void func_002EA328(int code);

/* DEBT(ORDER): scalar pointers keep the texture and UV reads ahead of
 * packet stores on EE GCC. Direct union reads change the schedule. */
static inline u16 opTextureBase(const u16 *base) { return *base; }
static inline u32 opUvOffset(const s32 *offset) { return *offset; }

/* DEBT(CAST): direct union loads change the scheduling of TEX0 and the DMA tag. */
#define MODEL_TEX0_WORDS(prim) ((const u32 *)((const u8 *)(prim) + offsetof(OmdPrimH, tex0)))

/* The draw request overrides both ALPHA bytes together. */
#define MODEL_ALPHA(req) (((const u8 *)&(req)->drawId)[0])
#define MODEL_ALPHA_FIX(req) (((const u8 *)&(req)->drawId)[1])

/* The model renderers build their DMA chain at scratchpad offset 0x100.
 * Four-register draws omit TEST. The extra texture pass replaces the
 * last two entries with primitive data and a second TEX0. */
typedef struct {
    u8 reserved[0x100];
    u64 dma[2];
    u64 gif[2];
    struct {
        u32 words[2];
        u64 reg;
    } tex0;
    struct {
        u32 alpha, fix;
        u64 reg;
    } blend;
} ModelDrawScratch;

/* Separate packed and split TEX0 views keep the word loads independent
 * of the doubleword writes in the environment mapping pass. */
typedef struct {
    u8 reserved[0x120];
    GsAdPacket tex0;
} ModelPackedTex;

typedef struct {
    ModelDrawScratch head;
    u_long128 test, zbuf;
    GsAdPacket clamp;
} ModelFullDraw;

typedef struct {
    ModelDrawScratch head;
    u_long128 zbuf;
    GsAdPacket clamp;
} ModelCompactDraw;

typedef struct {
    ModelDrawScratch head;
    u8 reserved[0x10];
    GsAdPacket primitive, tex0;
} ModelExtraDraw;

#define MODEL_DRAW(spr) ((ModelDrawScratch *)(spr))
#define MODEL_FULL(spr) ((ModelFullDraw *)(spr))
#define MODEL_COMPACT(spr) ((ModelCompactDraw *)(spr))
#define MODEL_EXTRA(spr) ((ModelExtraDraw *)(spr))

typedef struct {
    u64 control, registers;
} ModelGifTag;

typedef union {
    float values[16];
    u_long128 row[4];
} ModelScratchMatrix;

/* Shared with the OP_MD_DRAW VU blocks. The counters occupy a single
 * quadword cleared before dispatch. The following GIF tag is read with lq. */
typedef struct {
    u8 reserved[0x180];
    u8 *orderingTable;
    u8 pad184[0x5C];
    s32 triangles, quads;
    u8 pad1E8[8];
    ModelGifTag primitiveTag;
    ModelScratchMatrix clipMatrix;
    ModelScratchMatrix modelMatrix;
    ModelGifTag clipTag;
    ModelGifTag *activeTag;
    u8 pad294[0x2C];
    u16 packetBytes, packetQwords;
    u8 pad2C4[0x0C];
    /* The one8 path clears the three pointers together with sq. */
    u8 *dmaStart;
    u8 *primitiveStart;
    u8 *bucket;
    u8 pad2DC[4];
    ModelGifTag adTag;
    u8 pad2F0[0x10];
    /* Only the first five quadwords of the request are copied. The VU
     * loops reuse the tail for normalized color, UV scroll and specular. */
    union {
        OpMdDrawReq request;
        struct {
            u8 requestPrefix[0x50];
            Vec4 color;
            s32 uvScroll[4];
            Vec4 specular;
        } shading;
    } state;
    u8 pad380[0x10];
    u8 *normals; /* the clipping path uses this slot for screen coordinates */
    u8 *vertices;
    u8 *clip;
    u8 *fog;
    u8 pad3A0[0x30];
    /* VU0 draw loops borrow the full 128-bit EE registers in reverse slot order. */
    u_long128 savedS2, savedS1, savedS0;
} ModelRenderScratch;

/* The draw macros use consecutive quadword displacements from each base. */
typedef char ModelRenderSlotCheck[
    (offsetof(ModelRenderScratch, state.shading.uvScroll) == offsetof(ModelRenderScratch, state.shading.color) + 16 &&
     offsetof(ModelRenderScratch, state.shading.specular) == offsetof(ModelRenderScratch, state.shading.color) + 32 &&
     offsetof(ModelRenderScratch, savedS1) == offsetof(ModelRenderScratch, savedS2) + 16 &&
     offsetof(ModelRenderScratch, savedS0) == offsetof(ModelRenderScratch, savedS2) + 32) ? 1 : -1];

/* Extended flat triangles omit the three vertex color words. */
typedef struct {
    u16 v[3], pad;
    u32 uv[3];
    u16 n[3], pad1A;
} OmdFlatTriangle;

typedef struct {
    OmdG3 face;
    u8 reserved14[12];
} OmdTriangle20;

#include "op_md_vu0.h"

#define MODEL_RENDER(spr) ((ModelRenderScratch *)(spr))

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
        OP_MD_UNPACK_COLOR(col); \
    } \
    OP_MD_STORE_COLOR(spr2); \
    { \
        register u32 *specPtr __asm__("$7") = &(reqBuf)->specular; /* DEBT(REG): unpack the specular word through the original argument register. */ \
        OP_MD_UNPACK_SPECULAR(specPtr, spr2); \
    }

#define OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, texTab, reqBuf) \
    { \
        register u32 scrollU __asm__("$9") = opUvOffset(&(reqBuf)->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */ \
        register u32 scrollV __asm__("$8") = opUvOffset(&(reqBuf)->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */ \
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV); \
    }

#define OP_MD_ADD_STAT_S8(field, cnt) \
    { \
        register OpDrawStats *st __asm__("$8") = &g_OpDrawStats; /* DEBT(REG): retain the counter base in $8 during primitive setup. */ \
        s32 c = st->field; \
        st->field = c + (cnt); \
    }

#define OP_MD_KEEP_PTBYTE(v) __asm__ volatile("" : "+r"(v)) /* DEBT(ORDER): keep sll in b next_prim delay slot */

/* Types 0x10, 0x20 and 0x22 skip two quadwords before the records.
 * Only the 0x22 path reads the extra TEX0 and primitive data here. */
typedef struct {
    OmdPrimH header;
    u64 tex0;
    u64 primitive;
} OmdExtendedGroup;

u8 *op_md_prim_ot(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): 0x0..0x1F($sp) — preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* 0x20..0x9F($sp) */
    u32 savedPacket; /* 0xA0($sp) — used by OP_MD_DRAW_OT_QUAD_TEX* */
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
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register uptr p34 __asm__("$2") = (uptr)reqBuf->packet;
        uptr mask = EE_ADDRESS_MASK & ~(uptr)0x3F;
        void *points = reqBuf->geometry.tables.points;
        p34 = (p34 + 0x3F) & mask;
        reqBuf->packet = (u8 *)p34;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        s32 vc = omd->vc;
        u8 *vb = reqBuf->workBuffer;
        register u8 *nb __asm__("$4") = vb + (vc << 4);
        u32 flags;
        u8 *nbOut;
        u8 *vbOut;
        s32 primOfs;
        register u32 blendVal __asm__("$5");
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__(""); /* DEBT(ORDER): store 0x394/0x390 before loading flags */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            {
                u32 omd0 = omd->flag;
                if ((flags | omd0) & 0x400) {
                    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqPtr, spr2);
                } else {
                    OP_MD_TRANSFORM_VERTS_ONE8(omd, reqPtr, spr2);
                }
            }
            if (omd->nc != 0) {
                u32 f20 = flags & 0x20;
                if (f20 == 0) {
                    u8 *nbDst = MODEL_RENDER(spr)->normals;
                    op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                    OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                    {
                        register s32 ncnt __asm__("$24") = omd->nc;
                        u8 *nsrc = reqBuf->geometry.tables.normals;
                        if (ncnt > 0) {
                            nbOut = MODEL_RENDER(spr)->normals;
                            vbOut = MODEL_RENDER(spr)->vertices;
                            primOfs = omd->pa;
                            blendVal = reqBuf->drawId;
                            do {
                                OP_MD_LIGHT_NORMAL_S16(nsrc, nbDst);
                                nbDst += 0x10;
                                nsrc += 6;
                                ncnt--;
                            } while (ncnt > 0);
                            goto gs_setup; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                    }
                }
            }
            nbOut = MODEL_RENDER(spr)->normals;
            vbOut = MODEL_RENDER(spr)->vertices;
            primOfs = omd->pa;
            blendVal = reqBuf->drawId;
            goto gs_setup; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            op_md_vertex_point4_s16(omd, reqBuf, spr);
        }

        nbOut = MODEL_RENDER(spr)->normals;
        vbOut = MODEL_RENDER(spr)->vertices;
        primOfs = omd->pa;
        blendVal = reqBuf->drawId;

    gs_setup:
        {
            GsEnvPacket *env0;
            GsEnvPacket *env1;
            u64 g0 = 0x5000000000008001ULL;
            u64 e5 = 0xEEEEEULL;
            u64 c6 = 6ULL;

            __asm__("" : "+r"(e5), "+r"(c6), "+r"(primOfs) : "r"(g0)); /* DEBT(ORDER): build 3 constants before moves */
            vtxBuf = vbOut;
            normBuf = nbOut;
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            env0 = &g_GsEnvInitPacket;
            env1 = &g_OpMdGsEnvPacket;
            __asm__("" : "+r"(vtxBuf), "+r"(prim), "+r"(env0) : "r"(env1), "r"(normBuf)); /* DEBT(ORDER): moves/addu before env0/env1 lo */
            MODEL_DRAW(spr)->gif[0] = g0;
            MODEL_DRAW(spr)->gif[1] = e5;
            MODEL_DRAW(spr)->tex0.reg = c6;

            if (blendVal != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
            if (omd->flag & 4) {
                MODEL_FULL(spr)->clamp.data = 0ULL;
            } else {
                MODEL_FULL(spr)->clamp.data = 5ULL;
            }
            {
                u64 c8 = 8ULL;
                ModelClipData *clipTab = &g_OpClipBounds;
                MODEL_FULL(spr)->clamp.reg = c8;
                OP_MD_LOAD_CLIP_BOUNDS(clipTab);
                MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
            }
        }
    }

    {
        u32 ptByte = (u8)prim->ptype;
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
            case OMD_G3:
            case OMD_G3L:
                {
                    u64 dmaTag = 0x20000009ULL;
                    u64 tag0 = 0x8025C00000008001ULL;
                    u64 reglist;
                    MODEL_DRAW(spr)->dma[0] = dmaTag;
                    reglist = 0x414141EEULL;
                    MODEL_RENDER(spr)->primitiveTag.control = tag0;
                    MODEL_RENDER(spr)->primitiveTag.registers = reglist;
                }
                {
                    OpDrawStats *st = &g_OpDrawStats;
                    s32 c = st->submittedTriangles;
                    s32 litVal = OMD_G3L;
                    s32 pt;
                    count = prim->pc;
                    st->submittedTriangles = c + count;
                    pt = prim->ptype;
                    prim++;
                    if (pt == litVal) {
                        goto lit_tri_untex; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                }
                OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
                __asm__("" : : "m"(g_OpScratchStackIdx)); /* DEBT(ORDER): Weight the scratch index over the draw counters so its address stays in fp. */
                ptByte = (u8)prim->ptype;
                goto tail_0; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_GT3:
        case OMD_GT3L:
            MODEL_DRAW(spr)->dma[0] = 0x2000000DULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xC02DC00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                OpDrawStats *st = &g_OpDrawStats;
                st->submittedTriangles += count;
            }
            {
                s32 pt = prim->ptype;
                prim++;
                if (pt == OMD_GT3L) {
                    goto lit_tri_tex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_G4:
        case OMD_G4L:
            MODEL_DRAW(spr)->dma[0] = 0x2000000BULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xA026400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141EEULL;
            count = prim->pc;
            g_OpDrawStats.submittedQuads += count;
            {
                s32 pt = prim->ptype;
                prim++;
                if (pt == OMD_G4L) {
                    goto lit_quad_untex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4; /* DEBT(GOTO): preserve ee-gcc CFG */

        case OMD_GT4:
        case OMD_GT4L:
            MODEL_DRAW(spr)->dma[0] = 0x20000010ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xF02E400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                register s32 c __asm__("$3") = g_OpDrawStats.submittedQuads; /* DEBT(REG): keep the submitted count in $3 across the adjacent packet operations. */
                u32 *savePtr = &savedPacket;
                u32 packetWord;
                s32 pt;
                s32 litVal;
                __asm__("" : "+r"(savePtr)); /* DEBT(ORDER): compute &savedPacket before addu */
                g_OpDrawStats.submittedQuads = c + count;
                packetWord = modelPacketWord(spr2);
                *savePtr = packetWord;
                pt = prim->ptype;
                __asm__(""); /* DEBT(ORDER): lb pt before li 7 */
                litVal = OMD_GT4L;
                prim++;
                if (pt == litVal) {
                    goto lit_quad_tex; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }
            OP_MD_DRAW_OT_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6; /* DEBT(GOTO): preserve ee-gcc CFG */

        tail_0:
            if (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                goto tail_0; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        lit_tri_untex:
            OP_MD_DRAW_OT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        tail_2:
            if (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                goto tail_2; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        lit_tri_tex:
            OP_MD_DRAW_OT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        tail_4:
            if (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                goto tail_4; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        lit_quad_untex:
            OP_MD_DRAW_OT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        tail_6:
            if (*(volatile u32 *)0x1000D000 & 0x100) { /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
                goto tail_6; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        lit_quad_tex:
            OP_MD_DRAW_OT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim; /* DEBT(GOTO): preserve ee-gcc CFG */

        default:
            break;
        }
    }

    {
        s32 s1e0 = MODEL_RENDER(spr)->triangles;
        OpDrawStats *st = &g_OpDrawStats;
        s32 c4 = st->drawnTriangles;
        s32 idx = g_OpScratchStackIdx;
        c4 += s1e0;
        {
            s32 c3 = st->drawnQuads;
            st->drawnTriangles = c4;
            idx--;
            {
                s32 s1e4 = MODEL_RENDER(spr)->quads;
                g_OpScratchStackIdx = idx;
                c3 += s1e4;
                st->drawnQuads = c3;
            }
        }
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *op_md_prim_ot_fog(OmdH *omd, OpMdDrawReq *reqArg)
{
    volatile u32 savedPacket; /* volatile: 0x0($sp) slot read/written directly by OP_MD_DRAW_OT_FOG_QUAD_TEX asm */
    u8 *reqPtr = (u8 *)reqArg;
    register u8 *spr2 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    register u8 *vtxBuf __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    u8 *fogBuf;
    s32 count;
    OmdPrimH *prim;
    int spIdx;
    u8 *vbTmp;
    u8 *fbTmp;
    register sptr ptShift __asm__("$2"); /* DEBT(REG): hold aligned packet / submitted count in $2. */
    register sptr r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register void *r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */


    if (op_md_packet_size_check(omd, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */

    spIdx = g_OpScratchStackIdx;
    {
        r5 = g_OpScratchStack.cursor;
        spr = ((u8 **)r5)[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        r3 = (sptr)(spr + 0x2800);
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2) : "r"(reqBuf)); /* DEBT(ORDER): addiu $v1 before move $s3, keep $a1 live */
        ((u8 **)r5)[spIdx] = (u8 *)r3;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(ORDER): keep reqBuf in $s6 for 0x34/0x38 accesses */
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        uptr mask = EE_ADDRESS_MASK & ~(uptr)0x3F;
        void *points = reqBuf->geometry.tables.points;
        ptShift = (sptr)reqBuf->packet;
        ptShift = ((uptr)ptShift + 0x3F) & mask;
        reqBuf->packet = (u8 *)ptShift;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *fogTab = g_OpFogParam;
        s32 vc;
        register u8 *fb __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
        MODEL_RENDER(spr)->vertices = vb;
        vc = omd->vc;
        fb = vb + (vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        vbTmp = vb;
        fbTmp = fb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
    }

    {
        GsEnvPacket *env0 = &g_GsEnvInitPacket;
        GsEnvPacket *env1 = &g_OpMdGsEnvPacket;

        MODEL_DRAW(spr)->gif[0] = 0x5000000000008001ULL;
        MODEL_DRAW(spr)->gif[1] = 0xEEEEEULL;
        MODEL_DRAW(spr)->tex0.reg = 6ULL;
        {
            s32 primOfs = omd->pa;
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            vtxBuf = vbTmp;
            fogBuf = fbTmp;
            if ((s16)reqBuf->drawId != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        if (omd->flag & 4) {
            MODEL_FULL(spr)->clamp.data = 0ULL;
        } else {
            MODEL_FULL(spr)->clamp.data = 5ULL;
        }
        {
            u64 c8 = 8ULL;
            MODEL_FULL(spr)->clamp.reg = c8;
        }
    }

    {
        ModelClipData *clipTab = &g_OpClipBounds;
        OP_MD_LOAD_CLIP_BOUNDS(clipTab);
    }
    MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
    {
        u32 ptByte = (u8)prim->ptype;
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
        case OMD_G3:
            break;
        case OMD_GT3:
            goto case_2; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        case OMD_G4:
            goto case_4; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        case OMD_GT4:
            goto case_6; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        default:
            goto done_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
            MODEL_DRAW(spr)->dma[0] = 0x20000009ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0x8035C00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x414141EEULL;
            count = prim->pc;
            {
                r5 = &g_OpDrawStats;
                ptShift = ((OpDrawStats *)r5)->submittedTriangles;
                ((OpDrawStats *)r5)->submittedTriangles = ptShift + count;
            }
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_0; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case_2:
            MODEL_DRAW(spr)->dma[0] = 0x2000000DULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xC03DC00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                OpDrawStats *st = &g_OpDrawStats;
                ptShift = st->submittedTriangles;
                st->submittedTriangles = ptShift + count;
            }
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case_4:
            MODEL_DRAW(spr)->dma[0] = 0x2000000BULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xA036400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141EEULL;
            count = prim->pc;
            ptShift = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = ptShift + count;
            OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        case_6:
            MODEL_DRAW(spr)->dma[0] = 0x20000010ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xF03E400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = g_OpTexSizeTable;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                r3 = g_OpDrawStats.submittedQuads;
                g_OpDrawStats.submittedQuads = r3 + count;
            }
            {
                u32 packetWord = modelPacketWord(spr2);
                savedPacket = packetWord;
                __asm__(""); /* DEBT(ORDER): sw $v0, 0($sp) before addiu prim */
            }
            prim++;
            OP_MD_DRAW_OT_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        tail_0:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100); /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        tail_2:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100); /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        tail_4:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100); /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        tail_6:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100); /* volatile: DMA D8_CHCR (fromSPR) (HW MMIO) */
            OP_MD_RESTORE_S012(spr2);
            OP_MD_KEEP_PTBYTE(ptByte);
            goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

        done_prim:;
    }
    {
        s32 s1e0 = MODEL_RENDER(spr)->triangles;
        g_OpDrawStats.drawnTriangles += s1e0;
    }
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    {
        s32 idx = g_OpScratchStackIdx;
        g_OpScratchStackIdx = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

u8 *op_md_path3(OmdH *model, OpMdDrawReq *req)
{
    u32 stackPad[8]; /* DEBT(PADDING): 0x0..0x1F($sp) — preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* 0x20..0x9F($sp) */
    volatile u_long128 savedT9; /* volatile: 0xA0..0xAF($sp) slot spilled/restored directly by inline asm across func_002B37A0 */
    register uptr vcnt __asm__("$16"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *nbS1;
    OmdH *omd;
    register sptr ncnt __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 count;
    OmdPrimH *prim;
    register u8 *spr2 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *vtxBuf;
    register u8 *spr __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *normBuf __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    int spIdx;
    register s32 tmp2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */

    (void)stackPad;
    __asm__("" : "=r"(reqBuf), "=r"(omd) : "0"(req), "1"(model)); /* DEBT(ORDER): keep prologue saves and jal 2b73d8 arg reloads */
    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        spTab[spIdx] = spr + 0x1800;
    }
    reqBuf = op_md_spr_init(omd, reqBuf, spr);
    MMI_SQ_ZERO(0x1E0, spr2);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        u8 *vb = reqBuf->workBuffer;
        u8 *nb;
        u32 flags;
        register u8 *nbOut __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *vbOut;
        tmp2 = omd->vc;
        vcnt = (u16)omd->vc;
        nb = vb + (tmp2 << 4);
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__("" :  : "r"(nb)); /* DEBT(ORDER): keep buffer stores before flag check */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            {
                u32 omd0 = omd->flag;
                if ((flags | omd0) & 0x400) {
                    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
                } else {
                    OP_MD_TRANSFORM_VERTS_ONE8(omd, reqBuf, spr2);
                }
            }
            if (omd->nc != 0) {
                u32 f20 = flags & 0x20;
                if (f20 == 0) {
                    vcnt = (uptr)mtxBuf;
                    nbS1 = MODEL_RENDER(spr)->normals;
                    op_matrix_light4_vector((u8 *)vcnt, reqBuf->lightPositions, reqBuf->localMatrix);
                    OP_MD_LOAD_LIGHT_MATRICES((u8 *)vcnt, reqBuf);
                    {
                        u8 *nsrc = reqBuf->geometry.tables.normals;
                        ncnt = omd->nc;
                        if (ncnt > 0) {
                            nbOut = MODEL_RENDER(spr)->normals;
                            vbOut = MODEL_RENDER(spr)->vertices;
                            tmp2 = omd->pa;
                            do {
                                OP_MD_LIGHT_NORMAL_S16(nsrc, nbS1);
                                nbS1 += 0x10;
                                nsrc += 6;
                                ncnt--;
                            } while (ncnt > 0);
                            __asm__("" : "+r"(tmp2)); /* DEBT(ORDER): lw nbOut before lui $t2 and lw vbOut */
                            prim = (OmdPrimH *)((u8 *)omd + tmp2);
                            goto after_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                        }
                    }
                } else {
                    op_md_white_vectors(omd, reqBuf, spr);
                }
            }
        } else {
            u32 omd0 = omd->flag;
            u8 *vbT7 = vb;
            u32 chk400 = (flags | omd0) & 0x400;
            nbS1 = nb;
            if (chk400 == 0) {
                goto call_14d8; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
            {
                u32 chk8 = omd0 & 8;
                if (chk8 == 0) {
                    goto call_17f0; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
                OP_MD_SKIN_TRANSFORM_AND_LIGHT(reqBuf, omd, vcnt, nbS1, vbT7);
                __asm__("" : "+r"(nbS1)); /* DEBT(ORDER): prevent gcse copy-prop of nb across skin asm */
                nbOut = nbS1;
                vbOut = vb;
                __asm__(""); /* DEBT(ORDER): move a0 second */
                tmp2 = omd->pa;
                prim = (OmdPrimH *)((u8 *)omd + tmp2);
                goto after_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            call_17f0:
                op_md_vertex_point4_float(omd, reqBuf, spr);
                goto load_clip; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        call_14d8:
            op_md_vertex_point4_s16(omd, reqBuf, spr);
        }

    load_clip:
        nbOut = MODEL_RENDER(spr)->normals;
        vbOut = MODEL_RENDER(spr)->vertices;
        __asm__("" : "+r"(omd) : "r"(nbOut)); /* DEBT(ORDER): lw nbOut before lui $t2 and lw vbOut */
        tmp2 = omd->pa;
        prim = (OmdPrimH *)((u8 *)omd + tmp2);

    after_prim:
        vtxBuf = vbOut;
        normBuf = nbOut;
        OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    }

    {
        register u64 reglist8 __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
        register OpDrawStats *st __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            u64 tag0Local = 0x6025C00000008001ULL;
            reglist8 = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0Local;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        {
            s32 litVal;
            s32 c;
            s32 pt;
            count = prim->pc;
            st = &g_OpDrawStats;
            litVal = OMD_G3L;
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_tri_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
    case OMD_GT3L:
        {
            MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            ncnt = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)ncnt, reqBuf);
        }
        {
            s32 litVal;
            s32 c;
            s32 pt;
            count = prim->pc;
            st = &g_OpDrawStats;
            litVal = OMD_GT3L;
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_tri_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
    case OMD_G4L:
        {
            u64 tag0Local = 0x8026400000008001ULL;
            reglist8 = 0x41414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0Local;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        {
            s32 c;
            s32 litVal;
            s32 pt;
            count = prim->pc;
            c = g_OpDrawStats.submittedQuads;
            litVal = OMD_G4L;
            c += count;
            g_OpDrawStats.submittedQuads = c;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_quad_untex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
    case OMD_GT4L:
        {
            MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            ncnt = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)ncnt, reqBuf);
        }
        {
            s32 c;
            s32 litVal;
            s32 pt;
            count = prim->pc;
            c = g_OpDrawStats.submittedQuads;
            litVal = OMD_GT4L;
            c += count;
            g_OpDrawStats.submittedQuads = c;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_quad_tex; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case 0x20:
        {
            register s32 cnt20 __asm__("$9") = prim->pc; /* DEBT(REG): carry the extended group count over the empty-group branch in $9. */
            if (cnt20 == 0) {
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
            {
                u64 tag0Local = 0x6025C00000008001ULL;
                reglist8 = 0x414141ULL;
                MODEL_RENDER(spr)->primitiveTag.control = tag0Local;
                MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
            }
            OP_MD_KICK_STATE(spr2);
            {
                count = cnt20;
                st = &g_OpDrawStats;
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                tmp2 = st->submittedTriangles;
                st->submittedTriangles = tmp2 + count;
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case 0x22:
        if (prim->pc == 0) {
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        {
            MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            u32 *texTabLocal = g_OpTexSizeTable;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTabLocal, scrollU, scrollV);
        }
        {
            u64 dma76 = 0x70000006ULL;
            u64 p10;
            u64 six;
            MODEL_DRAW(spr)->dma[0] = dma76;
            MODEL_DRAW(spr)->gif[0] = 0x5000000000008001ULL;
            MODEL_EXTRA(spr)->primitive.data = ((OmdExtendedGroup *)prim)->primitive;
            p10 = ((OmdExtendedGroup *)prim)->tex0;
            if (p10 == 0) {
                p10 = ((ModelPackedTex *)spr)->tex0.data;
            }
            six = 6ULL;
            MODEL_EXTRA(spr)->tex0.data = p10;
            MODEL_EXTRA(spr)->tex0.reg = six;
        }
        {
            register u_long128 t9 __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
            savedT9 = t9;
        }
        func_002B37A0();
        OP_MD_KICK_STATE(spr2);
        {
            st = &g_OpDrawStats;
            count = prim->pc;
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            tmp2 = st->submittedTriangles;
            st->submittedTriangles = tmp2 + count;
        }
        OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr2, vtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    lit_tri_untex:
        OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    lit_tri_tex:
        OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    lit_quad_untex:
        OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    lit_quad_tex:
        OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    tmp2 = g_OpScratchStackIdx;
    g_OpScratchStackIdx = tmp2 - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *op_md_path3_fog(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[40]; /* DEBT(PADDING): preserve original 0x130 leaf stack frame */
    u8 *reqPtr = (u8 *)reqArg;
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *fogBuf;
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *spr2 __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int spIdx;
    u8 *vbTmp;
    u8 *fbTmp;
    s32 tmp2;
    register u64 reglist8 __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
    register void *r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */

    (void)stackPad;
    __asm__(""); /* DEBT(ORDER): keep prologue saves before g_OpScratchStackIdx load */

    spIdx = g_OpScratchStackIdx;
    {
        u8 *nextSpr;
        r5 = g_OpScratchStack.cursor;
        spr = ((u8 **)r5)[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        nextSpr = spr + 0x1800;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(reqBuf) : "r"(spr2), "r"(nextSpr)); /* DEBT(ORDER): move $t9, addiu $v1 before addiu $s6 */
        ((u8 **)r5)[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        r5 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, (u8 *)r5);
    }
    reqPtr = (u8 *)reqBuf;
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        void *vp0 = (void *)reqBuf->geometry.tables.points;
        register void *vp __asm__("$3") = vp0; /* DEBT(REG): preserve the point override in v1 across the null test. */
        void *np;
        if (vp0 == 0) {
            tmp2 = omd->va;
            vp = (u8 *)omd + tmp2;
        }
        np = reqBuf->geometry.tables.normals;
        if (np == 0) {
            np = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.points = vp;
        reqBuf->geometry.tables.normals = np;
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *fogTab = g_OpFogParam;
        register u8 *fb __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
        GsEnvPacket *env0;
        GsEnvPacket *env1;

        MODEL_RENDER(spr)->vertices = vb;
        fb = vb + (omd->vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
        vbTmp = vb;
        fbTmp = fb;

        {
            u64 g0;
            register u64 d0 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u64 r118;
            u64 r128;
            env0 = &g_GsEnvInitPacket;
            g0 = 0x4000000000008001ULL;
            d0 = 0x70000005ULL;
            MODEL_DRAW(spr)->gif[0] = g0;
            env1 = &g_OpMdGsEnvPacket;
            r118 = 0xEEEEULL;
            r128 = 6ULL;
            MODEL_DRAW(spr)->dma[0] = d0;
            MODEL_DRAW(spr)->gif[1] = r118;
            vtxBuf = vbTmp;
            MODEL_DRAW(spr)->tex0.reg = r128;
            fogBuf = fbTmp;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
        }
        prim = (OmdPrimH *)((u8 *)omd + omd->pa);

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        if (reqBuf->flags & 8) {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_COMPACT(spr)->clamp.data = 0ULL;
        } else {
            MODEL_COMPACT(spr)->clamp.data = 5ULL;
        }
        MODEL_COMPACT(spr)->clamp.reg = 8ULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6035C00000008001ULL;
            reglist8 = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = 0x903DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
        {
            u64 tag0 = 0x8036400000008001ULL;
            reglist8 = 0x41414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC03E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    tmp2 = g_OpScratchStackIdx;
    g_OpScratchStackIdx = tmp2 - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *op_md_path3_clip(OmdH *omd, OpMdDrawReq *reqArg)
{
    register void *r2_6_1 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *mvp __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
    float *mtx;
    register u8 *vertSrc __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr2 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    register u32 keepS7 __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    u8 *rawVtxBuf;
    register u32 tmp15 __asm__("$15"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register s32 tmp2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int spIdx;

    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

    spIdx = g_OpScratchStackIdx;
    {
        u8 *nextSpr;
        r2_6_1 = g_OpScratchStack.cursor;
        spr = ((u8 **)r2_6_1)[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        nextSpr = spr + 0x1800;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(reqBuf) : "r"(spr2), "r"(nextSpr)); /* DEBT(ORDER): move $s4, addiu $v1 before addiu $s6 */
        ((u8 **)r2_6_1)[spIdx] = nextSpr;
    }

    {
        u8 *reqPtr = (u8 *)reqArg;
        OP_MD_COPY_QW(reqBuf, reqPtr);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
        {
            u8 *src4 = reqPtr + 0x40;
            OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
        }
    }
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        u8 *vs = (void *)reqBuf->geometry.tables.points;
        vertSrc = vs;
        if (vs == 0) {
            tmp2 = omd->va;
            vertSrc = (u8 *)omd + tmp2;
        }
    }
    {
        u8 *normSrc = reqBuf->geometry.tables.normals;
        if (normSrc == 0) {
            normSrc = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.normals = normSrc;
    }
    reqBuf->geometry.tables.points = (T6_LtPt *)vertSrc;

    tmp15 = reqBuf->color.packed;
    OP_MD_UNPACK_COLOR(tmp15);
    OP_MD_STORE_COLOR(spr2);
    {
        r2_6_1 = &reqBuf->specular;
        OP_MD_UNPACK_SPECULAR(r2_6_1, spr2);
    }

    mtx = MODEL_RENDER(spr)->clipMatrix.values;
    __asm__("" : "+r"(mtx));
    {
        float one = 1.0f;
        op_unit_m(mtx);
        MODEL_RENDER(spr)->clipMatrix.values[0] = one;
        mtx[5] = one;
        mtx[11] = one;
        mtx[15] = 0.0f;
        {
            float f1 = 1.000030517578125f;
            float f0 = -2.000030517578125f;
            mtx[10] = f1;
            mtx[14] = f0;
        }
        op_mul_m(mtx, mtx, reqBuf->viewMatrix);
    }

    {
        register u8 *scrBuf __asm__("$7") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        register sptr vcnt __asm__("$14"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *clipBuf __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register sptr tmp3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u32 gsFlag;
        mvp = reqBuf->matrix;
        tmp15 = 0;

        MODEL_RENDER(spr)->normals = scrBuf;
        {
            u_long128 q0;
            u_long128 q1;
            register s32 sh5 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            q0 = *(u_long128 *)(mvp + 0x00);
            vcnt = omd->vc;
            /* DEBT(CAST): Direct member writes move the third row ahead of the model header load. */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[0])) = q0;
            tmp3 = vcnt << 4;
            sh5 = vcnt << 5;
            q1 = *(u_long128 *)(mvp + 0x10);
            r2_6_1 = scrBuf + tmp3;
            clipBuf = scrBuf + sh5;
            MODEL_RENDER(spr)->vertices = r2_6_1;
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[1])) = q1;
            MODEL_RENDER(spr)->clip = clipBuf;
        }
        __asm__(""); /* DEBT(ORDER): finish buffer ptrs */
        *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[2])) = *(u_long128 *)(mvp + 0x20);
        {
            u32 rf = reqBuf->flags;
            u32 of = omd->flag;
            register u8 *src __asm__("$13"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstScr __asm__("$12"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstClip __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register u8 *dstRaw __asm__("$10"); /* DEBT(REG): pin to match ee-gcc register allocation */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[3])) = *(u_long128 *)(mvp + 0x30);
            if ((rf | of) & 0x400) {
                tmp3 = (sptr)mtx;
                src = vertSrc;
                dstScr = scrBuf;
                dstClip = clipBuf;
                dstRaw = r2_6_1;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)tmp3, tmp15);
                if (vcnt <= 0) {
                    goto f32_zero; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
                {
                    s32 n = vcnt;
                    mtx = (float *)(sptr)omd->pa;
                    vcnt = (sptr)r2_6_1;
                    gsFlag = reqBuf->drawId;
                    __asm__(""); /* DEBT(ORDER): load before F32 loop */
                    do {
                        OP_MD_TRANSFORM_CLIP_VERT_F32(src, dstScr, dstRaw, dstClip);
                        src += 0x10;
                        dstScr += 0x10;
                        dstRaw += 0x10;
                        dstClip += 0x10;
                        n--;
                    } while (n > 0);
                    goto setup_gs; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            } else {
                tmp3 = (sptr)mtx;
                src = vertSrc;
                dstScr = scrBuf;
                dstClip = clipBuf;
                dstRaw = r2_6_1;
                OP_MD_LOAD_CLIP_MTX(mvp, (float *)tmp3, tmp15);
                tmp3 = vcnt;
                __asm__("" : "+r"(dstRaw));
                vcnt = (sptr)dstRaw;
                if (tmp3 <= 0) {
                    goto s16_zero; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
                mtx = (float *)(sptr)omd->pa;
                gsFlag = reqBuf->drawId;
                __asm__(""); /* DEBT(ORDER): load before S16 loop */
                do {
                    OP_MD_TRANSFORM_CLIP_VERT_S16(src, dstScr, dstRaw, dstClip);
                    src += 0x6;
                    dstScr += 0x10;
                    dstRaw += 0x10;
                    dstClip += 0x10;
                    tmp3--;
                } while (tmp3 > 0);
                goto setup_gs; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        }

    f32_zero:
        vcnt = (sptr)r2_6_1;
        mtx = (float *)(sptr)omd->pa;
        __asm__("" : "+r"(mtx) : "r"(vcnt)); /* DEBT(ORDER): keep move t6 before lw s0 */
        __asm__("" : "+r"(reqBuf) : "r"(mtx)); /* DEBT(ORDER): schedule lhu t7 after lui s3/s2 so only lui fp cross-jumps */
        gsFlag = reqBuf->drawId;
        goto setup_gs; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    s16_zero:
        mtx = (float *)(sptr)omd->pa;
        vcnt = (sptr)r2_6_1;
        gsFlag = reqBuf->drawId;

    setup_gs:
        {
            u64 dma75 = 0x70000005ULL;
            u64 g40 = 0x4000000000008001ULL;
            u64 regE = 0xEEEEULL;
            u64 six = 6ULL;
            GsEnvPacket *pCE0;
            GsEnvPacket *pD90;
            ModelClipData *clipTab;
            __asm__ volatile("" : "+r"(mtx) : "r"(six), "r"(regE), "r"(g40)); /* DEBT(ORDER): keep constants and prim in setup_gs */
            prim = (OmdPrimH *)((u8 *)omd + (sptr)mtx);
            __asm__("" : "+r"(prim)); /* DEBT(ORDER): emit addu $t8 before addiu pCE0/pD90 */
            rawVtxBuf = (u8 *)vcnt;
            pCE0 = &g_GsEnvInitPacket;
            pD90 = &g_OpMdGsEnvPacket;
            MODEL_DRAW(spr)->dma[0] = dma75;
            /* DEBT(ORDER): Three references raise the clip address priority above the scratch index. */
            __asm__ volatile("" : : "m"(g_OpClipBounds.vif[0]), "m"(g_OpClipBounds.vif[0]),
                                   "m"(g_OpClipBounds.vif[0]));
            /* DEBT(FAKE): 31 empty statements extend the live range so GCC assigns fp to the clip address. */
#define PAD10 __asm__(""); __asm__(""); __asm__(""); __asm__(""); __asm__(""); \
              __asm__(""); __asm__(""); __asm__(""); __asm__(""); __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            PAD10 PAD10 PAD10 __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
#undef PAD10
            MODEL_DRAW(spr)->gif[0] = g40;
            MODEL_DRAW(spr)->gif[1] = regE;
            MODEL_DRAW(spr)->tex0.reg = six;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
            if (gsFlag != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            if (reqBuf->flags & 8) {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&pD90->zbuf);
            } else {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&pCE0->zbuf);
            }
            if (omd->flag & 4) {
                MODEL_COMPACT(spr)->clamp.data = 0ULL;
            } else {
                MODEL_COMPACT(spr)->clamp.data = 5ULL;
            }
            MODEL_COMPACT(spr)->clamp.reg = 8ULL;
            clipTab = &g_OpClipBounds;
            OP_MD_LOAD_CLIP_BOUNDS(clipTab);
        }
    }

    {
        register u64 reglist8 __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            u64 tag0Local = 0x2025C00000008000ULL;
            u64 tag1 = 0x2026C00000008000ULL;
            reglist8 = 0x41ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0Local;
            MODEL_RENDER(spr)->clipTag.control = tag1;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
            MODEL_RENDER(spr)->clipTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c;
            mvp = (u8 *)&g_OpDrawStats;
            c = ((OpDrawStats *)mvp)->submittedTriangles;
            prim++;
            ((OpDrawStats *)mvp)->submittedTriangles = c + count;
        }
        OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
    case OMD_GT3L:
        {
            u64 reglist = 0x412ULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = 0x302DC00000008000ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_RENDER(spr)->clipTag.control = 0x302EC00000008000ULL;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_RENDER(spr)->clipTag.registers = reglist;
            count = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        }
        count = prim->pc;
        {
            s32 c;
            mvp = (u8 *)&g_OpDrawStats;
            c = ((OpDrawStats *)mvp)->submittedTriangles;
            prim++;
            ((OpDrawStats *)mvp)->submittedTriangles = c + count;
        }
        OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
    case OMD_G4L:
        {
            u64 tag0Local = 0x2026400000008000ULL;
            u64 tag1 = 0x2026C00000008000ULL;
            reglist8 = 0x41ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0Local;
            MODEL_RENDER(spr)->clipTag.control = tag1;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist8;
            MODEL_RENDER(spr)->clipTag.registers = reglist8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
    case OMD_GT4L:
        {
            u64 reglist = 0x412ULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = 0x302E400000008000ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_RENDER(spr)->clipTag.control = 0x302EC00000008000ULL;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_RENDER(spr)->clipTag.registers = reglist;
            count = (sptr)g_OpTexSizeTable;
            OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        }
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(keepS7));
    {
        s32 idx = g_OpScratchStackIdx;
        g_OpScratchStackIdx = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *op_md_one8(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x140 stack frame */
    u8 mtxBuf[0x80];
    u8 *reqPtr = (u8 *)reqArg;
    u8 *nbDst;
    register u8 *spr2 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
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
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2) : "r"(reqBuf)); /* DEBT(ORDER): move $s3 before addiu $s6 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        uptr pkt = (uptr)reqBuf->packet + 0x3F;
        void *points = reqBuf->geometry.tables.points;
        reqBuf->packet = (u8 *)(pkt & (EE_ADDRESS_MASK & ~(uptr)0x3F));
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        register s32 vc __asm__("$2") = omd->vc; /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *vb = reqBuf->workBuffer;
        u8 *nb = vb + (vc << 4);
        u32 flags;
        register u8 *vbOut __asm__("$14"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register s32 primOfs __asm__("$11"); /* DEBT(REG): keep the header offset live until the buffers are ready in $11. */
        u32 blendVal;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__("" :  : "r"(nb)); /* DEBT(ORDER): store 0x394/0x390 before loading flags */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            OP_MD_TRANSFORM_VERTS_ONE8(omd, reqPtr, spr2);
            if (omd->nc == 0) {
                goto no_light; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
            {
                u32 f20 = flags & 0x20;
                if (f20 != 0) {
                    goto no_light; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                }
            }
            {
                nbDst = nb;
                op_matrix_light4_vector(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                {
                    register s32 ncnt __asm__("$24") = omd->nc; /* DEBT(REG): pin to match ee-gcc register allocation */
                    u8 *nsrc = reqBuf->geometry.tables.normals;
                    if (ncnt > 0) {
                        vbOut = MODEL_RENDER(spr)->vertices;
                        vb = MODEL_RENDER(spr)->normals;
                        primOfs = omd->pa;
                        blendVal = reqBuf->drawId;
                        do {
                            OP_MD_LIGHT_NORMAL_S16(nsrc, nbDst);
                            nbDst += 0x10;
                            nsrc += 6;
                            ncnt--;
                        } while (ncnt > 0);
                        goto gs_setup; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
                    }
                }
                goto reload_gs; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
        } else {
            if (reqBuf->secondMatrix == 0) {
                reqBuf->secondMatrix = reqBuf->matrix;
            }
            op_md_vertex_point4_s16(omd, reqBuf, spr);
            goto reload_gs; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
    no_light:
        vbOut = vb;
        primOfs = omd->pa;
        vb = nb;
        __asm__("" : "+r"(reqBuf) : "r"(vb)); /* DEBT(ORDER): schedule lui $t7/$t5 before lhu $t2 */
        blendVal = reqBuf->drawId;
        goto gs_setup; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
    reload_gs:
        vbOut = MODEL_RENDER(spr)->vertices;
        vb = MODEL_RENDER(spr)->normals;
        primOfs = omd->pa;
        blendVal = reqBuf->drawId;

    gs_setup:
        {
            GsEnvPacket *env0;
            GsEnvPacket *env1;
            u64 c20 = 0x20000000ULL;
            u64 g0 = 0x5000000000008001ULL;
            u64 e5 = 0xEEEEEULL;
            u64 c6 = 6ULL;

            __asm__("" : "+r"(primOfs)); /* DEBT(ORDER): build 4 constants before moves & keep addu in gs_setup */
            vtxBuf = vbOut;
            normBuf = vb;
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            env0 = &g_GsEnvInitPacket;
            env1 = &g_OpMdGsEnvPacket;
            MODEL_DRAW(spr)->dma[0] = c20;
            MODEL_DRAW(spr)->gif[0] = g0;
            MODEL_DRAW(spr)->gif[1] = e5;
            MODEL_DRAW(spr)->tex0.reg = c6;
            MODEL_DRAW(spr)->dma[1] = 0ULL;

            if (blendVal != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
            if (reqBuf->flags & 8) {
                MODEL_FULL(spr)->zbuf = gsEnvQuad(&env1->zbuf);
            } else {
                MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
            }
            if (omd->flag & 4) {
                MODEL_FULL(spr)->clamp.data = 0ULL;
            } else {
                MODEL_FULL(spr)->clamp.data = 5ULL;
            }
            MODEL_FULL(spr)->clamp.reg = 8ULL;
            MODEL_RENDER(spr)->adTag.control = 0x1000000000008001ULL;
            MODEL_RENDER(spr)->adTag.registers = 0xEULL;
            OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
            MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
        }
    }

    OP_MD_INIT_ONE8_OT(spr2);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x6025C00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x414141ULL;
        count = prim->pc;
        g_OpDrawStats.submittedTriangles += count;
        if (prim->ptype == OMD_G3L) {
            prim++;
            goto prim_err; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        __asm__("" : : "m"(g_OpScratchStackIdx), "m"(g_OpScratchStackIdx)); /* DEBT(ORDER): Weight the scratch index over the draw counters so its address stays in fp. */
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            u32 *texTab = g_OpTexSizeTable;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            OpDrawStats *st = &g_OpDrawStats;
            st->submittedTriangles += count;
        }
        if (prim->ptype == OMD_GT3L) {
            prim++;
            goto prim_err; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
    case OMD_G4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x8026400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141ULL;
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        if (prim->ptype == OMD_G4L) {
            prim++;
            goto prim_err; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        prim++;
        OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            u32 *texTab = g_OpTexSizeTable;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        g_OpDrawStats.submittedQuads += count;
        if (prim->ptype == OMD_GT4L) {
            prim++;
            goto prim_err; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        prim++;
        OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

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

u8 *op_md_one8_fog(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[32]; /* DEBT(PADDING): preserve original 0x120 stack frame */
    u8 *reqPtr = (u8 *)reqArg;
    register OmdPrimH *prim __asm__("$19"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $19. */
    register u8 *vtxBuf __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *fogBuf;
    s32 count;
    register u8 *spr2 __asm__("$25"); /* DEBT(REG): pin to match ee-gcc register allocation */
    int spIdx;
    u8 *vbTmp;
    u8 *fbTmp;
    register u64 e5 __asm__("$5"); /* DEBT(REG): stage the five A+D selectors in a1 through packet setup. */
    register sptr tmp2 __asm__("$2"); /* DEBT(REG): hold header offset / submitted triangle count in $2. */
    u64 reglist6;
    OpDrawStats *st3;

    (void)stackPad;

    if (op_md_packet_size_check(omd, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__(""); /* DEBT(ORDER): keep lui %hi(g_OpScratchStackIdx) out of beqz delay slot */

    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        st3 = (OpDrawStats *)(spr + 0x2800);
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2), "+r"(reqBuf)); /* DEBT(ORDER): move $t9 before addiu $s6 */
        spTab[spIdx] = (u8 *)st3;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        uptr mask = EE_ADDRESS_MASK & ~(uptr)0x3F;
        void *points = reqBuf->geometry.tables.points;
        tmp2 = (sptr)reqBuf->packet;
        tmp2 = ((uptr)tmp2 + 0x3F) & mask;
        reqBuf->packet = (u8 *)tmp2;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer; /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *fogTab = g_OpFogParam;
        s32 vc;
        register u8 *fb __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
        MODEL_RENDER(spr)->vertices = vb;
        vc = omd->vc;
        fb = vb + (vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        vbTmp = vb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
        fbTmp = fb;
    }

    {
        GsEnvPacket *env0;
        GsEnvPacket *env1;

        {
            u64 c20;
            u64 g0;
            u64 c6;
            env0 = &g_GsEnvInitPacket;
            e5 = 0xEEEEEULL;
            c20 = 0x20000000ULL;
            MODEL_DRAW(spr)->gif[1] = e5;
            env1 = &g_OpMdGsEnvPacket;
            g0 = 0x5000000000008001ULL;
            c6 = 6ULL;
            MODEL_DRAW(spr)->dma[0] = c20;
            MODEL_DRAW(spr)->gif[0] = g0;
            vtxBuf = vbTmp;
            MODEL_DRAW(spr)->tex0.reg = c6;
            fogBuf = fbTmp;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
        }
        tmp2 = omd->pa;
        prim = (OmdPrimH *)((u8 *)omd + tmp2);

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
        if (reqBuf->flags & 8) {
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_FULL(spr)->clamp.data = 0ULL;
        } else {
            MODEL_FULL(spr)->clamp.data = 5ULL;
        }
        MODEL_FULL(spr)->clamp.reg = 8ULL;
        MODEL_RENDER(spr)->adTag.control = 0x1000000000008001ULL;
        MODEL_RENDER(spr)->adTag.registers = 0xEULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);
    MODEL_RENDER(spr)->orderingTable = g_OpModelOrderingTable;
    OP_MD_INIT_ONE8_OT(spr2);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6035C00000008001ULL;
            u64 reglist = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            st3 = &g_OpDrawStats;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            count = prim->pc;
            prim++;
            tmp2 = st3->submittedTriangles;
            st3->submittedTriangles = tmp2 + count;
        }
        OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
        {
            u64 tag0 = 0x903DC00000008001ULL;
            reglist6 = 0x412412412ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist6;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            u32 *texTab = g_OpTexSizeTable;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            OpDrawStats *st = &g_OpDrawStats;
            tmp2 = st->submittedTriangles;
            prim++;
            st->submittedTriangles = tmp2 + count;
        }
        OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = 0x8036400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141ULL;
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
        {
            u64 tag0 = 0xC03E400000008001ULL;
            reglist6 = 0x412412412412ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist6;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            u32 *texTab;
            u32 scrollU;
            u32 scrollV;
            s32 c;
            texTab = g_OpTexSizeTable;
            scrollU = opUvOffset(&reqBuf->uv.offset.u);
            scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            count = prim->pc;
            c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
        }
        OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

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
        s32 idx = g_OpScratchStackIdx;
        g_OpScratchStackIdx = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

u8 *op_md_chara_path3(OmdH *omd, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0xC0 stack frame */
    register u8 *reqPtr __asm__("$17") = (u8 *)reqArg; /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 count;
    u8 *spr;
    u8 *spr2;
    register OpMdDrawReq *reqBuf __asm__("$22"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *normBuf;
    OmdPrimH *prim;
    u8 *vtxBuf;
    int spIdx;
    u32 fogVal;
    uptr r2;
    register uptr r3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register void *r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */

    (void)stackPad;
    __asm__(""); /* DEBT(ORDER): keep prologue saves before g_OpScratchStackIdx load */
    spIdx = g_OpScratchStackIdx;
    {
        r5 = g_OpScratchStack.cursor;
        spr = ((u8 **)r5)[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        r3 = (uptr)(spr + 0x1800);
        spr2 = spr;
        __asm__("" : "+r"(spr2)); /* DEBT(ORDER): keep addiu $v1 and move $s5 before addiu $s6 */
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(reqBuf)); /* DEBT(ORDER): keep reqBuf in $s6 */
        ((u8 **)r5)[spIdx] = (u8 *)r3;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        r5 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, (u8 *)r5);
    }
    reqPtr = (u8 *)reqBuf;

    MMI_SQ_ZERO(0x1E0, spr2);
    {
        void *vp;
        void *np;
        r2 = (uptr)reqBuf->geometry.tables.points;
        vp = (void *)r2;
        if (r2 == 0) {
            s32 vofs = omd->va;
            vp = (u8 *)omd + vofs;
        }
        np = reqBuf->geometry.tables.normals;
        if (np == 0) {
            np = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.points = vp;
        reqBuf->geometry.tables.normals = np;
    }

    {
        register u32 col __asm__("$7") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    fogVal = op_ffxambient_to_omdambient();
    {
        u32 fog = fogVal;
        u32 *specPtr = &reqBuf->specular;
        u32 alpha = reqBuf->baseLevel;
        OP_MD_INIT_FOG_SPECULAR(specPtr, alpha, fog, spr2);
    }

    {
        s32 vertCnt = omd->vc;
        u8 *vb = reqBuf->workBuffer;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = vb + (vertCnt << 5);
        __asm__(""); /* DEBT(ORDER): store spr+0x390 before loading flags */
    }

    {
        register u32 rflags __asm__("$13") = reqBuf->flags; /* DEBT(REG): pin to match ee-gcc register allocation */
        if (!(rflags & 0x40)) {
            OP_MD_TRANSFORM_VERTS(omd, reqPtr, spr2);
            {
                register s32 normCnt __asm__("$12") = omd->nc; /* DEBT(REG): pin to match ee-gcc register allocation */
                if (normCnt != 0 && !(r2 = rflags & 0x20)) {
                    op_md_normal_light4_plus_ffx(omd, reqBuf, spr);
                }
            }
        } else {
            op_md_vertex_point4_plus_ffx_fog(omd, reqBuf, spr);
        }
    }

    {
        GsEnvPacket *env0 = &g_GsEnvInitPacket;
        GsEnvPacket *env1 = &g_OpMdGsEnvPacket;

        MODEL_DRAW(spr)->dma[0] = 0x70000005ULL;
        MODEL_DRAW(spr)->dma[1] = 0ULL;
        MODEL_DRAW(spr)->gif[0] = 0x4000000000008001ULL;
        MODEL_DRAW(spr)->gif[1] = 0xEEEEEEEEULL;
        MODEL_DRAW(spr)->tex0.reg = 6ULL;

        prim = (OmdPrimH *)((u8 *)omd + omd->pa);
        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        if (reqBuf->flags & 8) {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_COMPACT(spr)->clamp.data = 0ULL;
        } else {
            MODEL_COMPACT(spr)->clamp.data = 5ULL;
        }
        MODEL_COMPACT(spr)->clamp.reg = 8ULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    {
        s8 ptype = prim->ptype;
        if (ptype < 0) {
            goto done_prims; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        if (ptype >= 2) {
            if (ptype == MDC_TRIANGLE_GROUP) {
                goto case_10; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
            }
            goto done_prims; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
        }
        MODEL_RENDER(spr)->primitiveTag.control = 0x6005C00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x414141ULL;
        DebugPrintf(g_OpMdCharaPath3Fmt, prim);
        func_002EA328(1);

    case_10:
        MODEL_RENDER(spr)->primitiveTag.control = 0x903DC00000008001ULL;
        {
            u32 t0 = opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + t0;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
            r3 = opTextureBase(&reqBuf->textureOffsets.base.palette);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (r3 << 5);
        }
        OP_MD_UNPACK_PRIM_COLOR(prim, spr2);
        OP_MD_UV_SCROLL_AND_KICK_STATE(reqBuf, spr2);
        count = prim->pc;
        {
            register OpDrawStats *stats __asm__("$4") = &g_OpDrawStats; /* DEBT(REG): keep the submitted triangle counter base in a0. */
            stats->submittedTriangles += count;
        }
        prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
        if (reqBuf->flags & 0x20) {
            OP_MD_DRAW_TRI_UNLIT(prim, count, spr2, vtxBuf);
        } else {
            OP_MD_DRAW_TRI_LIT(prim, count, spr2, vtxBuf, normBuf);
        }
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */
    }
done_prims:

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    r2 = g_OpScratchStackIdx;
    g_OpScratchStackIdx = r2 - 1;
    return MODEL_RENDER(spr)->state.request.packet;
}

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
    spr = (u8 *)op_spr_alloc(0x1800);
    omd->flag |= 4;
    reqBuf = op_md_spr_init(omd, reqBuf, spr);

    {
        tex0 = (s32)reqBuf->color.packed;
        OP_MD_UNPACK_COLOR(tex0);
    }
    OP_MD_STORE_COLOR(spr);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr);
    }

    {
        register s32 normCnt __asm__("$4") = omd->nc; /* DEBT(REG): pass normal count in the first argument register. */
        envBuf = MODEL_RENDER(spr)->normals + (normCnt << 4);
        *(u8 **)(spr + 0x400) = envBuf;
    }

    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr);
    op_md_ref_uv_make(omd, reqBuf, spr, envBuf, (int)param, envTex->bufferWidth << 4, envTex->b0B << 4);

    {
        OmdPrimH *p = (OmdPrimH *)((u8 *)omd + omd->pa);
        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;
        prim = p;
    }
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

next_prim:
    switch (prim->ptype) {
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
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
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        tex0 = envTex->header.tex0;
        texTab = g_OpTexSizeTable;
        count = opUvOffset(&reqBuf->uv.offset.u);
        scrollV = opUvOffset(&reqBuf->uv.offset.v);
        ((ModelPackedTex *)spr)->tex0.data = tex0;
        OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, count, scrollV);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            g_OpDrawStats.submittedQuads = c + count;
        }
        prim++;
        OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case 0x10:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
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
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    default:
        break;
    }

    g_OpDrawStats.drawnTriangles += MODEL_RENDER(spr)->triangles;
    g_OpDrawStats.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    op_spr_free(0x1800);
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

u8 *op_md_draw_zbuf(OmdH *omdArg, OpMdDrawReq *reqArg, s32 zValArg, u32 alphaRegArg)
{
    OmdH *omd;
    s32 zVal;
    u32 alphaReg;
    register sptr count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr2 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    register u8 *spr __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OpMdDrawReq *reqBuf;
    register u8 *normBuf __asm__("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
    OmdPrimH *prim;
    u8 *vtxBuf;
    u16 vertCnt;
    int spIdx;
    register sptr tmp3 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */

    __asm__("" : "=r"(reqBuf), "=r"(alphaReg), "=r"(zVal), "=r"(omd)
            : "0"(reqArg), "1"(alphaRegArg), "2"(zValArg), "3"(omdArg));
    __asm__(""); /* DEBT(ORDER): keep prologue saves before body */

    reqBuf->flags |= 8;
    spIdx = g_OpScratchStackIdx;
    {
        u8 **spTab = g_OpScratchStack.cursor;
        spr = spTab[spIdx];
        spIdx++;
        g_OpScratchStackIdx = spIdx;
        spr2 = spr;
        spTab[spIdx] = spr + 0x1800;
    }
    reqBuf = op_md_spr_init(omd, reqBuf, spr);
    MMI_SQ_ZERO(0x1E0, spr2);

    OP_MD_SETUP_COLOR_SPECULAR(reqBuf, spr2);

    {
        u8 *vb = reqBuf->workBuffer;
        tmp3 = omd->vc;
        vertCnt = (u16)omd->vc;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = vb + (tmp3 << 4);
        __asm__(""); /* DEBT(ORDER): store spr+0x394/0x390 before flag check */
    }

    if ((reqBuf->flags | omd->flag) & 0x400) {
        OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
    } else {
        OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, reqBuf, spr2);
    }

    {
        float zf = (float)zVal;
        s32 n16;
        u8 *vp;
        register s32 w2 __asm__("$2"); /* DEBT(REG): hold loop limit and TEST/frame low words in v0. */
        n16 = (s32)vertCnt << 16;
        vp = MODEL_RENDER(spr)->vertices;
        __asm__(""); /* DEBT(ORDER): cvt.s.w before sll */
        if (n16 > 0) {
            count = 0;
            do {
                *(float *)(vp + 8) = zf;
                count++;
                w2 = n16 >> 16;
                vp += 0x10;
                __asm__("" : "+r"(n16) : "r"(count), "r"(vp)); /* DEBT(ORDER): keep swc1 at top of loop */
                if (count >= w2) {
                    break;
                }
            } while (1);
        }
        {
            u64 dmaTag = 0x70000004ULL;
            u64 gifTag0 = 0x3000000000008001ULL;
            u64 gifTag1 = 0xEEEEEEEEULL;
            u_long128 q60;
            u64 d68;
            u64 d28;
            u_long128 q20;

            MODEL_GS(spr)->setup.dma[0] = dmaTag;
            MODEL_GS(spr)->setup.dma[1] = 0ULL;
            tmp3 = (sptr)&g_GsEnvInitPacket;
            MODEL_GS(spr)->setup.gif[0] = gifTag0;
            w2 = 0x30000;
            MODEL_GS(spr)->setup.gif[1] = gifTag1;
            w2 |= 0xD;
            q60 = *(u_long128 *)((u8 *)tmp3 + offsetof(GsEnvPacket, test));
            d68 = *(u64 *)((u8 *)tmp3 + offsetof(GsEnvPacket, test.ad.reg));
            MODEL_GS(spr)->setup.test.low = w2;
            MODEL_GS(spr)->setup.test.reg = d68;
            MODEL_GS(spr)->restore.test = q60;

            d28 = *(u64 *)((u8 *)tmp3 + offsetof(GsEnvPacket, frame.ad.reg));
            __asm__("" : "+r"(d28) : : "memory"); /* DEBT(ORDER): ld 0x28 before lw 0x20 */
            w2 = *(u32 *)((u8 *)tmp3 + offsetof(GsEnvPacket, frame));
            q20 = *(u_long128 *)((u8 *)tmp3 + offsetof(GsEnvPacket, frame));
            MODEL_GS(spr)->setup.frame.low = w2;
            __asm__("" : "+r"(q20) :  : "memory"); /* DEBT(ORDER): sw 0x434 before sd 0x438 */
            MODEL_GS(spr)->setup.frame.high = alphaReg;
            MODEL_GS(spr)->setup.frame.reg = d28;
            MODEL_GS(spr)->restore.frame = q20;

            MODEL_GS(spr)->setup.zbuf.low = *(u32 *)((u8 *)tmp3 + offsetof(GsEnvPacket, zbuf));
            MODEL_GS(spr)->setup.zbuf.high = 0;
            MODEL_GS(spr)->setup.zbuf.reg = *(u64 *)((u8 *)tmp3 + offsetof(GsEnvPacket, zbuf.ad.reg));
            MODEL_GS(spr)->restore.dma[0] = dmaTag;
            MODEL_GS(spr)->restore.dma[1] = 0ULL;
            MODEL_GS(spr)->restore.gif[0] = gifTag0;
            MODEL_GS(spr)->restore.gif[1] = gifTag1;
            MODEL_GS(spr)->restore.zbuf = *(u_long128 *)((u8 *)tmp3 + offsetof(GsEnvPacket, zbuf));
        }
    }

    op_gif_dma_wait();
    sceDmaSend(g_OpDmaGif, (void *)((uptr)spr + (0x80000000U + offsetof(ModelGsScratch, setup))));

    prim = (OmdPrimH *)((u8 *)omd + omd->pa);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&g_OpClipBounds);

    {
        register u32 r7 __asm__("$7"); /* DEBT(REG): ee-gcc 2.9 picks $7 over $8 for %hi(g_OpDrawStats) after OP_MD_KICK_STATE */
        register s64 r8 __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6025C00000008001ULL;
            r8 = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = r8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        OP_MD_ADD_STAT_S8(submittedTriangles, count);
        prim++;
        OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_G4:
        {
            u64 tag0 = 0x8026400000008001ULL;
            r8 = 0x41414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = r8;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
            __asm__("" : : "r"(r7)); /* DEBT(ORDER): reserve $7 so %hi(g_OpDrawStats) uses $8 */
        }
        OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        count = (sptr)g_OpTexSizeTable;
        OP_MD_ENV_UV_SCROLL_KICK_FROM_REQ(spr2, (u32 *)count, reqBuf);
        count = prim->pc;
        {
            s32 c = g_OpDrawStats.submittedQuads;
            prim++;
            g_OpDrawStats.submittedQuads = c + count;
            __asm__("" : : "r"(r7), "r"(normBuf)); /* DEBT(ORDER): reserve $7 for %hi(g_OpDrawStats) and retain dead normBuf load in s7 */
        }
        OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr2, vtxBuf);
        goto next_prim; /* DEBT(GOTO): for(;;)+switch dispatch likely original */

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
    tmp3 = g_OpScratchStackIdx;
    g_OpScratchStackIdx = tmp3 - 1;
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

void *op_shape_draw(OpShapePacket *shapeArg, ShapeDrawParams *draw)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x80 stack frame */
    u8 *pkt;
    register OpShapePacket *shape __asm__("$17") = shapeArg; /* DEBT(REG): retain the shape in s1 through VU setup. */
    register ShapeChainHeader *hdr __asm__("$18"); /* DEBT(REG): retain the packet header in s2 across VU calls */
    u16 flags;
    u16 shapeFlags;
    s16 *verts;
    register u8 *attrs __asm__("$7"); /* DEBT(REG): pass the attribute stream to VU blocks in a3 */
    u32 drawn;
    u32 primFog;
    s32 qwc;
    s32 otIdx;

    (void)stackPad;
    flags = draw->flags;
    if (!(flags & 4)) {
        uptr p = (uptr)draw->packet + 0xF;
        uptr mask = ~(uptr)0xF;
        pkt = (u8 *)(p & mask);
    } else {
        pkt = (u8 *)op_spr_alloc(0x1800);
        flags = draw->flags;
    }

    {
        OpDrawStats *st = &g_OpDrawStats;
        s32 cnt0 = shape->count;
        register s32 attrOfs __asm__("$4"); /* DEBT(REG): load the attribute offset in a0 before the previous count */
        s32 prevCnt;
        s32 nextCnt;
        ModelClipData *clipTab;
        attrOfs = shape->attrOffset;
        prevCnt = st->submittedShapes;
        attrs = (u8 *)shape + attrOfs;
        clipTab = &g_OpClipBounds;
        nextCnt = prevCnt + cnt0;
        hdr = (ShapeChainHeader *)pkt;
        st->submittedShapes = nextCnt;
        verts = shape->vertices;
        OP_VU0_LOAD_CLIP_BOUNDS(clipTab);
    }

    pkt += offsetof(ShapeChainHeader, body.draw) + sizeof(ShapeGifTag);
    shapeFlags = shape->flags;
    {
        u32 hasEnv = flags & 0x18;
        u8 *pktExt = pkt + 2 * sizeof(GsAdPacket);
        if (hasEnv) {
            pkt = pktExt;
        }
    }

    if (!(shapeFlags & 8)) {
        if (!(flags & 0xC00)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_SPRITE(shape, draw, verts, attrs, pkt, drawn);
            } else {
                OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, verts, attrs, pkt, drawn);
            }
        } else {
            OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, verts, attrs, pkt, drawn);
        }
    } else {
        if (!(flags & 0xC00)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_QUAD(shape, draw, verts, attrs, pkt, drawn);
            } else {
                OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, verts, attrs, pkt, drawn);
            }
        } else {
            OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, verts, attrs, pkt, drawn);
        }
    }
    __asm__("" : "+r"(flags), "+r"(shapeFlags)); /* DEBT(ORDER): recompute flag tests after VU0 loop */

    {
        register u32 cnt __asm__("$7") = drawn; /* DEBT(REG): reuse a3 for the emitted primitive count */
        register s32 total __asm__("$4") = g_OpDrawStats.drawnShapes + cnt; /* DEBT(REG): update the cumulative count in a0 before testing draw flags */
        g_OpDrawStats.drawnShapes = total;
        primFog = (flags & 0x800) ? 0x20 : 0;
        if (cnt != 0) {
            if (flags & 0x18) {
                GsEnvPacket *env = &g_GsEnvInitPacket;
                ShapeRestore *restore = (ShapeRestore *)pkt;

                hdr->setup.control = 0x3000000000000001ULL;
                hdr->setup.registers = 0xEE8ULL;
                hdr->clamp[0] = 5ULL;
                hdr->body.override.test.reg = 0x47ULL;
                if (flags & 0x10) {
                    hdr->body.override.test.data = 0x3000DULL;
                } else {
                    hdr->body.override.test.data = env->test.ad.data;
                }
                hdr->body.override.zbuf.reg = 0x4EULL;
                if (flags & 8) {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data & 0xFFFFFFFEFFFFFFFFULL;
                } else {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data;
                }

                if (shapeFlags & 8) {
                    u64 lo = (u64)(u16)cnt | 0xE000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x54) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = 0x00412412412412E6ULL;
                    hdr->body.override.draw.control = lo | hi;
                } else {
                    u64 lo = (u64)(u16)cnt | 0x7000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x56) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = 0x042412E6ULL;
                    hdr->body.override.draw.control = lo | hi;
                }

                restore->setup.control = 0x2000000000008001ULL;
                restore->test = gsEnvQuad(&env->test);
                restore->setup.registers = 0xEEULL;
                restore->zbuf = gsEnvQuad(&env->zbuf);
                pkt += sizeof(ShapeRestore);
            } else {
                hdr->setup.control = 0x1000000000000001ULL;
                hdr->setup.registers = 8ULL;
                hdr->clamp[0] = 5ULL;
                if (shapeFlags & 8) {
                    u64 lo = (((u64)cnt | 0x8000ULL) & 0xFFFFULL) | 0xE000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x54) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = lo | hi;
                    hdr->body.draw.registers = 0x00412412412412E6ULL;
                } else {
                    u64 lo = (((u64)cnt | 0x8000ULL) & 0xFFFFULL) | 0x7000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x56) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = lo | hi;
                    hdr->body.draw.registers = 0x042412E6ULL;
                }
            }
            __asm__("" :  : "r"(cnt), "r"(primFog));

            qwc = (s32)(pkt - (u8 *)hdr) / 16;
            if (flags & 4) {
                hdr->dma = qwc + 0x6FFFFFFF;
                op_gif_dma_wait();
                sceDmaSend(g_OpDmaGif, DMA_SCRATCHPAD_CHAIN(hdr));
                op_gif_dma_wait();
                op_spr_free(0x1800);
                return draw->packet;
            }

            if (flags & 0x20) {
                otIdx = draw->params.otIndex;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= 0x103C) {
                    otIdx = 0x103B;
                }
                OP_OT_LINK_PACKET(g_OpOtBucketMain, hdr, otIdx, qwc);
                return pkt;
            } else {
                otIdx = *(s32 *)(pkt - 8) / 0x3000;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= 0x1000) {
                    otIdx = 0xFFF;
                }
                OP_OT_LINK_PACKET(g_OpModelOrderingTable, hdr, otIdx, qwc);
                return pkt;
            }
        } else {
            if (flags & 4) {
                op_spr_free(0x1800);
            }
            return pkt;
        }
    }
}
